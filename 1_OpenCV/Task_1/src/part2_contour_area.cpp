#include <opencv2/imgcodecs.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include <iostream>

using namespace std;
using namespace cv;

int pt = 100; 
Mat imgOriginal, imgDia;

void getContours(Mat imgDia, Mat img) {
    vector<vector<Point>> contours;
    vector<Vec4i> hierarchy;

    Mat tempDia = imgDia.clone();
    findContours(tempDia, contours, hierarchy, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);

    vector<vector<Point>> conPloy(contours.size());
    vector<Rect> boundRect(contours.size());

    for (int i = 0; i < contours.size(); i++) {
        int area = contourArea(contours[i]);

        if (area >= pt) {
            float peri = arcLength(contours[i], true);
            approxPolyDP(contours[i], conPloy[i], 0.02 * peri, true);

            boundRect[i] = boundingRect(conPloy[i]);
            int objCor = (int)conPloy[i].size();
            
            int cx = boundRect[i].x + boundRect[i].width / 2;
            int cy = boundRect[i].y + boundRect[i].height / 2;

            string objectType;
            Scalar color;

            if (objCor == 3) {
                objectType = "Triangle";
                color = Scalar(0, 255, 255); 
            } else if (objCor == 4) {
                objectType = "Rectangle";
                color = Scalar(0, 255, 255); 
            } else if (objCor == 5) {
                objectType = "Pentagon";
                color = Scalar(255, 0, 0); 
            } else if (objCor == 6) {
                objectType = "Hexagon";  
                color = Scalar(255, 255, 255); 
            } else {
                objectType = "Unknown";
                color = Scalar(0, 0, 255);
            }
            putText(img, objectType, Point(cx, cy), FONT_HERSHEY_COMPLEX, 0.75, color, 2);
            circle(img, Point(cx, cy), 5, Scalar(255, 255, 255), FILLED);
            
            drawContours(img, contours, i, Scalar(255, 0, 255), 2);
        }
    }
}

void on_trackbar(int, void*) {
    Mat imgDraw = imgOriginal.clone();
    getContours(imgDia, imgDraw);
    imshow("img", imgDraw);
}

int main() {
    string path = "../input/shapes.png";
    Mat img = imread(path);
    
    if (img.empty()) {
        cout << "无法加载图像！" << endl;
        return -1;
    }

    imgOriginal = img.clone(); 

    Mat imgGry, imgBlur, imgCanny;
    
    cvtColor(img, imgGry, COLOR_BGR2GRAY);
    GaussianBlur(imgGry, imgBlur, Size(3, 3), 3, 0);
    Canny(imgBlur, imgCanny, 25, 75);
    
    Mat kernel = getStructuringElement(MORPH_RECT, Size(3, 3));
    dilate(imgCanny, imgDia, kernel); 
    getContours(imgDia, img);
    imshow("img", img);

    string road = "../output";
    string filePath = road + "/part2_result.png";
    imwrite(filePath,img);

    namedWindow("Trackbars", (640, 200)); 
    createTrackbar("Min Area", "Trackbars", &pt, 100000, on_trackbar);

    while (true) {
        int key = waitKey(1);
        if (key == 'q' || key == 'Q') break;
    }
    return 0;
}