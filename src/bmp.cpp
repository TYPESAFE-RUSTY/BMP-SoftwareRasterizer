#include <fstream>
#include "bmp.h"

using namespace bmp;

image::image(pixels *pixels_array) : pixels_array{pixels_array}
{
	// fill dib header
	dib_header.size_of_data_with_padding = (uint32_t)pixels_array->size() * (uint32_t)sizeof(pixel) + PADDING;
	dib_header.dib_header_size = sizeof(dibHeader);
	// fill bmp header
	bmp_header.offset_to_pixel_array = sizeof(dibHeader) + sizeof(bmpHeader);
	bmp_header.bmp_size = bmp_header.offset_to_pixel_array + dib_header.size_of_data_with_padding;
}

void image::write(const char *const filename)
{
	std::ofstream file(filename, std::ios::binary);
	file.write(reinterpret_cast<char *>(&bmp_header), sizeof(bmpHeader));
	file.write(reinterpret_cast<char *>(&dib_header), sizeof(dib_header));
	// write all the data with padding!
	for (int i = 0; i < HEIGHT; i++)
	{
		for (int j = 0; j < WIDTH; j++)
		{
			file.write(reinterpret_cast<char *>(&pixels_array->at(j + WIDTH * i)), sizeof(pixel));
		}
		// pad
		for (int j = 0; j < bmp::PADDING; j++)
		{
			file.put(0x11); // can be anything padding with 11 to see padding clearly in hex editor
		}
	}

	file.close();
}

void image::clear()
{
	for (size_t i = 0; i < pixels_array->size(); i++)
	{
		pixels_array->at(i) = pixel{0, 0, 0};
	}
}

image::~image()
{
}

std::ostream &operator<<(std::ostream &os, pixel pix)
{
	os << "r : " << (int)pix.r << " g : " << (int)pix.g << " b : " << (int)pix.b << std::endl;
	return os;
}

bool pixel::operator==(pixel other) const
{
	return r == other.r && g == other.g && b == other.b;
}
