#pragma once

#include <vector>

#include "vec3.h"
#include "bmp.h"

/*


*/
struct triangle
{
public:
    vec3 points[3];

public:
    triangle(vec3 a, vec3 b, vec3 c);

    // manipulation
    void translate(double Xn, double Yn, double Zn);
    void scale(double Xn, double Yn, double Zn);
    void rotate(double Xn, double Yn, double Zn);

    // helpers
    vec3 get_surface_normal();
    friend std::ostream &operator<<(std::ostream &os, triangle tris);
};

/*



*/
class mesh
{
public:
    std::vector<triangle> triangles;
    vec3 local_origin{0, 0, 0};
    pixel debug_color{255, 255, 255}; // for debug lines around shape

public:
    // rendering methods no need to overload
    void render(bmp::pixels *target, vec3 camera_pos, bool debug, std::array<double, bmp::DIMENSION> *depth_buffer);
    void fill(triangle &triangle, bmp::pixels *target, pixel value, std::array<double, bmp::DIMENSION> *depth_buffer);
    bool backface_culling(triangle &tris, vec3 camera_pos);
    void draw_triangle(triangle &tris, bmp::pixels *target, pixel color);

    // methods for creative freedom
    virtual void vertex_shader(vec3 &point);
    virtual pixel fragment_shader(int32_t x, int32_t y, pixel value);

    // mesh creation methods
    void read_obj_file(std::string filename);

    // transformation methods
    void translate(double Xn, double Yn, double Zn);
    void translate_triangles(double Xn, double Yn, double Zn);
    void scale(double Xn, double Yn, double Zn);
    void rotate(double Xn, double Yn, double Zn);

    ~mesh() = default;
};