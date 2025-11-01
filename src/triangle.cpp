#include "mesh.h"
#include "util.h"

// triangle methods
triangle::triangle(vec3 a, vec3 b, vec3 c) : points{a, b, c} {}

void triangle::translate(double Xn, double Yn, double Zn)
{
    for (auto &&point : points)
    {
        point.translate(Xn, Yn, Zn);
    }
}

void triangle::scale(double Xn, double Yn, double Zn)
{
    for (auto &&point : points)
    {
        point.scale(Xn, Yn, Zn);
    }
}

void triangle::rotate(double Xn, double Yn, double Zn)
{
    for (auto &&point : points)
    {
        point.rotate(Xn, Yn, Zn);
    }
}

vec3 triangle::get_surface_normal()
{
    // for triangle with points abc each in clockwise direction
    // normal can be b-a cross c-a
    return (points[1] - points[0]).cross(points[2] - points[0]);
}

std::ostream &operator<<(std::ostream &os, triangle tris)
{
    os << "A: " << tris.points[0] << " B: " << tris.points[1] << " C: " << tris.points[2];
    return os;
}