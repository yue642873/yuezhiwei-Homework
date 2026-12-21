#include "armor_detector_impl.h"

#include <opencv2/imgproc.hpp>

#include <algorithm>
#include <cmath>
#include <vector>

using namespace cv;
using namespace std;

// Keep the HSV thresholds from the supplied source code unchanged.
static const Scalar lower_red(0, 110, 255);
static const Scalar upper_red(34, 210, 255);
static const Scalar lower_blue(75, 120, 255);
static const Scalar upper_blue(110, 215, 255);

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

// Original color extraction and morphology parameters are retained.
static Mat color_change(const Mat& img, int flag)
{
    Mat imgHSV, mask, imgblur, imgDil, imgEX,imgErode;
    cvtColor(img, imgHSV, COLOR_BGR2HSV);

    if (flag == 0)
        inRange(imgHSV, lower_blue, upper_blue, mask);
    else
        inRange(imgHSV, lower_red, upper_red, mask);

    GaussianBlur(mask, imgblur, Size(3, 3), 2, 0);

    Mat kernel = getStructuringElement(MORPH_RECT, Size(3, 3));
    dilate(imgblur, imgDil, kernel);
     erode(imgDil,imgErode,kernel);


    Mat kernel2 = getStructuringElement(MORPH_RECT, Size(5, 7));
    morphologyEx(imgErode, imgEX, MORPH_CLOSE, kernel2);

    return imgEX;
}

// Original contour, minAreaRect and light filtering logic are retained.
static vector<Light> getLight(const Mat& colorchange, int flag)
{
    vector<vector<Point>> contours;
    vector<Vec4i> hierarchy;
    vector<Light> lights;

    Mat contourInput = colorchange.clone();
    findContours(contourInput, contours, hierarchy,
                 RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);

    for (int i = 0; i < static_cast<int>(contours.size()); i++)
    {
        double area = contourArea(contours[i]);
        if (area < 100)
            continue;

        RotatedRect boundRect = minAreaRect(contours[i]);
        Point2f points[4];
        Point2f temp;
        Point2f top, bottom;

        boundRect.points(points);
        for (int j = 0; j < 4; j++)
        {
            for (int k = 0; k < 3 - j; k++)
            {
                if (points[k].y < points[k + 1].y)
                {
                    temp = points[k];
                    points[k] = points[k + 1];
                    points[k + 1] = temp;
                }
            }
        }

        if (points[0].x > points[1].x)
        {
            temp = points[0];
            points[0] = points[1];
            points[1] = temp;
        }

        if (points[3].x > points[2].x)
        {
            temp = points[3];
            points[3] = points[2];
            points[2] = temp;
        }

        bottom.x = (points[0].x + points[1].x) / 2;
        bottom.y = (points[0].y + points[1].y) / 2;
        top.x = (points[2].x + points[3].x) / 2;
        top.y = (points[2].y + points[3].y) / 2;

        float w = abs(points[0].x - points[1].x);
        float h = abs(top.y - bottom.y);

        // Original filtering thresholds are retained.
        if (w / h > 0.75)
            continue;

        if (atan2(w, h) > 0.75)
            continue;

        Light light;
        light.bottom = bottom;
        light.color = flag;
        light.h = h;
        light.top = top;
        light.w = w;
        light.distance = norm(top - bottom);
        light.center.x = (top.x + bottom.x) / 2;
        light.center.y = (top.y + bottom.y) / 2;

        lights.push_back(light);
    }

    return lights;
}

static Point2i toPoint2i(const Point2f& point)
{
    return Point2i(cvRound(point.x), cvRound(point.y));
}

// The original DrawContour pairing conditions are retained.
// This function only returns coordinates and performs no drawing.
static vector<vector<Point2i>> pairLights(vector<Light> lights)
{
    vector<vector<Point2i>> detections;

    if (lights.size() <= 1)
        return detections;

    Light temp;
    for (int i = 0; i < static_cast<int>(lights.size()); i++)
    {
        for (int j = 0; j < static_cast<int>(lights.size()) - i - 1; j++)
        {
            if (lights[j].top.x > lights[j + 1].top.x)
            {
                temp = lights[j];
                lights[j] = lights[j + 1];
                lights[j + 1] = temp;
            }
        }
    }

    for (int i = 0; i < static_cast<int>(lights.size()) - 1; i++)
    {
        for (int j = i + 1; j < static_cast<int>(lights.size()); j++)
        {
            if(lights[i].flag == 0) continue;
            if (abs(lights[i].distance - lights[j].distance) > 45)
                continue;

            if (norm(lights[i].center - lights[j].center) >
                    6 * lights[i].distance ||
                norm(lights[i].center - lights[j].center) <
                    0.5 * lights[i].distance)
                continue;

            float x = abs(lights[j].center.x - lights[i].center.x);
            float y = abs(lights[j].center.y - lights[i].center.y);
            double angle = atan2(y, x);

            if (angle > 0.75)
                continue;

            // Required evaluator order:
            // left-top, left-bottom, right-bottom, right-top.
            vector<Point2i> corners;
            corners.reserve(4);
            corners.push_back(toPoint2i(lights[i].top));
            corners.push_back(toPoint2i(lights[i].bottom));
            corners.push_back(toPoint2i(lights[j].bottom));
            corners.push_back(toPoint2i(lights[j].top));

            detections.push_back(corners);
            lights[i].flag = 0;lights[j].flag = 0;
        }
    }

    return detections;
}

std::vector<std::vector<cv::Point2i>> Detect(const cv::Mat& bgr)
{
    vector<vector<Point2i>> result;

    // Invalid or empty input is treated as no detection.
    if (bgr.empty() || bgr.type() != CV_8UC3)
        return result;

    // Both colors are processed from the same original BGR frame.
    Mat blueMask = color_change(bgr, 0);
    Mat redMask = color_change(bgr, 1);

    vector<Light> blueLights = getLight(blueMask, 0);
    vector<Light> redLights = getLight(redMask, 1);

    vector<vector<Point2i>> blueTargets = pairLights(blueLights);
    vector<vector<Point2i>> redTargets = pairLights(redLights);

    result.reserve(blueTargets.size() + redTargets.size());
    result.insert(result.end(), blueTargets.begin(), blueTargets.end());
    result.insert(result.end(), redTargets.begin(), redTargets.end());

    return result;
}