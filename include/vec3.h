#pragma once

#include <cstdint>
#include <iostream>

struct vec3
{
public:
	double x;
	double y;
	double z;

public:
	vec3();
	vec3(double x, double y, double z);
	// overloads
	vec3 operator+(vec3 other) const;
	vec3 operator-(vec3 other) const;
	bool operator==(vec3 other) const;

	// methods
	double dot(vec3 other) const;
	vec3 cross(vec3 other) const;
	vec3 perspective_projection() const; // project onto a near plane.
	double get_magnitude() const;
	vec3 get_normalized_vector() const;

	// transformations
	void translate(double Xn, double Yn, double Zn);
	void scale(double Xn, double Yn, double Zn);
	void rotate(double Xn, double Yn, double Zn);

	friend std::ostream &operator<<(std::ostream &os, const vec3 &data);

	~vec3();
};
