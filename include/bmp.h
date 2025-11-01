#pragma once

#include "vec3.h"
#include <array>

#pragma pack(push, 1)
struct pixel
{
public:
	uint8_t b{0};
	uint8_t g{0};
	uint8_t r{0};

public:
	friend std::ostream &operator<<(std::ostream &os, pixel pix);
	bool operator==(pixel other) const;
};
#pragma pack(pop)

namespace bmp
{
	// for 4k
	// // width in pixels
	// const uint32_t WIDTH = 4096;
	// // height in pixels
	// const uint32_t HEIGHT = 2160;

	// for 720p
	// width in pixels
	const uint32_t WIDTH = 720;
	// height in pixels
	const uint32_t HEIGHT = 360;

	constexpr uint32_t DIMENSION = WIDTH * HEIGHT;
	const uint32_t DPI = 2835;																	  //[check wiki why?](https://en.wikipedia.org/wiki/BMP_file_format)
	constexpr uint32_t PADDING = WIDTH * sizeof(pixel) % 4 ? 4 - (WIDTH * sizeof(pixel) % 4) : 0; // all rows must have 8x bytes so padding with this many bytes

	typedef std::array<pixel, WIDTH * HEIGHT> pixels;

#pragma pack(push, 1)
	struct bmpHeader
	{
		const char header_field_bmp = 'B';
		const char header_field_dib = 'M';
		uint32_t bmp_size{};
		const uint16_t reserved_bit1 = 0;
		const uint16_t reserved_bit2 = 0;
		uint32_t offset_to_pixel_array{};
	};
#pragma pack(pop)

#pragma pack(push, 1)
	struct dibHeader
	{
		uint32_t dib_header_size{};
		uint32_t width{WIDTH};
		uint32_t height{HEIGHT};
		const uint16_t legacy{1};
		uint16_t bits_per_pixel{24};
		const uint32_t compression{0}; // won't be adding compression in this project
		uint32_t size_of_data_with_padding{};
		uint32_t widht_dpi{DPI};
		uint32_t height_dpi{DPI};
		const uint32_t color_number{0};
		const uint32_t color_important{0};
	};
#pragma pack(pop)

	struct image
	{
	private:
		bmpHeader bmp_header{};
		dibHeader dib_header{};
		pixels *pixels_array;

	public:
		image(pixels *pixels_array);
		void write(const char *const filename);
		void clear();
		~image();
	};
} // namespace bmp
