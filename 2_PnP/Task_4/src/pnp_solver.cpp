#include<opencv2/imgcodecs.hpp>
#include<opencv2/highgui.hpp>
#include<opencv2/imgproc.hpp>
#include <iostream>
#include <cmath>
#include <opencv2/calib3d.hpp>

using namespace std;
using namespace cv;

Scalar lower_red(0,110, 255);
Scalar upper_red(34, 210, 255);
Scalar lower_blue(75 ,120 ,255);
Scalar upper_blue(110 ,215 ,255);

Size img_size(1440,1080);

Mat camera_matrix = (Mat_<double>(3,3) <<
    1809.584143903192, 0.0, 727.7179257565464,
    0.0, 1808.2242910714954, 529.3493960104993,
    0.0, 0.0, 1.0
);

Mat dist_coeffs = (Mat_<double>(1,5) <<
    -0.08695602957813783,
    0.20527197015284263,
    0.001896806425535351,
    0.001008791390232495,
    0.0
);
vector<Point3f> objectPoints =
{
    Point3f(-67.5, -28, 0),  // 左上
    Point3f(-67.5,  28, 0),  // 左下
    Point3f( 67.5,  28, 0),  // 右下
    Point3f( 67.5, -28, 0)   // 右上
};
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
    Mat rvec;
    Mat tvec;
    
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
            if(abs(lights[i].distance - lights[j].distance) > 45)
            continue;
            if(norm(lights[i].center - lights[j].center) > 6*lights[i].distance || norm(lights[i].center - lights[j].center) <0.5*lights[i].distance)
            continue;
            float x = abs(lights[j].center.x - lights[i].center.x);
            float y = abs(lights[j].center.y - lights[i].center.y);
            double angle = atan2(y, x);
            if(angle > 0.75)
            continue;
            vector<Point> points;
            vector<Point2f> imgPoint;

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
            imgPoint.push_back(lights[i].top);
            imgPoint.push_back(lights[i].bottom);
            imgPoint.push_back(lights[j].bottom);
            imgPoint.push_back(lights[j].top);
            bool success = solvePnP(
                 objectPoints,
                 imgPoint,
                 camera_matrix,
                 dist_coeffs,
                 rvec,
                 tvec);
            if(!success)
                continue;
            Mat R;
            Rodrigues(rvec, R);
            double roll, pitch, yaw;

            double sy = sqrt(
                R.at<double>(0,0) * R.at<double>(0,0) +
                R.at<double>(1,0) * R.at<double>(1,0)
            );

            bool singular = sy < 1e-6;

            if(!singular)
            {
                roll = atan2(
                    R.at<double>(2,1),
                    R.at<double>(2,2)
                );

                pitch = atan2(
                    -R.at<double>(2,0),
                    sy
                );

                yaw = atan2(
                    R.at<double>(1,0),
                    R.at<double>(0,0)
                );
            }
            else
            {
                roll = atan2(
                    -R.at<double>(1,2),
                    R.at<double>(1,1)
                );

                pitch = atan2(
                    -R.at<double>(2,0),
                    sy
                );

                yaw = 0;
            }
            roll *= 180.0 / CV_PI;
            pitch *= 180.0 / CV_PI;
            yaw *= 180.0 / CV_PI;
            drawFrameAxes(
                    img,
                    camera_matrix,
                    dist_coeffs,
                    rvec,
                    tvec,
                    50
                );
            stringstream ss1, ss2, ss3;

            ss1 << "tvec: "
                << tvec.at<double>(0) << " , "
                << tvec.at<double>(1) << " , "
                << tvec.at<double>(2) ;

            ss2 << "rvec: "
                << rvec.at<double>(0) << " , "
                << rvec.at<double>(1) << " , "
                << rvec.at<double>(2) ;

            ss3 << "rpy: "
                << roll << ","
                << pitch << ","
                << yaw ;

            putText(
                img,
                ss1.str(),
                Point(1100, 60),
                FONT_HERSHEY_SIMPLEX,
                0.5,
                Scalar(0,255,0),
                1
            );
            putText(
                img,
                ss2.str(),
                Point(1100, 75),
                FONT_HERSHEY_SIMPLEX,
                0.5,
                Scalar(0,255,0),
                1
            );
            putText(
                img,
                ss3.str(),
                Point(1100, 90),
                FONT_HERSHEY_SIMPLEX,
                0.5,
                Scalar(0,255,0),
                1
            );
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
        Mat src = img.clone();

        colorchange_blue = color_change(src, 0);
        colorchange_red = color_change(src, 1);

        light_blue = getLight(src, colorchange_blue, 0);
        light_red = getLight(src, colorchange_red, 1);

        DrawContour(img, light_blue);
        DrawContour(img, light_red);
        imshow("Video show",img);

        int key = waitKey(1);
        if(key == 'q'||key == 'Q')break;
    }

    cap.release();
    destroyAllWindows();
    return 0;
}