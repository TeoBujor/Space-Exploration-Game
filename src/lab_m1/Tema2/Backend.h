#pragma once


#include "Planeta.h"
#include <vector>


class Backend {
public:

	Backend();
	~Backend();
	std::vector<Planeta> planete;
	std::vector<Planeta> asteroizi;
	std::vector<Planeta> nave_autonome;
	std::vector<Planeta> proiectile;
	float viata_jucator = 100;

	void rezolva_coliziuni(glm::vec3 pozitia_rachetei, glm::vec3 &pozitia_camerei);
	bool rezolva_sfere_de_colziune(glm::vec3& pozitie_obiect_1, Planeta& obiect2, float raza_1, float raza_2, int tip_obiect_1);
	void curata_obiectele_distruse(glm::vec3 pozitia_rachetei);

};