
#include "opencv2/opencv.hpp"
#include "svcccc.h"


std::string getFormattedFileName(int num) {
    std::ostringstream oss;
    oss << std::setw(2) << std::setfill('0') << num;
    return oss.str();
}
int main(int argc, char* argv[]) {



    // [general modes]
    ssPanoStitch::setCYLINDER(0);
    ssPanoStitch::setESTIMATE_CAMERA(0);
    ssPanoStitch::setTRANS(1);
    ssPanoStitch::setORDERED_INPUT(1);
    ssPanoStitch::setCROP(0);
    ssPanoStitch::setMAX_OUTPUT_SIZE(8000);
    ssPanoStitch::setLAZY_READ(1);

    // focal length in 35mm format. used in CYLINDER mode
    ssPanoStitch::setFOCAL_LENGTH(37);

    // [keypoint related parameters]
    ssPanoStitch::setSIFT_WORKING_SIZE(800);
    ssPanoStitch::setNUM_OCTAVE(4);
    ssPanoStitch::setNUM_SCALE(7);
    ssPanoStitch::setSCALE_FACTOR(1.4142135623);
    ssPanoStitch::setGAUSS_SIGMA(1.4142135623);
    ssPanoStitch::setGAUSS_WINDOW_FACTOR(6);
    ssPanoStitch::setCONTRAST_THRES(4e-2);
    ssPanoStitch::setJUDGE_EXTREMA_DIFF_THRES(2e-3);
    ssPanoStitch::setEDGE_RATIO(6);
    ssPanoStitch::setPRE_COLOR_THRES(5e-2);
    ssPanoStitch::setCALC_OFFSET_DEPTH(4);
    ssPanoStitch::setOFFSET_THRES(0.5);

    // [descriptor and matching related]
    ssPanoStitch::setORI_RADIUS(4.5);
    ssPanoStitch::setORI_HIST_SMOOTH_COUNT(2);
    ssPanoStitch::setDESC_HIST_SCALE_FACTOR(3);
    ssPanoStitch::setDESC_INT_FACTOR(512);
    ssPanoStitch::setMATCH_REJECT_NEXT_RATIO(0.8);
    ssPanoStitch::setRANSAC_ITERATIONS(1500);
    ssPanoStitch::setRANSAC_INLIER_THRES(3.5);
    ssPanoStitch::setINLIER_IN_MATCH_RATIO(0.1);
    ssPanoStitch::setINLIER_IN_POINTS_RATIO(0.04);

    // [optimization and tuning]
    ssPanoStitch::setSTRAIGHTEN(1);
    ssPanoStitch::setSLOPE_PLAIN(8e-3);
    ssPanoStitch::setLM_LAMBDA(5);
    ssPanoStitch::setMULTIPASS_BA(1);

    // [blending]
    ssPanoStitch::setMULTIBAND(0);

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


    ssPanoStitch::execute(dst, imageVector);
    cv::waitKey();
}
