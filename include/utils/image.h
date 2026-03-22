#pragma once

#include "core/vec3.h"
#include <vector>
#include <string>

namespace rt {

class Image {
public:
    Image(int width, int height);

    void set_pixel(int x, int y, const Color& color);
    [[nodiscard]] Color get_pixel(int x, int y) const;

    [[nodiscard]] int width() const { return width_; }
    [[nodiscard]] int height() const { return height_; }

    bool write_png(const std::string& filename) const;
    bool write_bmp(const std::string& filename) const;
    bool write_hdr(const std::string& filename) const;

    // Apply tone mapping to all pixels
    void apply_tone_mapping(double gamma = 2.2);

private:
    int width_, height_;
    std::vector<Color> pixels_;
};

} // namespace rt
