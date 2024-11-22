#pragma once

#include "opencv2/opencv.hpp"

namespace OpenPanoStitch {

    __declspec(dllexport) void execute(cv::Mat& dst, std::vector<cv::Mat> images);
    // 设置CYLINDER变量的值
    __declspec(dllexport) void setCYLINDER(bool value);

    // 设置TRANS变量的值
    __declspec(dllexport) void setTRANS(bool value);

    // 设置CROP变量的值
    __declspec(dllexport) void setCROP(bool value);

    // 设置FOCAL_LENGTH变量的值
    __declspec(dllexport) void setFOCAL_LENGTH(float value);

    // 设置ESTIMATE_CAMERA变量的值
    __declspec(dllexport) void setESTIMATE_CAMERA(bool value);

    // 设置STRAIGHTEN变量的值
    __declspec(dllexport) void setSTRAIGHTEN(bool value);

    // 设置MAX_OUTPUT_SIZE变量的值
    __declspec(dllexport) void setMAX_OUTPUT_SIZE(int value);

    // 设置ORDERED_INPUT变量的值
    __declspec(dllexport) void setORDERED_INPUT(bool value);

    // 设置LAZY_READ变量的值
    __declspec(dllexport)  void setLAZY_READ(bool value);

    // 设置MULTIPASS_BA变量的值
    __declspec(dllexport) void setMULTIPASS_BA(int value);

    // 设置LM_LAMBDA变量的值
    __declspec(dllexport)  void setLM_LAMBDA(float value);

    // 设置SIFT_WORKING_SIZE变量的值
    __declspec(dllexport) void setSIFT_WORKING_SIZE(int value);

    // 设置NUM_OCTAVE变量的值
    __declspec(dllexport) void setNUM_OCTAVE(int value);

    // 设置NUM_SCALE变量的值
    __declspec(dllexport) void setNUM_SCALE(int value);

    // 设置SCALE_FACTOR变量的值
    __declspec(dllexport) void setSCALE_FACTOR(float value);

    // 设置GAUSS_SIGMA变量的值
    __declspec(dllexport)  void setGAUSS_SIGMA(float value);

    // 设置GAUSS_WINDOW_FACTOR变量的值
    __declspec(dllexport)  void setGAUSS_WINDOW_FACTOR(int value);

    // 设置JUDGE_EXTREMA_DIFF_THRES变量的值
    __declspec(dllexport) void setJUDGE_EXTREMA_DIFF_THRES(float value);

    // 设置CONTRAST_THRES变量的值
    __declspec(dllexport) void setCONTRAST_THRES(float value);

    // 设置PRE_COLOR_THRES变量的值
    __declspec(dllexport) void setPRE_COLOR_THRES(float value);

    // 设置EDGE_RATIO变量的值
    __declspec(dllexport) void setEDGE_RATIO(float value);

    // 设置CALC_OFFSET_DEPTH变量的值
    __declspec(dllexport) void setCALC_OFFSET_DEPTH(int value);

    // 设置OFFSET_THRES变量的值
    __declspec(dllexport) void setOFFSET_THRES(float value);

    // 设置ORI_RADIUS变量的值
    __declspec(dllexport) void setORI_RADIUS(float value);

    // 设置ORI_HIST_SMOOTH_COUNT变量的值
    __declspec(dllexport) void setORI_HIST_SMOOTH_COUNT(int value);

    // 设置DESC_HIST_SCALE_FACTOR变量的值
    __declspec(dllexport)  void setDESC_HIST_SCALE_FACTOR(int value);

    // 设置DESC_INT_FACTOR变量的值
    __declspec(dllexport) void setDESC_INT_FACTOR(int value);

    // 设置MATCH_REJECT_NEXT_RATIO变量的值
    __declspec(dllexport) void setMATCH_REJECT_NEXT_RATIO(float value);

    // 设置RANSAC_ITERATIONS变量的值
    __declspec(dllexport) void setRANSAC_ITERATIONS(int value);

    // 设置RANSAC_INLIER_THRES变量的值
    __declspec(dllexport) void setRANSAC_INLIER_THRES(double value);

    // 设置INLIER_IN_MATCH_RATIO变量的值
    __declspec(dllexport) void setINLIER_IN_MATCH_RATIO(float value);

    // 设置INLIER_IN_POINTS_RATIO变量的值
    __declspec(dllexport) void setINLIER_IN_POINTS_RATIO(float value);

    // 设置SLOPE_PLAIN变量的值
    __declspec(dllexport) void setSLOPE_PLAIN(float value);

    // 设置MULTIBAND变量的值
    __declspec(dllexport) void setMULTIBAND(int value);
};



