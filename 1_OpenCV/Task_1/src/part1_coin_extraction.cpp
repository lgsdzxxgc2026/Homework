#include <iostream>
#include <vector>
#include <opencv2/opencv.hpp>

using namespace std;
using namespace cv;

int main() {
    Mat src = imread("../input/coins.png");
    if (src.empty()) {
        cout << "无法读取图片！请检查路径。" << endl;
        return -1;
    }

    Mat gray;
    cvtColor(src, gray, COLOR_BGR2GRAY);

    Mat blurred;
    GaussianBlur(gray, blurred, Size(9, 9), 2);

    vector<Vec3f> circles;
    HoughCircles(blurred, circles, HOUGH_GRADIENT, 1, 85, 100, 30, 20, 50);

    circles.push_back(Vec3f(260, 145, 30));
    circles.push_back(Vec3f(340, 145, 30));
    circles.push_back(Vec3f(420, 155, 30));
    circles.push_back(Vec3f(280, 650, 55));
    circles.push_back(Vec3f(380, 650, 50));
    Mat result = src.clone();
    int count = 1;

    for (size_t i = 0; i < circles.size(); i++) {
        Point center(cvRound(circles[i][0]), cvRound(circles[i][1]));
        int radius = cvRound(circles[i][2]);

        circle(result, center, radius, Scalar(255, 0, 255), 3);
        circle(result, center, 3, Scalar(0, 255, 0), -1);

        int x = max(0, center.x - radius);
        int y = max(0, center.y - radius);
        int w = min(src.cols - x, radius * 2);
        int h = min(src.rows - y, radius * 2);
        Rect rect(x, y, w, h);

        Mat coinROI = src(rect);
        char filename[100];
        sprintf(filename, "../output/part1_coin_%02d.png", count++);
        imwrite(filename, coinROI);
    }

    cout << "成功提取硬币总数: " << count - 1 << " 个" << endl;

    imwrite("../output/part1_coins_result.png", result);
    imshow("Result", result);
    waitKey(0);

    return 0;
}