#pragma once

class Planeta {
public:

	Planeta(int tip, int inel, float dim_parinte);
	Planeta();
	~Planeta();

	int tip, inel;
	float raza, unghi;
	float dim;
	int attack, life;
	float R, G, B;
	float x, y, z;
};