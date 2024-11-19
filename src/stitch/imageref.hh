//File: imageref.hh
//Author: Yuxin Wu

#pragma once
#include <string>
#include <memory>
#include "lib/mat.h"
#include "lib/imgproc.hh"
#include "match_info.hh"
#include "common/common.hh"
namespace pano {
    // A transparent reference to a image in file
    struct ImageRef {
        std::string fname;
        std::shared_ptr<Mat32f> img = nullptr;
        int _width, _height;

        ImageRef(const std::string& fname) : fname(fname) {
        }


        ImageRef(ImageRef&& other) noexcept
            : fname(std::move(other.fname)), img(std::move(other.img)),
            _width(other._width), _height(other._height) {}

        ImageRef& operator=(ImageRef&& other) noexcept {
            if (this != &other) {
                fname = std::move(other.fname);
                img = std::move(other.img);
                _width = other._width;
                _height = other._height;
            }
            return *this;
        }

        explicit ImageRef(const Mat32f& img2)
            : img(std::make_shared<Mat32f>(img2)),
            _width(img->width()), _height(img->height()) {
        }

        ~ImageRef() {
        }

        void load() {
            if (!img) {
                img = std::make_shared<Mat32f>(read_img(fname.c_str()));
                _width = img->width();
                _height = img->height();
            }
        }

        void release() { /*if (img) delete img; img = nullptr;*/ }

        int width() const { return _width; }
        int height() const { return _height; }
        Shape2D shape() const { return { _width, _height }; }

    };

}
