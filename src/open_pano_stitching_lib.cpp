// File: main.cc
// Date: Wed Jun 17 20:29:58 2015 +0800
// Author: Yuxin Wu
#include"open_pano_stitching_lib.h"

#include "opencv2/opencv.hpp"
#define _USE_MATH_DEFINES
#include <cmath>


#include "lib/mat.h"
#include "lib/config.hh"
#include "lib/imgproc.hh"

#include "lib/timer.hh"
#include "stitch/cylstitcher.hh"
#include "stitch/stitcher.hh"

#include <ctime>
#include <cassert>
#include <lib\imgio.cc>


#ifdef DISABLE_JPEG
#define IMGFILE(x) #x ".png"
#else
#define IMGFILE(x) #x ".jpg"
#endif

std::string getFormattedFileName2(int num) {
    std::ostringstream oss;
    oss << std::setw(2) << std::setfill('0') << num;
    return oss.str();
}

void run(Mat32f& res, const std::vector<Mat32f>& input_images) {

    if (config::CYLINDER) {
        pano::CylinderStitcher p(input_images);
        res = p.build();
    }
    else {
        pano::Stitcher p((input_images));
        res = p.build();
    }

    if (config::CROP) {
        int oldw = res.width(), oldh = res.height();
        res = pano::crop(res);
        print_debug("Crop from %dx%d to %dx%d\n", oldw, oldh, res.width(), res.height());
    }
    //{
    //    GuardedTimer tm("Writing image");
    //    pano::write_rgb(IMGFILE(out), res);
    //    std::cout << "write to  " << IMGFILE(out);

    //}
}

template <typename T>
cv::Mat customMatToCvMat(const Mat<T>& customMat) {
    cv::Mat cvMat(customMat.rows(), customMat.cols(), CV_MAKETYPE(cv::DataType<T>::depth, customMat.channels()),
        const_cast<T*>(customMat.ptr()));

    cv::Mat dst2;
    cvMat.convertTo(dst2, CV_8U, 255.0f);
    return dst2;
}


Mat32f cvMatToCustomMat(const cv::Mat& cvMat) {

    cv::Mat cvMat32;
    if (cvMat.channels() == 3) {
        cvMat.convertTo(cvMat32, CV_32FC3, 1.0 / 255.0);
    }
    else if (cvMat.channels() == 1) {
        cv::cvtColor(cvMat, cvMat32, cv::COLOR_GRAY2BGR);
        cvMat32.convertTo(cvMat32, CV_32FC3);
    }
    int rows = cvMat.rows;
    int cols = cvMat.cols;

    Mat32f customMat(rows, cols, 3);

    memcpy(customMat.ptr(), cvMat32.ptr<float>(), sizeof(float) * rows * cols * 3);
    return customMat;
}


void OpenPanoStitch::execute(cv::Mat& dst, std::vector<cv::Mat> images)
{
    std::vector<Mat32f> input_images;

    input_images.reserve(images.size() * sizeof(Mat32f));

    for (int i = 0; i < images.size(); i++) {
        input_images.push_back(cvMatToCustomMat(images[i]));
    }

    Mat32f res;
    run(res, input_images);
    dst = customMatToCvMat(res);
}

void OpenPanoStitch::setCYLINDER(bool value) {
    config::CYLINDER = value;
}

// 设置TRANS变量的值
void OpenPanoStitch::setTRANS(bool value) {
    config::TRANS = value;
}

// 设置CROP变量的值
void OpenPanoStitch::setCROP(bool value) {
    config::CROP = value;
}

// 设置FOCAL_LENGTH变量的值
void OpenPanoStitch::setFOCAL_LENGTH(float value) {
    config::FOCAL_LENGTH = value;
}

// 设置ESTIMATE_CAMERA变量的值
void OpenPanoStitch::setESTIMATE_CAMERA(bool value) {
    config::ESTIMATE_CAMERA = value;
}

// 设置STRAIGHTEN变量的值
void OpenPanoStitch::setSTRAIGHTEN(bool value) {
    config::STRAIGHTEN = value;
}

// 设置MAX_OUTPUT_SIZE变量的值
void OpenPanoStitch::setMAX_OUTPUT_SIZE(int value) {
    config::MAX_OUTPUT_SIZE = value;
}

// 设置ORDERED_INPUT变量的值
void OpenPanoStitch::setORDERED_INPUT(bool value) {
    config::ORDERED_INPUT = value;
}

// 设置LAZY_READ变量的值
void OpenPanoStitch::setLAZY_READ(bool value) {
    config::LAZY_READ = value;
}

// 设置MULTIPASS_BA变量的值
void OpenPanoStitch::setMULTIPASS_BA(int value) {
    config::MULTIPASS_BA = value;
}

// 设置LM_LAMBDA变量的值
void OpenPanoStitch::setLM_LAMBDA(float value) {
    config::LM_LAMBDA = value;
}

// 设置SIFT_WORKING_SIZE变量的值
void OpenPanoStitch::setSIFT_WORKING_SIZE(int value) {
    config::SIFT_WORKING_SIZE = value;
}

// 设置NUM_OCTAVE变量的值
void OpenPanoStitch::setNUM_OCTAVE(int value) {
    config::NUM_OCTAVE = value;
}

// 设置NUM_SCALE变量的值
void OpenPanoStitch::setNUM_SCALE(int value) {
    config::NUM_SCALE = value;
}

// 设置SCALE_FACTOR变量的值
void OpenPanoStitch::setSCALE_FACTOR(float value) {
    config::SCALE_FACTOR = value;
}

// 设置GAUSS_SIGMA变量的值
void OpenPanoStitch::setGAUSS_SIGMA(float value) {
    config::GAUSS_SIGMA = value;
}

// 设置GAUSS_WINDOW_FACTOR变量的值
void OpenPanoStitch::setGAUSS_WINDOW_FACTOR(int value) {
    config::GAUSS_WINDOW_FACTOR = value;
}

// 设置JUDGE_EXTREMA_DIFF_THRES变量的值
void OpenPanoStitch::setJUDGE_EXTREMA_DIFF_THRES(float value) {
    config::JUDGE_EXTREMA_DIFF_THRES = value;
}

// 设置CONTRAST_THRES变量的值
void OpenPanoStitch::setCONTRAST_THRES(float value) {
    config::CONTRAST_THRES = value;
}

// 设置PRE_COLOR_THRES变量的值
void OpenPanoStitch::setPRE_COLOR_THRES(float value) {
    config::PRE_COLOR_THRES = value;
}

// 设置EDGE_RATIO变量的值
void OpenPanoStitch::setEDGE_RATIO(float value) {
    config::EDGE_RATIO = value;
}

// 设置CALC_OFFOpenPanoStitch::set_DEPTH变量的值
void OpenPanoStitch::setCALC_OFFSET_DEPTH(int value) {
    config::CALC_OFFSET_DEPTH = value;
}

// 设置OFFOpenPanoStitch::set_THRES变量的值
void OpenPanoStitch::setOFFSET_THRES(float value) {
    config::OFFSET_THRES = value;
}

// 设置ORI_RADIUS变量的值
void OpenPanoStitch::setORI_RADIUS(float value) {
    config::ORI_RADIUS = value;
}

// 设置ORI_HIST_SMOOTH_COUNT变量的值
void OpenPanoStitch::setORI_HIST_SMOOTH_COUNT(int value) {
    config::ORI_HIST_SMOOTH_COUNT = value;
}

// 设置DESC_HIST_SCALE_FACTOR变量的值
void OpenPanoStitch::setDESC_HIST_SCALE_FACTOR(int value) {
    config::DESC_HIST_SCALE_FACTOR = value;
}

// 设置DESC_INT_FACTOR变量的值
void OpenPanoStitch::setDESC_INT_FACTOR(int value) {
    config::DESC_INT_FACTOR = value;
}

// 设置MATCH_REJECT_NEXT_RATIO变量的值
void OpenPanoStitch::setMATCH_REJECT_NEXT_RATIO(float value) {
    config::MATCH_REJECT_NEXT_RATIO = value;
}

// 设置RANSAC_ITERATIONS变量的值
void OpenPanoStitch::setRANSAC_ITERATIONS(int value) {
    config::RANSAC_ITERATIONS = value;
}

// 设置RANSAC_INLIER_THRES变量的值
void OpenPanoStitch::setRANSAC_INLIER_THRES(double value) {
    config::RANSAC_INLIER_THRES = value;
}

// 设置INLIER_IN_MATCH_RATIO变量的值
void OpenPanoStitch::setINLIER_IN_MATCH_RATIO(float value) {
    config::INLIER_IN_MATCH_RATIO = value;
}

// 设置INLIER_IN_POINTS_RATIO变量的值
void OpenPanoStitch::setINLIER_IN_POINTS_RATIO(float value) {
    config::INLIER_IN_POINTS_RATIO = value;
}

// 设置SLOPE_PLAIN变量的值
void OpenPanoStitch::setSLOPE_PLAIN(float value) {
    config::SLOPE_PLAIN = value;
}

// 设置MULTIBAND变量的值
void OpenPanoStitch::setMULTIBAND(int value) {
    config::MULTIBAND = value;
}
