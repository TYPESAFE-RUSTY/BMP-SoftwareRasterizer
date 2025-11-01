#include "vec3.h"
#include "graphix.h"

#define _USE_MATH_DEFINES
#include "math.h"

vec3::vec3() : x{0}, y{0}, z{0} {}

vec3::vec3(double x, double y, double z) : x{x}, y{y}, z{z} {}

// overloads
vec3 vec3::operator+(vec3 other) const
{
    return vec3{x + other.x, y + other.y, z + other.z};
}

vec3 vec3::operator-(vec3 other) const
{
    return vec3{x - other.x, y - other.y, z - other.z};
}

bool vec3::operator==(vec3 other) const
{
    return x == other.x && y == other.y && z == other.z;
}

// methods
double vec3::dot(vec3 other) const
{
    return x * other.x + y * other.y + z * other.z;
}

vec3 vec3::cross(vec3 other) const
{
    return vec3{y * other.z - z * other.y, z * other.x - x * other.z, x * other.y - y * other.x};
}

vec3 vec3::perspective_projection() const
{
    // todo!("move to a camera class")
    double fNear = 1;
    double fFar = 1000.0;
    double fov = 70.0;
    double a = (double)bmp::HEIGHT / (double)bmp::WIDTH;
    double f = 1.0 / tan(fov * 0.5 / 180.0 * M_PI);
    double q = fFar / (fFar - fNear);

    double Xn = a * f * x / z;
    double Yn = f * y / z;
    double Zn = z * q - fNear * q;

    return vec3{Xn, Yn, Zn};
}

double vec3::get_magnitude() const
{
    return sqrt(x * x + y * y + z * z);
}

vec3 vec3::get_normalized_vector() const
{
    double magnitude = get_magnitude();
    return vec3{x / magnitude, y / magnitude, z / magnitude};
}

void vec3::translate(double Xn, double Yn, double Zn)
{
    x = x + Xn;
    y = y + Yn;
    z = z + Zn;
}

void vec3::scale(double Xn, double Yn, double Zn)
{
    x = x * Xn;
    y = y * Yn;
    z = z * Zn;
}

void vec3::rotate(double Xn, double Yn, double Zn)
{
    // convert all angles to radians -> theta * pi / 360
    double alphaT = Xn * M_PI / 180;
    double betaT = Yn * M_PI / 180;
    double gammaT = Zn * M_PI / 180;

    // compute all sins and coss
    double sinealpha = sin(alphaT);
    double cosalpha = cos(alphaT);
    double sinebeta = sin(betaT);
    double cosbeta = cos(betaT);
    double sinegamma = sin(gammaT);
    double cosgamma = cos(gammaT);

    // perform rotation on each axis
    // around x axis
    y = y * cosalpha + z * sinealpha;
    z = -y * sinealpha + z * cosalpha;
    // around y axis
    x = x * cosbeta - z * sinebeta;
    z = x * sinebeta + z * cosbeta;
    // around z axis
    x = x * cosgamma + y * sinegamma;
    y = -x * sinegamma + y * cosgamma;
}

std::ostream &operator<<(std::ostream &os, const vec3 &data)
{
    os << "x:" << data.x << " y:" << data.y << " z:" << data.z;
    return os;
}

vec3::~vec3() {};
