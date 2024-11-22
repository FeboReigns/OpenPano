
#include "opencv2/opencv.hpp"
#include "open_pano_stitching_lib.h"


std::string getFormattedFileName(int num) {
    std::ostringstream oss;
    oss << std::setw(2) << std::setfill('0') << num;
    return oss.str();
}
int main(int argc, char* argv[]) {



    // [general modes]
    OpenPanoStitch::setCYLINDER(0);
    OpenPanoStitch::setESTIMATE_CAMERA(0);
    OpenPanoStitch::setTRANS(1);
    OpenPanoStitch::setORDERED_INPUT(1);
    OpenPanoStitch::setCROP(0);
    OpenPanoStitch::setMAX_OUTPUT_SIZE(8000);
    OpenPanoStitch::setLAZY_READ(1);

    // focal length in 35mm format. used in CYLINDER mode
    OpenPanoStitch::setFOCAL_LENGTH(37);

    // [keypoint related parameters]
    OpenPanoStitch::setSIFT_WORKING_SIZE(800);
    OpenPanoStitch::setNUM_OCTAVE(4);
    OpenPanoStitch::setNUM_SCALE(7);
    OpenPanoStitch::setSCALE_FACTOR(1.4142135623);
    OpenPanoStitch::setGAUSS_SIGMA(1.4142135623);
    OpenPanoStitch::setGAUSS_WINDOW_FACTOR(6);
    OpenPanoStitch::setCONTRAST_THRES(4e-2);
    OpenPanoStitch::setJUDGE_EXTREMA_DIFF_THRES(2e-3);
    OpenPanoStitch::setEDGE_RATIO(6);
    OpenPanoStitch::setPRE_COLOR_THRES(5e-2);
    OpenPanoStitch::setCALC_OFFSET_DEPTH(4);
    OpenPanoStitch::setOFFSET_THRES(0.5);

    // [descriptor and matching related]
    OpenPanoStitch::setORI_RADIUS(4.5);
    OpenPanoStitch::setORI_HIST_SMOOTH_COUNT(2);
    OpenPanoStitch::setDESC_HIST_SCALE_FACTOR(3);
    OpenPanoStitch::setDESC_INT_FACTOR(512);
    OpenPanoStitch::setMATCH_REJECT_NEXT_RATIO(0.8);
    OpenPanoStitch::setRANSAC_ITERATIONS(1500);
    OpenPanoStitch::setRANSAC_INLIER_THRES(3.5);
    OpenPanoStitch::setINLIER_IN_MATCH_RATIO(0.1);
    OpenPanoStitch::setINLIER_IN_POINTS_RATIO(0.04);

    // [optimization and tuning]
    OpenPanoStitch::setSTRAIGHTEN(1);
    OpenPanoStitch::setSLOPE_PLAIN(8e-3);
    OpenPanoStitch::setLM_LAMBDA(5);
    OpenPanoStitch::setMULTIPASS_BA(1);

    // [blending]
    OpenPanoStitch::setMULTIBAND(0);

    cv::Mat dst;

    std::vector<cv::Mat> imageVector;


    // 循环读取16张图片
    for (int i = 1; i <= 16; ++i) {
        std::string fileName = getFormattedFileName(i);
        std::string path = "E:\\small\\python\\拼接\\output_blocks/" + fileName + ".png";
        cv::Mat image = cv::imread(path);

        if (!image.empty()) {
            imageVector.push_back(image);
            std::cout << "成功读取图片 " << path << std::endl;
        }
        else {
            std::cerr << "无法读取图片 " << path << std::endl;
        }
    }


    OpenPanoStitch::execute(dst, imageVector);
    cv::waitKey();
}
