#include <math.h>
#include <cassert>

#include "util.h"

// move to center and find pixel coordinates and then find index.
// todo!("sometimes returns index out of bounds")
size_t GU::index(int x, int y)
{
    uint32_t pos_x = x + bmp::WIDTH / 2;
    uint32_t pos_y = y + bmp::HEIGHT / 2;
    size_t index = pos_x + bmp::WIDTH * pos_y;

    if (pos_x >= bmp::WIDTH || pos_y >= bmp::HEIGHT)
        return 0;

    return index;
}

void GU::put_pixel(int32_t x, int32_t y, bmp::pixels *target, pixel value)
{
    // translate axes to the center of the image!!!
    uint32_t pos_x = x + bmp::WIDTH / 2;
    uint32_t pos_y = y + bmp::HEIGHT / 2;

    if (pos_x >= bmp::WIDTH || pos_y >= bmp::HEIGHT)
        return;

    target->at(pos_x + bmp::WIDTH * pos_y) = value;
}

// named low but draws in higher quadrants in this project.
void draw_low(int32_t x0, int32_t y0, int32_t x1, int32_t y1, bmp::pixels *target, pixel value)
{
    int32_t dx = x1 - x0;
    int32_t dy = y1 - y0;
    int32_t yi = 1;
    if (dy < 0)
    {
        yi = -1;
        dy = -dy;
    }

    int32_t D = (2 * dy) - dx;
    int32_t y = y0;

    for (int32_t x = x0; x < x1; x++)
    {
        GU::put_pixel(x, y, target, value);
        if (D > 0)
        {
            y = y + yi;
            D = D + (2 * (dy - dx));
        }
        else
        {
            D = D + 2 * dy;
        }
    }
}

// named high but draws in lower quadrants in this project.
void draw_high(int32_t x0, int32_t y0, int32_t x1, int32_t y1, bmp::pixels *target, pixel value)
{
    int32_t dx = x1 - x0;
    int32_t dy = y1 - y0;
    int32_t xi = 1;
    if (dx < 0)
    {
        xi = -1;
        dx = -dx;
    }

    int32_t D = (2 * dx) - dy;
    int32_t x = x0;

    for (int32_t y = y0; y < y1; y++)
    {
        GU::put_pixel(x, y, target, value);
        if (D > 0)
        {
            x = x + xi;
            D = D + (2 * (dx - dy));
        }
        else
        {
            D = D + 2 * dx;
        }
    }
}

// Bresenham's line drawing algorithm (check wiki for more info)
void GU::draw_line(int32_t x0, int32_t y0, int32_t x1, int32_t y1, bmp::pixels *target, pixel value)
{
    if (abs(y1 - y0) < abs(x1 - x0))
    {
        if (x0 > x1)
        {
            draw_low(x1, y1, x0, y0, target, value);
        }
        else
        {
            draw_low(x0, y0, x1, y1, target, value);
        }
    }
    else
    {
        if (y0 > y1)
        {
            draw_high(x1, y1, x0, y0, target, value);
        }
        else
        {
            draw_high(x0, y0, x1, y1, target, value);
        }
    }
}

int32_t GU::min(int32_t a, int32_t b, int32_t c)
{
    if (a < b && a < c)
        return a;

    if (b < c)
        return b;

    return c;
}

int32_t GU::max(int32_t a, int32_t b, int32_t c)
{
    if (a > b && a > c)
        return a;

    if (b > c)
        return b;

    return c;
}

bool GU::point_on_right(std::pair<double, double> a, std::pair<double, double> b, std::pair<double, double> p)
{
    std::pair<double, double> lineAB = std::pair<double, double>(b.first - a.first, b.second - a.second);
    std::pair<double, double> lineAP = std::pair<double, double>(p.first - a.first, p.second - a.second);
    // rotate
    std::pair<double, double> lineABP = std::pair<double, double>(lineAB.second, -lineAB.first);
    // calculate dot product
    double lineABPdotAP = lineAP.first * lineABP.first + lineAP.second * lineABP.second;
    // return if > 0
    return lineABPdotAP >= 0;
}

std::vector<std::string> GU::split_with_delimiter(std::string &s, char delimiter)
{
    std::vector<std::string> tokens;
    size_t pos = 0;
    std::string token;

    size_t i{0};
    while ((pos = s.find(delimiter)) != std::string::npos)
    {
        token = s.substr(0, pos);
        s.erase(0, pos + 1);

        tokens.push_back(token);
        i++;
    }
    tokens.push_back(s);

    return tokens;
}