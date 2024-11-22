# find all dependency libraries:
find_package(OpenMP)
if (NOT OPENMP_FOUND)
	message(WARNING "OpenMP is not found. Will be slow.")
else()
	set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${OpenMP_CXX_FLAGS}")
endif()


# find_package(JPEG)
# if(JPEG_FOUND)
# 	include_directories("E:/new/LibjpegForWindows-master/jpeg-9c/Include")
# endif()
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/../addition-lib/jpeg-9c/Include)


# find_package(Eigen3 REQUIRED)
include_directories(${CMAKE_CURRENT_SOURCE_DIR})
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/third-party/)

# add_definitions(${EIGEN3_DEFINITIONS})
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/../addition-lib/Eigen3)

# find sources
file(GLOB SOURCES feature/*.cc stitch/*.cc lib/*.cc)


add_library(openpano STATIC  ${SOURCES})	# TODO shared?
target_link_libraries(openpano ${CMAKE_CURRENT_SOURCE_DIR}/../addition-lib/jpeg-9c/Lib/static_x64/jpeg.lib lodepng)

add_executable(image-stitching main.cc)
target_link_libraries(image-stitching openpano)

###把openpano再包装一层，封装为基于opencv的库
add_library(image_stitching_lib SHARED open_pano_stitching_lib.cpp open_pano_stitching_lib.h)#STATIC  SHARED
target_link_libraries(image_stitching_lib PRIVATE openpano)

set(OpenCV_DIR "E:/opencv4.9.0/ss_build")
find_package(OpenCV REQUIRED)
target_include_directories(image_stitching_lib INTERFACE ${OpenCV_INCLUDE_DIRS})
target_link_libraries(image_stitching_lib PUBLIC  ${OpenCV_LIBS})
set_target_properties(image_stitching_lib PROPERTIES
    DEBUG_POSTFIX "d"
)


add_executable(image-stitching2 main2.cc open_pano_stitching_lib.h)
target_link_libraries(image-stitching2  image_stitching_lib)


set(OpenCV_DIR "E:/opencv4.9.0/ss_build")
find_package(OpenCV REQUIRED)
target_include_directories(image-stitching2 INTERFACE ${OpenCV_INCLUDE_DIRS})
target_link_libraries(image-stitching2  ${OpenCV_LIBS})

# if (NOT JPEG_FOUND)
# 	target_compile_definitions(openpano PUBLIC DISABLE_JPEG)
# 	target_compile_definitions(image-stitching PUBLIC DISABLE_JPEG)
# endif()

#find_package(Python3 COMPONENTS Interpreter Development)
#find_package(pybind11 CONFIG)
#if(Python3_Development_FOUND AND BUILD_SHARED_LIBS AND pybind11_FOUND)
#  pybind11_add_module(pyopenpano python/pybind.cc)
#  target_link_libraries(pyopenpano PRIVATE openpano)
#endif()
