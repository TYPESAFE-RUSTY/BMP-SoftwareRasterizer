#include "vec3.h"

template <typename T, uint8_t L>
vec3<T, L>::vec3() : e{0, 0, 0} {}

template <typename T, uint8_t L>
vec3<T, L>::vec3(T x, T y, T z) : e{x, y, z} {}

template <typename T, uint8_t L>
vec3<T, L> vec3<T, L>::operator+(vec3<T, L> other)
{
    return vec3{static_cast<T>(e[0] + other.e[0]),
                static_cast<T>(e[1] + other.e[1]),
                static_cast<T>(e[2] + other.e[2])};
}

template <typename T, uint8_t L>
T vec3<T, L>::x() const { return e[0]; }

template <typename T, uint8_t L>
T vec3<T, L>::y() const { return e[1]; }

template <typename T, uint8_t L>
T vec3<T, L>::z() const { return e[2]; }

template <typename T, uint8_t L>
vec3<T, L>::~vec3() {}

template class vec3<double, 3>;
template class vec3<uint32_t, 3>;
template class vec3<uint8_t, 3>;