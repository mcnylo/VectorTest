#include "../include/Vec2.h"
#include "../include/Vec3.h"
#include <iostream>
#include <memory>

using namespace std;

int main()
{
	// 2D VECTORS
	// ================================
	// Creating two 2D vectors
	auto vectorA = new Vec2(2.0, 5.0);

	cout << "2D Vector A was created!" << "\n";
	cout << "X: " << vectorA->get_x() << "\n";
	cout << "Y: " << vectorA->get_y() << "\n";
	cout << "- - - - -\n";
	cout << "Length: " << vectorA->length() << "\n";
	cout << "Length Squared: " << vectorA->length_squared() << "\n\n";

	auto vectorB = new Vec2(6.0, 7.0);

	cout << "2D Vector B was created!" << "\n";
	cout << "X: " << vectorB->get_x() << "\n";
	cout << "Y: " << vectorB->get_y() << "\n";
	cout << "- - - - -\n";
	cout << "Length: " << vectorB->length() << "\n";
	cout << "Length Squared: " << vectorB->length_squared() << "\n\n";

	// 2D distance, dot, and cross product
	cout << "Distance between Vector A and Vector B: " << vectorA->distance(vectorB) << "\n\n";

	cout << "Dot Product of Vector A and Vector B: " << vectorA->dot_product(vectorB) << "\n\n";

	cout << "Cross Product of Vector A and Vector B: " << vectorA->cross_product(vectorB) << "\n\n";

	// 2D lerp
	auto lerpVector = vectorA->lerp(vectorB, 0.25);
	cout << "Lerp between Vector A and Vector B: (" << lerpVector->get_x() << ", " << lerpVector->get_y() << ")\n\n";

	lerpVector.reset();

	// 2D normalization
	auto normalizedVector = vectorA->normalize();

	delete(vectorA);
	delete(vectorB);

	cout << "Vector A was normalized!" << "\n";
	cout << "X: " << normalizedVector->get_x() << "\n";
	cout << "Y: " << normalizedVector->get_y() << "\n";
	cout << "- - - - -\n";
	cout << "Length: " << normalizedVector->length() << "\n";
	cout << "Length Squared: " << normalizedVector->length_squared() << "\n";

	normalizedVector.reset();

	cout << "\n==============================\n\n";

	// 3D VECTORS
	// ================================
	// Creating two 3D vectors
	auto vectorC = new Vec3(2.0, 5.0, 3.0);

	cout << "3D Vector C was created!" << "\n";
	cout << "X: " << vectorC->get_x() << "\n";
	cout << "Y: " << vectorC->get_y() << "\n";
	cout << "Z: " << vectorC->get_z() << "\n";
	cout << "- - - - -\n";
	cout << "Length: " << vectorC->length() << "\n";
	cout << "Length Squared: " << vectorC->length_squared() << "\n\n";

	auto vectorD = new Vec3(6.0, 7.0, 5.0);

	cout << "3D Vector D was created!" << "\n";
	cout << "X: " << vectorD->get_x() << "\n";
	cout << "Y: " << vectorD->get_y() << "\n";
	cout << "Z: " << vectorD->get_z() << "\n";
	cout << "- - - - -\n";
	cout << "Length: " << vectorD->length() << "\n";
	cout << "Length Squared: " << vectorD->length_squared() << "\n\n";

	// 3D distance, dot, and cross product
	cout << "Distance between Vector C and Vector D: " << vectorC->distance(vectorD) << "\n\n";

	cout << "Dot Product of Vector C and Vector D: " << vectorC->dot_product(vectorD) << "\n\n";

	auto crossProductVector = vectorC->cross_product(vectorD);
	cout << "Cross Product of Vector C and Vector D: (" << crossProductVector->get_x() << ", " << crossProductVector->get_y() << ", " << crossProductVector->get_z() << ")\n\n";

	crossProductVector.reset();

	// 3D lerp
	auto lerpVector2 = vectorC->lerp(vectorD, 0.25);
	cout << "Lerp between Vector C and Vector D: (" << lerpVector2->get_x() << ", " << lerpVector2->get_y() << ", " << lerpVector2->get_z() << ")\n\n";

	lerpVector.reset();

	// 3D normalization
	auto normalizedVector2 = vectorC->normalize();

	delete(vectorC);
	delete(vectorD);

	cout << "Vector C was normalized!" << "\n";
	cout << "X: " << normalizedVector2->get_x() << "\n";
	cout << "Y: " << normalizedVector2->get_y() << "\n";
	cout << "Z: " << normalizedVector2->get_z() << "\n";
	cout << "- - - - -\n";
	cout << "Length: " << normalizedVector2->length() << "\n";
	cout << "Length Squared: " << normalizedVector2->length_squared() << "\n";

	normalizedVector2.reset();

	return 0;
}
