#include<opencv2/imgcodecs.hpp>
#include<opencv2/highgui.hpp>
#include<opencv2/imgproc.hpp>
#include <iostream>
#include <cmath>

using namespace std;
using namespace cv;

Scalar lower_red(0,115, 255);
Scalar upper_red(34, 210, 255);
Scalar lower_blue(75 ,125 ,255);
Scalar upper_blue(110 ,210 ,255);

struct Light
{
    Point2f top;
    Point2f bottom;
    int color;
    float w;
    float h;
    double distance;
    Point2f center;
    int flag = 1;
};


Mat color_change(Mat img, int flag)
{
    Mat imgHSV, mask, imgblur, imgDil, imgEX, imgErode;
    cvtColor(img,imgHSV,COLOR_BGR2HSV);
    if (flag == 0)
    {
        inRange(imgHSV , lower_blue ,upper_blue , mask);
    }
    else
    {
        inRange(imgHSV , lower_red ,upper_red , mask);
    }
    /*高斯模糊减少噪点*/
     GaussianBlur(mask,imgblur,Size(3,3), 2 , 0);
     Mat kernel = getStructuringElement(MORPH_RECT,Size(3,3));
    dilate(imgblur,imgDil,kernel);
    erode(imgDil,imgErode,kernel);

    // 闭运算：连接断裂的灯带
    Mat kernel2 = getStructuringElement(MORPH_RECT, Size(5,7));

    morphologyEx(imgErode,imgEX ,MORPH_CLOSE, kernel2);
    
    return imgEX;
}

vector<struct Light> getLight(Mat img, Mat colorchange, int flag)
{
   
    Mat imgCrop, matrix;
    vector<vector<Point>> contours;
    vector<Vec4i> hierarchy;
    vector<RotatedRect> chose1;
    RotatedRect temp;
    vector<Light> lights;
    

    findContours(colorchange, contours, hierarchy,RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);

    for (int i = 0; i < contours.size(); i++)
    {
        double area = contourArea(contours[i]);
        if (area < 100)
            continue;

        // 获取最小外接旋转矩形
        RotatedRect boundRect = minAreaRect(contours[i]);
        Point2f points[4];
        Point2f temp;
        Point2f top , bottom;

        boundRect.points(points);
        for(int j = 0;j < 4; j++)
        {
            for(int k = 0;k<3-j;k++)
            {
                if(points[k].y<points[k+1].y)
                {
                    temp = points[k];
                    points[k] = points[k+1];
                    points[k+1] = temp;
                }
            }
        }
        if( points[0].x >points[1].x)
        {
            temp=points[0];
            points[0]=points[1];
            points[1]=temp;
        }
        if( points[3].x >points[2].x)
        {
            temp=points[3];
            points[3]=points[2];
            points[2]=temp;
        }

        bottom.x = (points[0].x + points[1].x)/2;
        bottom.y = (points[0].y + points[1].y)/2;
        top.x = (points[2].x + points[3].x)/2;
        top.y = (points[2].y + points[3].y)/2;

        float w = abs(points[0].x - points[1].x);
        float h = abs(top.y - bottom.y);
        if(w/h > 0.75)
            continue;
        
        if(atan2(w,h)>0.75)
            continue;
         Light light;
        light.bottom = bottom;
        light.color = flag;
        light.h = h;
        light.top = top;
        light.w = w;
        light.distance = norm(top - bottom);
        light.center.x=(top.x+bottom.x)/2;
        light.center.y=(top.y+bottom.y)/2;
        lights.push_back(light);            
    }

    return lights;
}

void DrawContour(Mat& img, vector<Light>& lights)
{
    if(lights.size() <= 1)
    {
        return ;
    }
    Light temp;
    for(int i = 0;i<lights.size();i++)
    {
        for(int j = 0;j<lights.size()-i-1;j++)
        {
            if(lights[j].top.x > lights[j+1].top.x)
            {
                temp = lights[j];
                lights[j] = lights[j+1];
                lights[j+1] = temp;
            }
        }
    }
    for(int i = 0; i<lights.size()-1;i++)
    {
        for(int j = i+1; j<lights.size(); j++)
        {
            if(lights[i].flag == 0) continue;
            if(abs(lights[i].distance - lights[j].distance) > 50)
            continue;
            if(norm(lights[i].center - lights[j].center) > 6*lights[i].distance || norm(lights[i].center - lights[j].center) <0.5*lights[i].distance)
            continue;
            float x = abs(lights[j].center.x - lights[i].center.x);
            float y = abs(lights[j].center.y - lights[i].center.y);
            double angle = atan2(y, x);
            if(angle > 0.75)
            continue;
           vector<Point> points;

            points.push_back(lights[i].top);
            points.push_back(lights[j].top);
            points.push_back(lights[j].bottom);
            points.push_back(lights[i].bottom);

            polylines(img, points, true,Scalar(0, 255, 0), 2);

            circle(img, lights[i].top, 4, Scalar(0, 255, 255), FILLED);
            circle(img, lights[j].top, 4, Scalar(0, 255, 255), FILLED);
            circle(img, lights[j].bottom, 4, Scalar(0, 255, 255), FILLED);
            circle(img, lights[i].bottom, 4, Scalar(0, 255, 255), FILLED);
            Point2f Center;
            Center.x = (lights[i].center.x + lights[j].center.x)/2;
            Center.y = (lights[i].center.y + lights[j].center.y)/2;
            circle(img,Center,4,Scalar(0, 255, 255),FILLED);
            lights[i].flag = 0; lights[j].flag = 0;
        }
    }
}

int main()
{
    string path7 = "../videos/armor.avi";

    VideoCapture cap(path7);
    if(!cap.isOpened())
    {
        cout<<"无法打开文件或摄像头"<<endl;
        return -1;
    }
    Mat img ;
    while (true)
    {
        cap>>img;
        if(img.empty()){
            break;
        }

        Mat colorchange_blue,colorchange_red;
        vector<Light> light_blue, light_red;
        colorchange_blue = color_change(img , 0);
        light_blue = getLight(img,colorchange_blue,0);
        DrawContour(img,light_blue);
        colorchange_red = color_change(img,1);
        light_red = getLight(img , colorchange_red , 1);
        DrawContour(img,light_red);
        imshow("Video show",img);

        int key = waitKey(1);
        if(key == 'q'||key == 'Q')break;
    }

    cap.release();
    destroyAllWindows();
    return 0;
}