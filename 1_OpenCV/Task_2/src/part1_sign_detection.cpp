#include <iostream>
#include <vector>
#include <string>
#include <opencv2/opencv.hpp>

using namespace std;
using namespace cv;

vector<Point2f> sortCorners(vector<Point2f> corners) {
    vector<Point2f> result(4);
    vector<float> sum, diff;
    for (int i = 0; i < 4; i++) {
        sum.push_back(corners[i].x + corners[i].y);
        diff.push_back(corners[i].y - corners[i].x);
    }
    result[0] = corners[min_element(sum.begin(), sum.end()) - sum.begin()];
    result[2] = corners[max_element(sum.begin(), sum.end()) - sum.begin()];
    result[1] = corners[min_element(diff.begin(), diff.end()) - diff.begin()];
    result[3] = corners[max_element(diff.begin(), diff.end()) - diff.begin()];
    return result;
}

Mat fitToBox(Mat img, int boxW, int boxH) {
    Mat box = Mat(boxH, boxW, CV_8UC3, Scalar(255, 255, 255));
    if (img.empty()) return box;

    float ratio = min((float)boxW / img.cols, (float)boxH / img.rows);
    Mat resized;
    resize(img, resized, Size((int)(img.cols * ratio), (int)(img.rows * ratio)));

    int offsetX = (boxW - resized.cols) / 2;
    int offsetY = (boxH - resized.rows) / 2;
    resized.copyTo(box(Rect(offsetX, offsetY, resized.cols, resized.rows)));
    return box;
}

void processImage(string imageName, int imgIndex) {
    string path = "../images/" + imageName;
    Mat src = imread(path);
    if (src.empty()) return;

    Mat hsv;
    cvtColor(src, hsv, COLOR_BGR2HSV);

    Mat mask_blue, mask_green;
    inRange(hsv, Scalar(100, 120, 80), Scalar(130, 255, 255), mask_blue);
    inRange(hsv, Scalar(45, 120, 80), Scalar(85, 255, 255), mask_green);

    Mat kernel = getStructuringElement(MORPH_RECT, Size(9, 9));
    morphologyEx(mask_blue, mask_blue, MORPH_CLOSE, kernel);
    morphologyEx(mask_blue, mask_blue, MORPH_OPEN, kernel);
    morphologyEx(mask_green, mask_green, MORPH_CLOSE, kernel);
    morphologyEx(mask_green, mask_green, MORPH_OPEN, kernel);

    vector<vector<Point>> contours_blue, contours_green;
    findContours(mask_blue, contours_blue, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);
    findContours(mask_green, contours_green, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);

    Mat res_blue = src.clone();
    Mat res_green = src.clone();
    Mat warped_blue, warped_green;

    double max_a_blue = 0; vector<Point> best_blue;
    for (auto& c : contours_blue) {
        double a = contourArea(c);
        if (a > max_a_blue && a > 2000) { max_a_blue = a; best_blue = c; }
    }
    if (max_a_blue > 0) {
        RotatedRect mr = minAreaRect(best_blue);
        Point2f pts[4]; mr.points(pts);
        vector<Point2f> srcPts = sortCorners({pts[0], pts[1], pts[2], pts[3]});
        float w = max(norm(srcPts[0]-srcPts[1]), norm(srcPts[2]-srcPts[3]));
        float h = max(norm(srcPts[0]-srcPts[3]), norm(srcPts[1]-srcPts[2]));
       vector<Point2f> dstPts;
dstPts.push_back(Point2f(0, 0));
dstPts.push_back(Point2f(w - 1, 0));
dstPts.push_back(Point2f(w - 1, h - 1));
dstPts.push_back(Point2f(0, h - 1));
Mat M = getPerspectiveTransform(srcPts, dstPts);
        warpPerspective(src, warped_blue, M, Size((int)w, (int)h));
        imwrite("../blue/part1_blue_" + to_string(imgIndex) + ".png", warped_blue);
        drawContours(res_blue, vector<vector<Point>>{best_blue}, 0, Scalar(255, 0, 0), 3);
    }

    double max_a_green = 0; vector<Point> best_green;
    for (auto& c : contours_green) {
        double a = contourArea(c);
        if (a > max_a_green && a > 2000) { max_a_green = a; best_green = c; }
    }
    if (max_a_green > 0) {
        RotatedRect mr = minAreaRect(best_green);
        Point2f pts[4]; mr.points(pts);
        vector<Point2f> srcPts = sortCorners({pts[0], pts[1], pts[2], pts[3]});
        float w = max(norm(srcPts[0]-srcPts[1]), norm(srcPts[2]-srcPts[3]));
        float h = max(norm(srcPts[0]-srcPts[3]), norm(srcPts[1]-srcPts[2]));
        vector<Point2f> dstPts = {
        Point2f(0, 0), 
        Point2f(w - 1, 0), 
        Point2f(w - 1, h - 1), 
        Point2f(0, h - 1)
    };
    Mat M = getPerspectiveTransform(srcPts, dstPts);
        warpPerspective(src, warped_green, M, Size((int)w, (int)h));
        imwrite("../green/part1_green_" + to_string(imgIndex) + ".png", warped_green);
        drawContours(res_green, vector<vector<Point>>{best_green}, 0, Scalar(0, 255, 0), 3);
    }

    int boxW = 300, boxH = 300;
    int margin = 30;
    int textH = 30;
    int cellH = boxH + textH;

    int canvasW = margin * 4 + boxW * 3;
    int canvasH = margin * 3 + cellH * 2;

    Mat final_img = Mat(canvasH, canvasW, CV_8UC3, Scalar(255, 255, 255));

    Mat p_src = fitToBox(src, boxW, boxH);
    Mat p_blue_res = fitToBox(res_blue, boxW, boxH);
    Mat p_blue_ind = fitToBox(warped_blue, boxW, boxH);
    Mat p_green_res = fitToBox(res_green, boxW, boxH);
    Mat p_green_ind = fitToBox(warped_green, boxW, boxH);

    auto drawCell = [&](Mat img, string label, int col, int row) {
        int x = margin + col * (boxW + margin);
        int y = margin + row * (cellH + margin);
        putText(final_img, label, Point(x, y + 20), FONT_HERSHEY_SIMPLEX, 0.6, Scalar(0, 0, 0), 1);
        img.copyTo(final_img(Rect(x, y + textH, boxW, boxH)));
    };

    drawCell(p_src, "ORG", 0, 0);
    drawCell(p_blue_res, "RESULT1", 1, 0);
    drawCell(p_blue_ind, "INDICATOR1", 2, 0);

    drawCell(p_src, "ORG", 0, 1);
    drawCell(p_green_res, "RESULT2", 1, 1);
    drawCell(p_green_ind, "INDICATOR2", 2, 1);

    imwrite("../images/part1_result_example_" + to_string(imgIndex) + ".png", final_img);
    imshow("Result " + to_string(imgIndex), final_img);
}

int main() {
    processImage("test1.png", 1);
    processImage("test2.png", 2);
    processImage("test3.png", 3);
    waitKey(0);
    return 0;
}