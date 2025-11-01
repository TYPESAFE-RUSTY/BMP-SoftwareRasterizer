#pragma once

#include <vector>
#include <string>

#include "vec3.h"
#include "bmp.h"
#include "mesh.h"

class graphix
{
public:
    std::vector<mesh *> targets;
    bmp::pixels *pixels;
    std::array<double, bmp::DIMENSION> *depth_buffer;
    bmp::image *image;
    bool debug;

public:
    graphix();
    size_t add_mesh(mesh *obj);
    void render(std::string name);
    ~graphix();
};