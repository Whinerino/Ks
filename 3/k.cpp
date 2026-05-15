#include <opencv2/opencv.hpp>
#include <iostream>
#include <vector>

using namespace std;
using namespace cv;

void repair_holes(Mat& binary_map) {
    Mat temp = binary_map.clone();
    
    // Если угол белый - заливаем
    if (temp.at<uchar>(0, 0) == 255) {
        temp.at<uchar>(0, 0) = 0;
    }
    
    Mat mask = Mat::zeros(temp.rows + 2, temp.cols + 2, CV_8U);
    floodFill(temp, mask, Point(0, 0), Scalar(255));
    bitwise_not(temp, temp);
    binary_map = binary_map | temp;
}

int main() {
    Mat original_image = imread("input.jpg", IMREAD_COLOR);
    if (original_image.empty()) {
        cout << "Ошибка: нет input.jpg" << endl;
        return -1;
    }
    
    Mat processed_image = original_image.clone();
    
    CascadeClassifier eye_detector("haarcascade_eye.xml");
    if (eye_detector.empty()) {
        cout << "Ошибка: нет haarcascade_eye.xml" << endl;
        return -1;
    }
    
    vector<Rect> detected_eyes;
    eye_detector.detectMultiScale(original_image, detected_eyes, 1.3, 5, 0, Size(40, 40));
    
    for (const auto& rect : detected_eyes) {
        Mat eye = original_image(rect);
        vector<Mat> channels(3);
        split(eye, channels);
        
        Mat r = channels[2];
        Mat b = channels[0];
        Mat g = channels[1];
        
        // Красные пиксели
        Mat blue_green_sum;
        add(b, g, blue_green_sum);
        
        Mat red_zone;
        compare(r, 100, red_zone, CMP_GT);
        Mat condition2;
        compare(r, blue_green_sum, condition2, CMP_GT);
        
        Mat mask;
        bitwise_and(red_zone, condition2, mask);
        mask.convertTo(mask, CV_8U, 255);
        
        repair_holes(mask);
        
        Mat kernel = getStructuringElement(MORPH_RECT, Size(3, 3));
        dilate(mask, mask, kernel, Point(-1, -1), 3);
        
        // Яркость
        Mat gray_eye;
        cvtColor(eye, gray_eye, COLOR_BGR2GRAY);
        cvtColor(gray_eye, gray_eye, COLOR_GRAY2BGR);
        
        gray_eye.copyTo(processed_image(rect), mask);
    }
    
    imshow("Original", original_image);
    imshow("Corrected", processed_image);
    waitKey(0);
    
    return 0;
}