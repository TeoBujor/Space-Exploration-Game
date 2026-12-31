#include "Backend.h"
#include <iostream>
//#include <vector>
#include "utils/math_utils.h"


Backend::Backend() {
	int i;
	Planeta* planeta;
	Planeta* asteroid;
	Planeta* nava_autonoma;

	
	// initializez soarele
	planeta = new Planeta(0, 0, 0);
	planete.push_back(*planeta);
	// initializez planetele si 
	for (i = 1; i <= 5; i++)
	{
		// initializez planeta
		planeta = new Planeta(i, i, 0);
		planete.push_back(*planeta);
	}

	// initializez asteroizii
	for (i = 1; i <= 10; i++)
	{
		asteroid = new Planeta(7, i, i);
		asteroizi.push_back(*asteroid);
	}

	// initializez navele autonome
	for (i = 1; i <= 3; i++)
	{
		nava_autonoma = new Planeta(8, 0, 0);
		nave_autonome.push_back(*nava_autonoma);
	}



}


Backend::~Backend() {
}

// cred ca va trebui sa dau camera ca parametru aici ca sa-i pot modifica pozitia
void Backend::rezolva_coliziuni(glm::vec3 pozitia_rachetei, glm::vec3 &pozitia_camerei)
{
	
	glm::vec3 dif_camera_racheta = pozitia_camerei - pozitia_rachetei;
	float dim_obiect1 = 2.45;

	// testez coliziunuile rachetei playerului
	if (viata_jucator > 0) {
		for (Planeta& planeta : planete)
		{
			// testez coliziunea cu planetele
			planeta.x = cos(RADIANS(planeta.unghi)) * planeta.raza;
			planeta.z = -sin(RADIANS(planeta.unghi)) * planeta.raza;
			float raza_sfera = planeta.dim * 0.5f;
			rezolva_sfere_de_colziune(pozitia_rachetei, planeta, dim_obiect1, raza_sfera, 0);

			// testez coliziunea cu satelitii
			for (Planeta& satelit : planeta.sateliti) {
				// testez coliziunea cu planetele
				satelit.x = cos(RADIANS(satelit.unghi + planeta.unghi)) * satelit.raza + planeta.x;
				satelit.z = -sin(RADIANS(satelit.unghi + planeta.unghi)) * satelit.raza + planeta.z;
				rezolva_sfere_de_colziune(pozitia_rachetei, satelit, dim_obiect1, satelit.dim * 0.5f, 0);
			}
		}
		// testez coliziunea cu asteroizii
		for (Planeta& asteroid : asteroizi)
		{
			float raza_sfera = asteroid.dim * 0.5f;
			rezolva_sfere_de_colziune(pozitia_rachetei, asteroid, dim_obiect1, raza_sfera, 0);
		}
		// testez coliziunea cu navele autonome
		for (Planeta& nava_autonoma : nave_autonome)
		{
			float raza_sfera = nava_autonoma.dim * 0.5f;
			rezolva_sfere_de_colziune(pozitia_rachetei, nava_autonoma, dim_obiect1, raza_sfera, 0);
		}
		pozitia_camerei = pozitia_rachetei + dif_camera_racheta;
	}



	// testez coliziunile asteroizilor
	glm::vec3 pozitie_asteroid;
	for (Planeta& asteroid : asteroizi) {
		pozitie_asteroid = glm::vec3(asteroid.x, asteroid.y, asteroid.z);
		for (Planeta& planeta : planete)
		{
			// testez coliziunea cu planetele
			planeta.x = cos(RADIANS(planeta.unghi)) * planeta.raza;
			planeta.z = -sin(RADIANS(planeta.unghi)) * planeta.raza;
			float raza_sfera = planeta.dim * 0.5f;
			rezolva_sfere_de_colziune(pozitie_asteroid, planeta, asteroid.dim * 0.5f, raza_sfera, 1);

			// testez coliziunea cu satelitii
			for (Planeta& satelit : planeta.sateliti) {
				// testez coliziunea cu planetele
				satelit.x = cos(RADIANS(satelit.unghi + planeta.unghi)) * satelit.raza + planeta.x;
				satelit.z = -sin(RADIANS(satelit.unghi + planeta.unghi)) * satelit.raza + planeta.z;
				rezolva_sfere_de_colziune(pozitie_asteroid, satelit, asteroid.dim * 0.5f, satelit.dim * 0.5f, 1);
			}
		}
		// testez coliziunea cu asteroizii
		for (Planeta& asteroid2 : asteroizi)
		{
			if (&asteroid2 == &asteroid)
				continue;
			float raza_sfera = asteroid.dim * 0.5f;
			rezolva_sfere_de_colziune(pozitie_asteroid, asteroid2, asteroid.dim * 0.5f, raza_sfera, 1);
		}
		// testez coliziunea cu navele autonome
		for (Planeta& nava_autonoma : nave_autonome)
		{
			float raza_sfera = nava_autonoma.dim * 0.5f;
			rezolva_sfere_de_colziune(pozitie_asteroid, nava_autonoma, asteroid.dim * 0.5f, raza_sfera, 1);
		}
		asteroid.x = pozitie_asteroid.x;
		asteroid.y = pozitie_asteroid.y;
		asteroid.z = pozitie_asteroid.z;
	}


	// testez coliziunile proiectilelor
	glm::vec3 pozitie_proiectil;
	bool lovit = false;
	for (Planeta& proiectil : proiectile) {
		pozitie_proiectil = glm::vec3 (proiectil.x, proiectil.y, proiectil.z);
		for (Planeta& planeta : planete)
		{
			// testez coliziunea cu planetele
			planeta.x = cos(RADIANS(planeta.unghi)) * planeta.raza;
			planeta.z = -sin(RADIANS(planeta.unghi)) * planeta.raza;
			float raza_sfera = planeta.dim * 0.5f;
			lovit = rezolva_sfere_de_colziune(pozitie_proiectil, planeta, proiectil.dim * 0.5f, raza_sfera, 2);
			if (lovit)
				proiectil.distrus = true;
			// testez coliziunea cu satelitii
			for (Planeta& satelit : planeta.sateliti) {
				// testez coliziunea cu planetele
				satelit.x = cos(RADIANS(satelit.unghi + planeta.unghi)) * satelit.raza + planeta.x;
				satelit.z = -sin(RADIANS(satelit.unghi + planeta.unghi)) * satelit.raza + planeta.z;
				lovit = rezolva_sfere_de_colziune(pozitie_proiectil, satelit, proiectil.dim * 0.5f, satelit.dim * 0.5f, 2);
				if (lovit)
					proiectil.distrus = true;
			}
		}
		// testez coliziunea cu asteroizii
		for (Planeta& asteroid : asteroizi)
		{
			float raza_sfera = asteroid.dim * 0.5f;
			lovit = rezolva_sfere_de_colziune(pozitie_proiectil, asteroid, proiectil.dim * 0.5f, raza_sfera, 2);
			if (lovit) {
				proiectil.distrus = true;
				break;
			}
		}
		// testez coliziunea cu navele autonome
		for (Planeta& nava_autonoma : nave_autonome)
		{
			float raza_sfera = nava_autonoma.dim * 0.5f;
			lovit = rezolva_sfere_de_colziune(pozitie_proiectil, nava_autonoma, proiectil.dim * 0.5f, raza_sfera, 2);
			if (lovit)
				proiectil.distrus = true;
		}
		
	}

	curata_obiectele_distruse();
}

// functia returneaza adevarat daca a avut loc o coliziune
bool Backend::rezolva_sfere_de_colziune(glm::vec3& pozitie_obiect_1, Planeta& obiect2, float raza_1, float raza_2, int tip_obiect_1) {

	if (obiect2.distrus)
		return false;

	float distanta_pana_la_obiect2_pow2 = 
		(pozitie_obiect_1[0] - obiect2.x) * (pozitie_obiect_1[0] - obiect2.x) +
		(pozitie_obiect_1[1] - obiect2.y) * (pozitie_obiect_1[1] - obiect2.y) +
		(pozitie_obiect_1[2] - obiect2.z) * (pozitie_obiect_1[2] - obiect2.z);
	if (distanta_pana_la_obiect2_pow2 < (raza_1 + raza_2) * (raza_1 + raza_2)) 
	{
		// daca obiectul 1 se afla prea aproape de obiectul 2, atunci este mutat
		pozitie_obiect_1 += (pozitie_obiect_1 - glm::vec3(obiect2.x, obiect2.y, obiect2.z)) /
							sqrt(distanta_pana_la_obiect2_pow2) * (raza_1 + raza_2 - sqrt(distanta_pana_la_obiect2_pow2));
		
		// daca obiectul1 e proiectil si obiectul 2 este asteroid sau racheta, atunci trebuie marcat ca distrus
		if (tip_obiect_1 == 2 && (obiect2.tip == 7 || obiect2.tip == 8)) {
			obiect2.distrus = true;
			// daca e asteroid, atunci desenez particulele de distrugere
			if (obiect2.tip == 7) {
				int i;
				for (i = 1; i <= 30; i++)
				{
					Planeta* particula;
					particula = new Planeta(7, i, i);
					particula->x = obiect2.x;
					particula->y = obiect2.y;
					particula->z = obiect2.z;
					particula->distrus = true;
					particula->dim = 1 + obiect2.dim * rand() / (float)RAND_MAX;
					asteroizi.push_back(*particula);
				}
			}
		}

		// daca e racheta playerului
		if (!obiect2.in_contact && tip_obiect_1 == 0) {
			// damage nava
			viata_jucator -= obiect2.attack;
			std::cout << "damage nava\n";
			switch (obiect2.tip) {
			case 0:
				std::cout << "soare -20\n"; break;
			case 6:
				std::cout << "satelit -15\n"; break;
			case 7:
				std::cout << "asteroid -10\n"; break;
			case 8:
				std::cout << "nava inamic -5\n"; break;
			default:
				std::cout << "planeta -15\n"; break;
			}

			obiect2.in_contact = true;
		}
		return true;
	}

	if (tip_obiect_1 == 0)
		obiect2.in_contact = false;
	return false;


}




void Backend::curata_obiectele_distruse() {
	int i;

	for (i = 0; i < proiectile.size(); i++) {
		if (proiectile[i].distrus)
			proiectile.erase(proiectile.begin() + i);
	}

	for (i = 0; i < asteroizi.size(); i++) {
		if (asteroizi[i].timp_ramas <= 0)
			asteroizi.erase(asteroizi.begin() + i);
	}

	for (i = 0; i < nave_autonome.size(); i++) {
		if (nave_autonome[i].timp_ramas <= 0)
			nave_autonome.erase(nave_autonome.begin() + i);
	}
}

