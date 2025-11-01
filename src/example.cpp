#include <string>
#define DB_PERLIN_IMPL
#include "perlinNoise.h"
#include "example.h"
#include "graphix.h"
#include "obj/cube.h"

class terrain : public mesh
{
public:
    terrain();
    void vertex_shader(vec3 &point) override;
    ~terrain();
};

terrain::terrain()
{
    this->read_obj_file("examples/highresplane.obj");
    this->translate(0, -2, 25);
    this->scale(1, 0, 0.5);
    this->rotate(30, 0, 0);
};

void terrain::vertex_shader(vec3 &point)
{
    double frequency = 0.2;
    double amplitude = 5;

    for (int i = 0; i < 3; i++)
    {
        point.y += db::perlin(point.x * frequency, point.z * frequency) * amplitude;
        frequency *= 2;
        amplitude /= 2;
    }
};

terrain::~terrain() {}

void cube_2d_array(int Rc, int Cc, double gapFactor)
{
    graphix graphics{};

    int rowMax = Rc;
    int colMax = Cc;
    // position cube
    for (int i = 0; i < rowMax; i++)
    {
        for (int j = 0; j < colMax; j++)
        {
            cube temp{};
            int shiftedx = colMax / 2;
            int shiftedy = rowMax / 2;
            temp.translate((-shiftedx + j) * gapFactor, (-shiftedy + i) * gapFactor, 10);
            graphics.add_mesh(&temp);
        }
    }

    graphics.render("cube.bmp");
}

void render_animation(int frame_count)
{
    graphix graphics;

    mesh geometry{};
    geometry.read_obj_file("examples/cube.obj");
    graphics.add_mesh(&geometry);

    graphics.targets.at(0)->translate(0, 0, 5);
    graphics.targets.at(0)->rotate(60, 0, 0);
    for (size_t i = 0; i < frame_count; i++)
    {
        graphics.image->clear();
        graphics.targets.at(0)->scale(1.1, 1.1, 1.1);
        std::string name = "animation";
        name.append(std::to_string(i));
        name.append(".bmp");
        graphics.render(name);
    }
}

void render_monkey()
{
    graphix rasterizer;

    // create a mesh from obj file
    mesh geometry{};
    geometry.read_obj_file("examples/monkey.obj");
    geometry.translate(0, 0, 3);
    geometry.rotate(0, 180, 0);

    size_t meshId = rasterizer.add_mesh(&geometry);
    rasterizer.render("result.bmp");
}

void render_rx7()
{
    graphix rasterizer;

    // create a mesh from obj file
    mesh geometry{};
    geometry.read_obj_file("examples/rx7.obj");
    geometry.rotate(30, 45, 0);
    geometry.translate(0, -5, 10);
    geometry.scale(0.2, 0.2, 0.2);

    size_t meshId = rasterizer.add_mesh(&geometry);
    rasterizer.render("result.bmp");
}

void render_terrain()
{
    graphix rasterizer{};

    terrain terrain{};

    rasterizer.add_mesh(&terrain);
    rasterizer.render("terrain.bmp");
}