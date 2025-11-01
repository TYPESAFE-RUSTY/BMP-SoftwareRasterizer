#include "graphix.h"
#include <limits>

graphix::graphix()
{
	pixels = new bmp::pixels();
	image = new bmp::image{pixels};
	depth_buffer = new std::array<double, bmp::DIMENSION>{};
	std::fill(depth_buffer->begin(), depth_buffer->end(), std::numeric_limits<double>::max());
}

size_t graphix::add_mesh(mesh *obj)
{
	targets.push_back(obj);
	return targets.size() - 1;
}

void graphix::render(std::string name)
{
	// render all the meshes
	for (auto &&mesh : targets)
	{
		std::cout << "drawing mesh \n";
		mesh->render(pixels, {0, 0, 0}, debug, depth_buffer);
	}

	image->write(name.data());
}

graphix::~graphix()
{
	delete[] depth_buffer;
	delete image;
	delete pixels;
}