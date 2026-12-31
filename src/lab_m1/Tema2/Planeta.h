#pragma once

#include <vector>
#include <glm/ext/vector_float3.hpp>

class Planeta {
public:

	Planeta(int tip, int inel, float dim_parinte);
	Planeta(glm::vec3 pozitie, glm::vec3 directie);
	Planeta();
	~Planeta();

	std::vector<Planeta> sateliti;
	glm::vec3 vector_viteza; // viteza pentru asteroizi, proiectile si nave autonome
	int tip, inel;
	float raza, unghi, viteza, dim; // aia e viteza unghiulara pentru planete
	int attack, life;
	bool distrus;
	bool in_contact = false;
	float timp_ramas = 2.0f;
	float R, G, B;
	float x, y, z;
	
};