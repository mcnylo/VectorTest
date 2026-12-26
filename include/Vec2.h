#pragma once

#include <math.h>
#include <memory>

template<typename T>
class Vec2
{
private:
	T x;
	T y;

public:
	Vec2();
	Vec2(T x, T y);
	Vec2(T scalar);

	T get_x() const;
	T get_y() const;
	void set_x(T new_x);
	void set_y(T new_y);

	double length() const;
	double length_squared() const;
	double distance(Vec2<double>* b_vector) const;

	void add(Vec2<double>* vector);
	void subtract(Vec2<double>* vector);
	double dot_product(Vec2<double>* vector);
	double cross_product(Vec2<double>* vector);

	std::unique_ptr<Vec2<double>> normalize();
	std::unique_ptr<Vec2<double>> lerp(Vec2<double>* vector, double weight);
};

// ============================================================================================

template <typename T>
Vec2<T>::Vec2()
{
	x = 0.0;
	y = 0.0;
}

template <typename T>
Vec2<T>::Vec2(T x, T y)
{
	this->x = static_cast<double>(x);
	this->y = static_cast<double>(y);
}

template <typename T>
Vec2<T>::Vec2(T scalar)
{
	x = static_cast<double>(scalar);
	y = static_cast<double>(scalar);
}

// ================================================================================================

template <typename T>
T Vec2<T>::get_x() const
{
	return x;
}

template <typename T>
T Vec2<T>::get_y() const
{
	return y;
}

template <typename T>
void Vec2<T>::set_x(T new_x)
{
	this->x = static_cast<double>(new_x);
}

template <typename T>
void Vec2<T>::set_y(T new_y)
{
	this->y = static_cast<double>(new_y);
}

template <typename T>
double Vec2<T>::length() const
{
	return sqrt((x * x) + (y * y));
}

template <typename T>
double Vec2<T>::length_squared() const
{
	return length() * length();
}

template <typename T>
double Vec2<T>::distance(Vec2<double>* b_vector) const
{
	auto x_squared = (b_vector->get_x() - this->x) * (b_vector->get_x() - this->x);
	auto y_squared = (b_vector->get_y() - this->y) * (b_vector->get_y() - this->y);

	return sqrt(x_squared + y_squared);
}

template <typename T>
void Vec2<T>::add(Vec2<double>* vector)
{
	x += vector->get_x();
	y += vector->get_y();
}

template <typename T>
void Vec2<T>::subtract(Vec2<double>* vector)
{
	x -= vector->get_x();
	y -= vector->get_y();
}

template <typename T>
double Vec2<T>::dot_product(Vec2<double>* vector)
{
	auto x_product = x * vector->get_x();
	auto y_product = y * vector->get_y();

	return x_product + y_product;
}

template <typename T>
double Vec2<T>::cross_product(Vec2<double>* vector)
{
	auto xy_product = x * vector->get_y();
	auto yx_product = y * vector->get_x();

	return xy_product - yx_product;
}

template <typename T>
std::unique_ptr<Vec2<double>> Vec2<T>::normalize()
{
	double magnitude = length();

	double new_x = x / magnitude;
	double new_y = y / magnitude;

	return std::make_unique<Vec2<double>>(new_x, new_y);
}

template <typename T>
std::unique_ptr<Vec2<double>> Vec2<T>::lerp(Vec2<double>* vector, double weight)
{
	if (weight == 0)
	{
		return std::make_unique<Vec2<double>>(x, y);
	}
	else if (weight == 1)
	{
		return std::make_unique<Vec2<double>>(vector->get_x(), vector->get_y());
	}

	auto a_vector_x = (1 - weight) * x;
	auto a_vector_y = (1 - weight) * y;

	auto b_vector_x = weight * vector->get_x();
	auto b_vector_y = weight * vector->get_y();

	auto result_x = a_vector_x + b_vector_x;
	auto result_y = a_vector_y + b_vector_y;

	return std::make_unique<Vec2<double>>(result_x, result_y);
}