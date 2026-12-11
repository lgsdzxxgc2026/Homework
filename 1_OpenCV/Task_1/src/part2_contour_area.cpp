#include <iostream>
#include <vector>
#include <string>
#include <opencv2/opencv.hpp>

using namespace std;
using namespace cv;

Mat src, gray, binary, result;
int min_area = 0;      
int max_area = 65000; 

void onTrackbar(int, void*) {
    result = src.clone();
    vector<vector<Point>> contours;

    findContours(binary, contours, RETR_LIST, CHAIN_APPROX_SIMPLE);

    for (size_t i = 0; i < contours.size(); i++) {
        double area = contourArea(contours[i]);
        
        if (area > min_area && area < max_area) {
            drawContours(result, contours, (int)i, Scalar(0, 0, 255), 3);
            
            double peri = arcLength(contours[i], true);
            vector<Point> approx;
            approxPolyDP(contours[i], approx, 0.03 * peri, true);
            
            string shapeName = "";
            int vertices = approx.size();
            
            if (vertices == 3) {
                shapeName = "Triangle";
            } else if (vertices == 4) {
                shapeName = "Rectangle";
            } else if (vertices > 4) {
                double circularity = 4 * CV_PI * area / (peri * peri);
                if (circularity > 0.85 && vertices > 6) {
                    shapeName = "Genshin";
                } else {
                    shapeName = "Poly-" + to_string(vertices);
                }
            }

            Moments m = moments(contours[i]);
            if (m.m00 != 0) {
                int cx = int(m.m10 / m.m00);
                int cy = int(m.m01 / m.m00);
                
                char text[100];
                sprintf(text, "%s: %.0f", shapeName.c_str(), area);
                putText(result, text, Point(cx - 40, cy + 5), FONT_HERSHEY_SIMPLEX, 0.5, Scalar(255, 0, 255), 2);
            }
        }
    }
    imshow("Part 2: Contour Area", result);
}

int main() {
    src = imread("../input/shapes.png");
    if (src.empty()) return -1;

    cvtColor(src, gray, COLOR_BGR2GRAY);
    
    adaptiveThreshold(gray, binary, 255, ADAPTIVE_THRESH_GAUSSIAN_C, THRESH_BINARY_INV, 11, 2);

    namedWindow("Part 2: Contour Area", WINDOW_AUTOSIZE);

    createTrackbar("Min Area", "Part 2: Contour Area", &min_area, 65000, onTrackbar);
    createTrackbar("Max Area", "Part 2: Contour Area", &max_area, 65000, onTrackbar);

    onTrackbar(0, 0);

    while (true) {
        int key = waitKey(10);
        if (key == 'q' || key == 'Q') {
            imwrite("../output/part2_contour_area.png", result);
            break;
        }
    }
    return 0;
}