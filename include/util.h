#include <cstdint>
#include <vector>

#include "bmp.h"

namespace GU
{
    // helper functions
    void put_pixel(int32_t x, int32_t y, bmp::pixels *pixels, pixel value);
    void draw_line(int32_t x0, int32_t y0, int32_t x1, int32_t y1, bmp::pixels *target, pixel value);
    int32_t min(int32_t a, int32_t b, int32_t c);
    int32_t max(int32_t a, int32_t b, int32_t c);
    bool point_on_right(std::pair<double, double> a, std::pair<double, double> b, std::pair<double, double> p);
    size_t index(int x, int y);
    std::vector<std::string> split_with_delimiter(std::string &s, char delimiter);

} // namespace GraphixUtilities
