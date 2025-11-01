#pragma once
#include "graphix.h"

class cube : public mesh
{
public:
    cube();
    void vertex_shader(vec3 &point);
    ~cube();
};