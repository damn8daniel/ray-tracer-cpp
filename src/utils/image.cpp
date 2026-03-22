#include "utils/image.h"
#include "utils/tone_mapping.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#include <algorithm>
#include <cmath>

namespace rt {

Image::Image(int width, int height)
    : width_(width), height_(height), pixels_(width * height, Color(0, 0, 0)) {}

void Image::set_pixel(int x, int y, const Color& color) {
    if (x >= 0 && x < width_ && y >= 0 && y < height_) {
        pixels_[y * width_ + x] = color;
    }
}

Color Image::get_pixel(int x, int y) const {
    if (x >= 0 && x < width_ && y >= 0 && y < height_) {
        return pixels_[y * width_ + x];
    }
    return {0, 0, 0};
}

void Image::apply_tone_mapping(double gamma) {
    for (auto& pixel : pixels_) {
        pixel = tone_map::apply(pixel, gamma);
    }
}

bool Image::write_png(const std::string& filename) const {
    std::vector<unsigned char> data(width_ * height_ * 3);
    for (int i = 0; i < width_ * height_; ++i) {
        const Color& c = pixels_[i];
        data[i * 3 + 0] = static_cast<unsigned char>(256.0 * std::clamp(c.x, 0.0, 0.999));
        data[i * 3 + 1] = static_cast<unsigned char>(256.0 * std::clamp(c.y, 0.0, 0.999));
        data[i * 3 + 2] = static_cast<unsigned char>(256.0 * std::clamp(c.z, 0.0, 0.999));
    }
    return stbi_write_png(filename.c_str(), width_, height_, 3, data.data(), width_ * 3) != 0;
}

bool Image::write_bmp(const std::string& filename) const {
    std::vector<unsigned char> data(width_ * height_ * 3);
    for (int i = 0; i < width_ * height_; ++i) {
        const Color& c = pixels_[i];
        data[i * 3 + 0] = static_cast<unsigned char>(256.0 * std::clamp(c.x, 0.0, 0.999));
        data[i * 3 + 1] = static_cast<unsigned char>(256.0 * std::clamp(c.y, 0.0, 0.999));
        data[i * 3 + 2] = static_cast<unsigned char>(256.0 * std::clamp(c.z, 0.0, 0.999));
    }
    return stbi_write_bmp(filename.c_str(), width_, height_, 3, data.data()) != 0;
}

bool Image::write_hdr(const std::string& filename) const {
    std::vector<float> data(width_ * height_ * 3);
    for (int i = 0; i < width_ * height_; ++i) {
        data[i * 3 + 0] = static_cast<float>(pixels_[i].x);
        data[i * 3 + 1] = static_cast<float>(pixels_[i].y);
        data[i * 3 + 2] = static_cast<float>(pixels_[i].z);
    }
    return stbi_write_hdr(filename.c_str(), width_, height_, 3, data.data()) != 0;
}

} // namespace rt
