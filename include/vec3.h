#pragma Once
#include <cstdint>

template <typename T = double, uint8_t L = 3>
class vec3
{
private:
    T e[L];

public:
    vec3(T x, T y, T z);
    vec3();
    T x() const;
    T y() const;
    T z() const;
    vec3<T, L> operator+(vec3<T, L> other);
    ~vec3();
};
