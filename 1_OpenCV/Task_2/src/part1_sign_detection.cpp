#include<opencv2/imgcodecs.hpp>
#include<opencv2/highgui.hpp>
#include<opencv2/imgproc.hpp>
#include <iostream>
#include <cfloat>
#include <algorithm>

using namespace cv;
using namespace std;

Mat imgHSV1,imgHSV2,imgHSV3;
Mat maskblue1,maskblue2,maskblue3;
Mat maskgreen1,maskgreen2,maskgreen3;
Mat maskblue_canny1,maskblue_canny2,maskblue_canny3;
Mat maskgreen_canny1,maskgreen_canny2,maskgreen_canny3;
Mat maskblue_Dil1,maskblue_Dil2,maskblue_Dil3;
Mat maskgreen_Dil1,maskgreen_Dil2,maskgreen_Dil3;




void getContoue(Mat imgDil, Mat img)
{
    Mat imgCrop, matrix;
    vector<vector<Point>> contours;
    vector<Vec4i> hierarchy;

    findContours(imgDil, contours, hierarchy,
                 RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);

    for (int i = 0; i < contours.size(); i++)
    {
        double area = contourArea(contours[i]);

        if (area < 1000)
            continue;

        // 获取最小外接旋转矩形
        RotatedRect boundRect = minAreaRect(contours[i]);

        Point2f points[4];
        boundRect.points(points);

        // 绘制红色检测框
        for (int j = 0; j < 4; j++)
        {
            line(img, points[j], points[(j + 1) % 4],
                 Scalar(0, 0, 255), 3);
        }

        
// 寻找图像中位置最高的那条边，作为指示牌上边缘
int topEdge = 0;
float minY = FLT_MAX;

for (int j = 0; j < 4; j++)
{
    Point2f a = points[j];
    Point2f b = points[(j + 1) % 4];

    float midY = (a.y + b.y) / 2.0f;

    if (midY < minY)
    {
        minY = midY;
        topEdge = j;
    }
}

// 获取上边缘两个端点
Point2f a = points[topEdge];
Point2f b = points[(topEdge + 1) % 4];

// 按照从左到右排列四个角点
Point2f src[4];

if (a.x < b.x)
{
    src[0] = a;                         // 左上
    src[1] = b;                         // 右上
    src[2] = points[(topEdge + 2) % 4]; // 右下
    src[3] = points[(topEdge + 3) % 4]; // 左下
}
else
{
    src[0] = b;
    src[1] = a;
    src[2] = points[(topEdge + 3) % 4];
    src[3] = points[(topEdge + 2) % 4];
}

// 计算输出宽高
int w = (int)max(
    norm(src[1] - src[0]),
    norm(src[2] - src[3])
);

int h = (int)max(
    norm(src[3] - src[0]),
    norm(src[2] - src[1])
);

if (w <= 0 || h <= 0)
    continue;

// 目标矩形：左上、右上、右下、左下
Point2f dst[4] = {
    Point2f(0, 0),
    Point2f(w - 1, 0),
    Point2f(w - 1, h - 1),
    Point2f(0, h - 1)
};

// 透视变换
Mat matrix = getPerspectiveTransform(src, dst);

Mat imgCrop;

warpPerspective(img, imgCrop, matrix, Size(w, h));

imshow("imgCut_" + to_string(i), imgCrop);


        // 显示裁剪结果
        imshow("imgCut_" + to_string(i), imgCrop);
    }
}


int main ()
{
    string path1 = "../images/test1.png";
    string path2 = "../images/test2.png";
    string path3 = "../images/test3.png";

    Mat img1 =imread(path1);
    if (img1.empty()) {
        cout << "无法读取图片，请检查路径: " << path1 << endl;
        return -1;}

        Mat img1green =imread(path1);
    if (img1green.empty()) {
        cout << "无法读取图片，请检查路径: " << path1 << endl;
        return -1;}

        Mat img1blue =imread(path1);
    if (img1blue.empty()) {
        cout << "无法读取图片，请检查路径: " << path1 << endl;
        return -1;}

    Mat img2 =imread(path2);
    if (img2.empty()) {
        cout << "无法读取图片，请检查路径: " << path1 << endl;
        return -1;}

        Mat img2green =imread(path2);
    if (img2green.empty()) {
        cout << "无法读取图片，请检查路径: " << path1 << endl;
        return -1;}

        Mat img2blue =imread(path2);
    if (img2blue.empty()) {
        cout << "无法读取图片，请检查路径: " << path1 << endl;
        return -1;}

    
    Mat img3 =imread(path3);
    if (img3.empty()) {
        cout << "无法读取图片，请检查路径: " << path1 << endl;
        return -1;}

        Mat img3green =imread(path3);
    if (img3.empty()) {
        cout << "无法读取图片，请检查路径: " << path1 << endl;
        return -1;}

        Mat img3blue =imread(path3);
    if (img3.empty()) {
        cout << "无法读取图片，请检查路径: " << path1 << endl;
        return -1;}


    Scalar lower_green(78,100, 50);
    Scalar upper_green(90, 255, 255);
    Scalar lower_blue(85 ,40 ,35);
    Scalar upper_blue(140 ,255 ,255);


    cvtColor(img1,imgHSV1,COLOR_BGR2HSV);
    inRange(imgHSV1 , lower_green ,upper_green , maskgreen1);
    cvtColor(img1,imgHSV1,COLOR_BGR2HSV);
    inRange(imgHSV1 , lower_blue ,upper_blue , maskblue1);
    cvtColor(img2,imgHSV2,COLOR_BGR2HSV);
    inRange(imgHSV2 , lower_green ,upper_green , maskgreen2);
    cvtColor(img2,imgHSV2,COLOR_BGR2HSV);
    inRange(imgHSV2 , lower_blue ,upper_blue , maskblue2);
    cvtColor(img3,imgHSV3,COLOR_BGR2HSV);
    inRange(imgHSV3 , lower_green ,upper_green , maskgreen3);
    cvtColor(img3,imgHSV3,COLOR_BGR2HSV);
    inRange(imgHSV3 , lower_blue ,upper_blue , maskblue3);


    Mat kernel = getStructuringElement(MORPH_RECT, Size(3, 3));
    Canny(maskgreen1, maskgreen_canny1, 25, 75);
    dilate(maskgreen_canny1, maskgreen_Dil1, kernel); 

    Canny(maskblue1, maskblue_canny1, 25, 75);
    dilate(maskblue_canny1, maskblue_Dil1, kernel); 

    Canny(maskgreen2, maskgreen_canny2, 25, 75);
    dilate(maskgreen_canny2, maskgreen_Dil2, kernel); 

    Canny(maskblue2, maskblue_canny2, 25, 75);
    dilate(maskblue_canny2, maskblue_Dil2, kernel); 

    Canny(maskgreen3, maskgreen_canny3, 25, 75);
    dilate(maskgreen_canny3, maskgreen_Dil3, kernel); 

    Canny(maskblue3, maskblue_canny3, 25, 75);
    dilate(maskblue_canny3, maskblue_Dil3, kernel); 

    getContoue(maskgreen_canny1,img1green);
    getContoue(maskblue_canny1,img1blue);
    getContoue(maskgreen_canny2,img2green);
    getContoue(maskblue_canny2,img2blue);
    getContoue(maskgreen_canny3,img3green);
    getContoue(maskblue_canny3,img3blue);
        
    imshow("Image1green",img1green);
    imshow("Image1blue",img1blue);
    imshow("Image2green",img2green);
    imshow("Image2blue",img2blue);
    imshow("Image3green",img3green);
    imshow("Image3blue",img3blue);
    
    waitKey(0);
   
}
