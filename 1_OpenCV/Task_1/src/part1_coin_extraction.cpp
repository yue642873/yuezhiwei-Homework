#include<opencv2/imgcodecs.hpp>
#include<opencv2/highgui.hpp>
#include<opencv2/imgproc.hpp>
#include <iostream>

using namespace std;
using namespace cv;

int main()
{
    string path = "../input/coins.png";
    Mat img = imread(path);

    if (img.empty())
    {
        cout<<"Path wrong"<<endl;
        return -1;
    }
    Mat imgGry,imgBlur,imgCanny,imgDia,imgErode;

   cvtColor(img,imgGry,COLOR_BGR2GRAY);
   GaussianBlur(imgGry,imgBlur,Size(3,3),3,3);

   vector<Vec3f> circles;
   double dp = 1.5;
    double minDist = 55;
    double param1 = 100;
    double param2 = 60;

    int min_radius = 25;
    int max_radius = 50;
   HoughCircles(imgBlur , circles , HOUGH_GRADIENT , dp , minDist , param1 , param2 , min_radius , max_radius);

   for (size_t i = 0; i < circles.size(); i++)
   {
    Point center(cvRound(circles[i][0]),cvRound(circles[i][1]));

    int radius = cvRound(circles[i][2]);

    circle(img, center, 3, Scalar(0, 255, 0), -1, 8, 0);

    circle(img, center, radius, Scalar(0, 0, 255), 3, 8, 0);

    int x = center.x - radius;
    int y = center.y - radius;
    int w = radius * 2;
    int h = radius * 2;

    Mat coin = img(Rect(x,y,w,h)).clone();

     string filename =
        "../output/part1_coin_" + to_string(i + 1) + ".png";

        imwrite(filename, coin);


   }

   imshow("Round",img);
   waitKey(0);

    return 0;
}