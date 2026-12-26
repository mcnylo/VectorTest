#pragma once

#include <math.h>
#include <memory>

template<typename T>
class Vec3
{
private:
	T x;
	T y;
	T z;

public:
	Vec3();
	Vec3(T x, T y, T z);
	Vec3(T scalar);

	T get_x() const;
	T get_y() const;
	T get_z() const;
	void set_x(T new_x);
	void set_y(T new_y);
	void set_z(T new_z);

	double length() const;
	double length_squared() const;
	double distance(Vec3<double>* b_vector) const;

	void add(Vec3<double>* vector);
	void subtract(Vec3<double>* vector);
	double dot_product(Vec3<double>* vector);
	std::unique_ptr<Vec3<double>> cross_product(Vec3<double>* vector);

	std::unique_ptr<Vec3<double>> normalize();
	std::unique_ptr<Vec3<double>> lerp(Vec3<double>* vector, double weight);
};

// ============================================================================================

template <typename T>
Vec3<T>::Vec3()
{
	x = 0.0;
	y = 0.0;
	z = 0.0;
}

template <typename T>
Vec3<T>::Vec3(T x, T y, T z)
{
	this->x = static_cast<double>(x);
	this->y = static_cast<double>(y);
	this->z = static_cast<double>(z);
}

template <typename T>
Vec3<T>::Vec3(T scalar)
{
	x = static_cast<double>(scalar);
	y = static_cast<double>(scalar);
	z = static_cast<double>(scalar);
}

// ================================================================================================

template <typename T>
T Vec3<T>::get_x() const
{
	return x;
}

template <typename T>
T Vec3<T>::get_y() const
{
	return y;
}

template <typename T>
T Vec3<T>::get_z() const
{
	return z;
}

template <typename T>
void Vec3<T>::set_x(T new_x)
{
	this->x = static_cast<double>(new_x);
}

template <typename T>
void Vec3<T>::set_y(T new_y)
{
	this->y = static_cast<double>(new_y);
}

template <typename T>
void Vec3<T>::set_z(T new_z)
{
	this->z = static_cast<double>(new_z);
}

template <typename T>
double Vec3<T>::length() const
{
	return sqrt((x * x) + (y * y) + (z * z));
}

template <typename T>
double Vec3<T>::length_squared() const
{
	return length() * length();
}

template <typename T>
double Vec3<T>::distance(Vec3<double>* b_vector) const
{
	auto x_squared = (b_vector->get_x() - this->x) * (b_vector->get_x() - this->x);
	auto y_squared = (b_vector->get_y() - this->y) * (b_vector->get_y() - this->y);
	auto z_squared = (b_vector->get_z() - this->z) * (b_vector->get_z() - this->z);

	return sqrt(x_squared + y_squared + z_squared);
}

template <typename T>
void Vec3<T>::add(Vec3<double>* vector)
{
	x += vector->get_x();
	y += vector->get_y();
	z += vector->get_z();
}

template <typename T>
void Vec3<T>::subtract(Vec3<double>* vector)
{
	x -= vector->get_x();
	y -= vector->get_y();
	z -= vector->get_z();
}

template <typename T>
double Vec3<T>::dot_product(Vec3<double>* vector)
{
	auto x_product = x * vector->get_x();
	auto y_product = y * vector->get_y();
	auto z_product = z * vector->get_z();

	return x_product + y_product + z_product;
}

template <typename T>
std::unique_ptr<Vec3<double>> Vec3<T>::cross_product(Vec3<double>* vector)
{
	auto new_x = (y * vector->get_z()) - (z * vector->get_y());
	auto new_y = (z * vector->get_x()) - (x * vector->get_z());
	auto new_z = (x * vector->get_y()) - (y * vector->get_x());

	return std::make_unique<Vec3<double>>(new_x, new_y, new_z);
}

template <typename T>
std::unique_ptr<Vec3<double>> Vec3<T>::normalize()
{
	double magnitude = length();

	double new_x = x / magnitude;
	double new_y = y / magnitude;
	double new_z = z / magnitude;

	return std::make_unique<Vec3<double>>(new_x, new_y, new_z);
}

template <typename T>
std::unique_ptr<Vec3<double>> Vec3<T>::lerp(Vec3<double>* vector, double weight)
{
	if (weight == 0)
	{
		return std::make_unique<Vec3<double>>(x, y, z);
	}
	else if (weight == 1)
	{
		return std::make_unique<Vec3<double>>(vector->get_x(), vector->get_y(), vector->get_z());
	}

	auto a_vector_x = (1 - weight) * x;
	auto a_vector_y = (1 - weight) * y;
	auto a_vector_z = (1 - weight) * z;

	auto b_vector_x = weight * vector->get_x();
	auto b_vector_y = weight * vector->get_y();
	auto b_vector_z = weight * vector->get_z();

	auto result_x = a_vector_x + b_vector_x;
	auto result_y = a_vector_y + b_vector_y;
	auto result_z = a_vector_z + b_vector_z;

	return std::make_unique<Vec3<double>>(result_x, result_y, result_z);
}