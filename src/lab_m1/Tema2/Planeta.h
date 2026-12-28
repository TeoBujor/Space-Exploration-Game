#pragma once

#include <vector>
#include <glm/ext/vector_float3.hpp>

class Planeta {
public:

	Planeta(int tip, int inel, float dim_parinte);
	Planeta();
	~Planeta();

	std::vector<Planeta> sateliti;
	glm::vec3 vector_viteza;
	int tip, inel;
	float raza, unghi, viteza, dim;
	int attack, life;
	float R, G, B;
	float x, y, z;
};