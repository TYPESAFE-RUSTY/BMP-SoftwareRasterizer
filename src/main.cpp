#include "main.h"
#include "vec3.h"

int main(int argc, char const *argv[])
{
    vec3<uint8_t> Point = vec3<uint8_t>{1, 2, 3};
    vec3<uint8_t> Point2 = vec3<uint8_t>{1, 2, 3};

    auto Result = Point + Point2;
    std::cout << (int)Point.x() << (int)Point.y() << (int)Point.z() << std::endl;
    std::cout << (int)Result.x() << (int)Result.y() << (int)Result.z() << std::endl;
    std::cout << "Hello World!" << std::endl;
    return 0;
}