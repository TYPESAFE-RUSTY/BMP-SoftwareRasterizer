#include <fstream>
#include "graphix.h"
#include "util.h"

// rendering methods no need to overload
void mesh::render(bmp::pixels *target, vec3 camera_pos, bool debug, std::array<double, bmp::DIMENSION> *depth_buffer)
{
    vec3 light_direction = vec3{0, 0, -1}.get_normalized_vector();
    for (auto &&triangle : triangles)
    {
        // run code per vertex
        for (auto &&vertex : triangle.points)
        {
            vertex_shader(vertex);
        }

        // cull the triangles facing back
        if (!backface_culling(triangle, camera_pos))
        {
            continue;
        }

        // find how aligned is triangle to light source
        // normalizing both vectors ensure the dot product is in range -1,1
        double dp = triangle.get_surface_normal().get_normalized_vector().dot(light_direction);
        double normalizeddp = (dp + 1) / 2;
        uint8_t color = 255 * normalizeddp;

        // filling the actual colors.
        fill(triangle, target, pixel{color, 0, 0}, depth_buffer);
        // triangle.fill(target, pixel{color, 0, 0});
        if (debug)
        {
            draw_triangle(triangle, target, debug_color);
        }
    }
}

void mesh::fill(triangle &triangle, bmp::pixels *target, pixel value, std::array<double, bmp::DIMENSION> *depth_buffer)
{
    // projct the points on screen
    std::array<std::pair<int32_t, int32_t>, 3> projected_points;
    uint8_t index = 0;
    double scaleY = ((double)bmp::HEIGHT / 2);
    double scaleX = ((double)bmp::WIDTH / 2);
    // todo!("better depth calculation")
    double depth = 0;
    for (auto &&point : triangle.points)
    {
        vec3 projected_point = point.perspective_projection();
        std::pair<int32_t, int32_t> pixel_coordinates = std::pair<int32_t, int32_t>(
            projected_point.x * scaleX,
            projected_point.y * scaleY);

        projected_points.at(index) = pixel_coordinates;
        depth += projected_point.z; // sum up all depth values
        ++index;
    }
    depth /= 3; // average out depth value
    // find bounding box of the triangle
    int32_t minX = std::max(GU::min(projected_points.at(0).first, projected_points.at(1).first, projected_points.at(2).first), -1 * (int)bmp::WIDTH / 2);
    int32_t minY = std::max(GU::min(projected_points.at(0).second, projected_points.at(1).second, projected_points.at(2).second), -1 * (int)bmp::HEIGHT / 2);
    int32_t maxX = std::min(GU::max(projected_points.at(0).first, projected_points.at(1).first, projected_points.at(2).first), (int)bmp::WIDTH / 2);
    int32_t maxY = std::min(GU::max(projected_points.at(0).second, projected_points.at(1).second, projected_points.at(2).second), (int)bmp::HEIGHT / 2);

    // debugging draw bounding box;
    // graphics::draw_line(minX, minY, maxX, minY, target, pixel{0, 0, 255});
    // graphics::draw_line(minX, maxY, maxX, maxY, target, pixel{0, 0, 255});
    // graphics::draw_line(maxX, maxY, maxX, minY, target, pixel{0, 0, 255});
    // graphics::draw_line(minX, maxY, minX, minY, target, pixel{0, 0, 255});
    // loop over each pixel in the bounding box
    for (int32_t y = minY; y < maxY; y++)
    {
        for (int32_t x = minX; x < maxX; x++)
        {
            // if the pixel is inside triangle fill
            // this condition can be checked using rotated side and dot product with current pixel coordinate
            std::pair<int32_t, int32_t> current_point = std::pair<int32_t, int32_t>(x, y);

            bool right_of_first = GU::point_on_right(projected_points.at(0), projected_points.at(1), current_point);
            bool right_of_second = GU::point_on_right(projected_points.at(1), projected_points.at(2), current_point);
            bool right_of_third = GU::point_on_right(projected_points.at(2), projected_points.at(0), current_point);
            if (right_of_first && right_of_second && right_of_third)
            {
                // todo!("calculate depth value for each pixel and then ignore current fill")
                if (depth < depth_buffer->at(GU::index(x, y)))
                {
                    depth_buffer->at(GU::index(x, y)) = depth;
                    GU::put_pixel(x, y, target, fragment_shader(x, y, value));
                }
            }
        }
    }
}

bool mesh::backface_culling(triangle &tris, vec3 camera_pos)
{
    // backface_culling.
    vec3 camera_vector = tris.points[0] - camera_pos;
    vec3 surface_normal = tris.get_surface_normal();
    // check if render or not based on camera pos

    if (surface_normal.dot(camera_vector) > 0)
        return false;

    return true;
}

void mesh::draw_triangle(triangle &tris, bmp::pixels *target, pixel color)
{
    // perform perspective projection for each point.
    std::array<std::pair<int32_t, int32_t>, 3> projected_points;
    uint8_t index = 0;
    double scaleY = ((double)bmp::HEIGHT / 2);
    double scaleX = ((double)bmp::WIDTH / 2);
    // double scale = 100;
    for (auto &&point : tris.points)
    {
        vec3 projected_point = point.perspective_projection();
        std::pair<int32_t, int32_t> pixel_coordinates = std::pair<int32_t, int32_t>(
            (int32_t)(projected_point.x * scaleX),
            (int32_t)(projected_point.y * scaleY));
        projected_points.at(index) = pixel_coordinates;
        ++index;
    }

    // convert 2d vectors to pixel coordinates.

    // draw line using newly generated points.
    GU::draw_line(projected_points.at(0).first, projected_points.at(0).second,
                  projected_points.at(1).first, projected_points.at(1).second,
                  target, debug_color);
    GU::draw_line(projected_points.at(1).first, projected_points.at(1).second,
                  projected_points.at(2).first, projected_points.at(2).second,
                  target, debug_color);
    GU::draw_line(projected_points.at(2).first, projected_points.at(2).second,
                  projected_points.at(0).first, projected_points.at(0).second,
                  target, debug_color);
}

// for creative freedom
void mesh::vertex_shader(vec3 &point) {}
pixel mesh::fragment_shader(int32_t x, int32_t y, pixel value)
{
    return value;
}

// mesh creation methods
void mesh::read_obj_file(std::string filename)
{
    std::ifstream file(filename);

    std::vector<vec3> vertexs;

    std::string line;
    std::vector<std::string> tokens;
    double x, y, z;
    size_t a, b, c;

    // no need to first collect all the vertices then loop again to collect faces
    // never saw obj file starting with faces anyways
    while (std::getline(file, line))
    {
        if (line.find("v ") == 0)
        {
            // process vertex info line
            line.erase(0, 2);
            tokens = GU::split_with_delimiter(line, ' ');

            x = std::stod(tokens.at(0));
            y = std::stod(tokens.at(1));
            z = std::stod(tokens.at(2));

            vertexs.push_back(vec3{x, y, z});

            tokens.clear();
        }
        else if (line.find("f ") == 0)
        {
            line.erase(0, 2);
            tokens = GU::split_with_delimiter(line, ' ');
            std::vector<size_t> vertex_ids;
            for (auto &&i : tokens)
            {
                std::string temp = GU::split_with_delimiter(i, '/')[0];
                size_t vertex_id = std::stoull(temp) - 1;
                vertex_ids.push_back(vertex_id);
            }

            // generate triangles from vertex ids and push it to triangles
            triangle tribuff{{}, {}, {}};
            a = vertex_ids.at(0);
            b = vertex_ids.at(1);
            c = vertex_ids.at(2);
            // read coordinates from vertex data
            tribuff.points[0] = vertexs.at(a);
            tribuff.points[1] = vertexs.at(b);
            tribuff.points[2] = vertexs.at(c);
            // generate a triangle
            // std::cout << a << " " << b << " " << c << '\n';
            triangles.push_back(tribuff);
            // for remaining vertex id's
            for (size_t i = 3; i < vertex_ids.size(); i++)
            {
                b = c;
                c = vertex_ids.at(3);
                // std::cout << a << " " << b << " " << c << '\n';
                tribuff.points[0] = vertexs.at(a);
                tribuff.points[1] = vertexs.at(b);
                tribuff.points[2] = vertexs.at(c);
                // generate a triangle
                triangles.push_back(tribuff);
            }
        }
    }

    file.close();

    // calculate center of mass (average of all points in our case) [assuming equal mass over all points].
    vec3 COM{};
    for (auto &&vertex : vertexs)
    {
        COM.x += vertex.x;
        COM.y += vertex.y;
        COM.z += vertex.z;
    }
    COM.x /= vertexs.size() - 1;
    COM.y /= vertexs.size() - 1;
    COM.z /= vertexs.size() - 1;

    // interpret data
    local_origin = COM;
}

// Transformation methods
void mesh::translate(double Xn, double Yn, double Zn)
{
    local_origin.translate(Xn, Yn, Zn);
    for (auto &&triangle : triangles)
    {
        triangle.translate(Xn, Yn, Zn);
    }
}

void mesh::translate_triangles(double Xn, double Yn, double Zn)
{
    for (auto &&triangle : triangles)
    {
        triangle.translate(Xn, Yn, Zn);
    }
}

void mesh::scale(double Xn, double Yn, double Zn)
{
    this->translate_triangles(-local_origin.x, -local_origin.y, -local_origin.z);
    for (auto &&triangle : triangles)
    {
        triangle.scale(Xn, Yn, Zn);
    }
    this->translate_triangles(local_origin.x, local_origin.y, local_origin.z);
}

void mesh::rotate(double Xn, double Yn, double Zn)
{
    this->translate_triangles(-local_origin.x, -local_origin.y, -local_origin.z);
    for (auto &&triangle : triangles)
    {
        triangle.rotate(Xn, Yn, Zn);
    }
    this->translate_triangles(local_origin.x, local_origin.y, local_origin.z);
}
