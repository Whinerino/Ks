#include <opencv2/opencv.hpp>
#include <iostream>
#include <vector>
using namespace std;
using namespace cv;

/*void repair_holes(Mat& binary_map)
{
 Mat filled_map = binary_map.clone();
 floodFill(filled_map, Point(0, 0), Scalar(255));
 Mat inverted_map;
 bitwise_not(filled_map, inverted_map);
 binary_map = inverted_map | binary_map;
}

int main() 
{
 Mat original_image = imread("input.jpg", IMREAD_COLOR);
 Mat processed_image = original_image.clone();
 CascadeClassifier eye_detector("haarcascade_eye.xml");
 vector <Rect> detected_eyes;
 eye_detector.detectMultiScale(original_image, detected_eyes, 1.5, 4, 0 | CASCADE_SCALE_IMAGE, Size(50, 50));
 for (const auto& eye_rect : detected_eyes) 
 {
  Mat eye_area = original_image(eye_rect);
  vector <Mat> channels(3);
  split(eye_area, channels);
  Mat blue_ch = channels[0];
  Mat green_ch = channels[1];
  Mat red_ch = channels[2];
  Mat blue_green_sum;
  add(blue_ch, green_ch, blue_green_sum);
  Mat red_zone = (red_ch > 150) & (red_ch > blue_green_sum);
  red_zone.convertTo(red_zone, CV_8U, 255);
  Mat refined_zone = red_zone.clone();
  repair_holes(refined_zone);
  Mat kernel = Mat();
  Mat expanded_zone;
  dilate(refined_zone, expanded_zone, kernel, Point(-1, -1), 3, 1, 1);
  Mat average_color;
  divide(blue_green_sum, 2, average_color);
  Mat corrected_eye = eye_area.clone();
  average_color.copyTo(channels[2], expanded_zone);
  average_color.copyTo(channels[1], expanded_zone);
  average_color.copyTo(channels[0], expanded_zone);
  merge(channels, corrected_eye);
  corrected_eye.copyTo(processed_image(eye_rect));
 }
 imshow("Original with Red Eyes", original_image);
 imshow("Corrected Image", processed_image);
 waitKey(0);
 return 0;
}*/

void repair_holes(Mat& binary_map) {
    Mat filled_map = binary_map.clone();
    floodFill(filled_map, Point(0, 0), Scalar(255));
    Mat inverted_map;
    bitwise_not(filled_map, inverted_map);
    binary_map = inverted_map | binary_map;
}

int main() {
    Mat original_image = imread("input.jpg", IMREAD_COLOR);
    Mat processed_image = original_image.clone();
    CascadeClassifier eye_detector("haarcascade_eye.xml");
    vector<Rect> detected_eyes;
    eye_detector.detectMultiScale(original_image, detected_eyes, 1.5, 4, 0 | CASCADE_SCALE_IMAGE, Size(50, 50));

    for (const auto& eye_rect : detected_eyes) 
    {
        Mat eye_area = original_image(eye_rect);
        vector<Mat> channels;
        split(eye_area, channels);
        Mat blue_ch = channels[0];
        Mat green_ch = channels[1];
        Mat red_ch = channels[2];
        Mat blue_green_sum;
        add(blue_ch, green_ch, blue_green_sum);
        Mat red_zone = (red_ch > 150) & (red_ch > blue_green_sum);
        red_zone.convertTo(red_zone, CV_8U, 255);
        Mat refined_zone = red_zone.clone();
        repair_holes(refined_zone);
        Mat kernel = getStructuringElement(MORPH_RECT, Size(3, 3));
        Mat expanded_zone;
        dilate(refined_zone, expanded_zone, kernel, Point(-1, -1), 3);

        Mat brightness;
        addWeighted(red_ch, 0.3, green_ch, 0.59, 0, brightness);
        addWeighted(brightness, 1.0, blue_ch, 0.114, 0, brightness);
        vector<Mat> gray_channels(3);
        gray_channels[0] = brightness; 
        gray_channels[1] = brightness; 
        gray_channels[2] = brightness; 
        Mat gray_eye;
        merge(gray_channels, gray_eye);
        Mat corrected_eye = eye_area.clone();
        gray_eye.copyTo(corrected_eye, expanded_zone);
        corrected_eye.copyTo(processed_image(eye_rect));
    }

    imshow("Original with Red Eyes", original_image);
    imshow("Corrected Image", processed_image);
    waitKey(0);
    return 0;
}
