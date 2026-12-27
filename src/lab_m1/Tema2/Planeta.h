#pragma once

#include <vector>

class Planeta {
public:

	Planeta(int tip, int inel, float dim_parinte);
	Planeta();
	~Planeta();

	std::vector<Planeta> sateliti;
	int tip, inel;
	float raza, unghi, viteza, dim;
	int attack, life;
	float R, G, B;
	float x, y, z;
};