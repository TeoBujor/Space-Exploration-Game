#include "Planeta.h"
#include <iostream>

Planeta::Planeta(int tip, int inel, float dim_parinte) {
	x = 0;
	y = 0;
	z = 0;
	unghi = 0;
	this->tip = tip;
	this->inel = inel;
	this->raza = 3 + inel * 10;
	int nr_sateliti = 0, i;
	distrus = false;

	// un switch cu initializari pentru fiecare tip
	switch (tip) {
	// soare
	case 0:
	{
		R = 1;
		G = 0.8;
		B = 0.1;
		this->raza = 0;
		this->dim = 12;
		this->viteza = 40;
		this->raza = 0;
		attack = 20;
		break;
	}
	// planeta 1
	case 1:
	{
		R = 0.4;
		G = 0.8;
		B = 0.4;
		this->dim = 1;
		this->viteza = 30;
		attack = 15;
		nr_sateliti = 1;
		break;
	}
	// planeta 2
	case 2:
	{
		R = 0.8;
		G = 0.5;
		B = 0.6;
		this->dim = 2;
		this->viteza = 20;
		attack = 15;
		nr_sateliti = 1;
		break;
	}
	// planeta 3
	case 3:
	{
		R = 0.2;
		G = 0.6;
		B = 0.2;
		attack = 15;
		this->dim = 4;
		this->viteza = 10;
		nr_sateliti = 1;
		break;
	}
	// planeta 4
	case 4:
	{
		R = 1;
		G = 0.6;
		B = 0;
		attack = 15;
		this->dim = 5;
		this->viteza = 5;
		nr_sateliti = 1;
		break;
	}
	// planeta 5
	case 5:
	{
		R = 0.8;
		G = 0.2;
		B = 0.6;
		attack = 15;
		this->dim = 2.5;
		this->viteza = 20;
		nr_sateliti = 1;
		break;
	}
	//satelit
	case 6:
	{
		// fac satelitii de nuante de albastru inchis
		R = rand() / (float)RAND_MAX;
		G = R + 0.2;
		B = 1;
		attack = 15;
		// distanta pana la centrul planetei mama
		this->raza = dim_parinte + 2;
		this->dim = dim_parinte / 3.0;
		this->viteza = 150 - (10 * dim_parinte);
		break;
	}
	// asteroid
	case 7:
	{
		// std::cout << rand() << "\n" << RAND_MAX << "\n";
		// RAND_MAX este 32767
		// vreau sa fac toti asteroizi de culori mai spre rosu asa
		R = 0.6;
		G = rand() / (float)RAND_MAX / 2;
		B = rand() / (float)RAND_MAX / 2;
		// obtin un numar random intre -0.5 si 0.5, apoi il inmultesc cu 100
		// ca sa obtin un numar intre -50 si 50
		x = (rand() / (float)RAND_MAX - 0.5) * 100;
		y = (rand() / (float)RAND_MAX - 0.5) * 100;
		z = (rand() / (float)RAND_MAX - 0.5) * 100;
		
		this->dim = rand() / (float)RAND_MAX * 10;
		vector_viteza = glm::vec3(2 + rand() / (float)RAND_MAX * 10,
								  2 + rand() / (float)RAND_MAX * 10, 
								  2 + rand() / (float)RAND_MAX * 10);
		
		attack = 10;
		//life = 3;
		break;
	}

	// nava autonoma
	case 8:
	{
		// RAND_MAX este 32767
		// vreau sa fac toti asteroizi de culori mai spre rosu asa
		R = rand() / (float)RAND_MAX;
		G = rand() / (float)RAND_MAX;
		B = rand() / (float)RAND_MAX;
		// obtin un numar random intre -0.5 si 0.5, apoi il inmultesc cu 100
		// ca sa obtin un numar intre -50 si 50
		x = (rand() / (float)RAND_MAX - 0.5) * 100;
		y = (rand() / (float)RAND_MAX - 0.5) * 100;
		z = (rand() / (float)RAND_MAX - 0.5) * 100;

		vector_viteza = glm::vec3(5 + rand() / (float)RAND_MAX * 10, 0, 5 + rand() / (float)RAND_MAX * 10);

		dim = 2.45;
		attack = 5;
		//life = 3;
		break;
	}

	}

	for (i = 0; i < nr_sateliti; i++) {
		sateliti.push_back(*new Planeta(6, inel, this->dim));
	}

}

// pe asta o folosesc doar la proiectil
Planeta::Planeta(glm::vec3 pozitie, glm::vec3 directie) {
		x = pozitie[0];
		y = pozitie[1];
		z = pozitie[2];
		vector_viteza = directie * glm::vec3(100);
		R = 0;
		G = 1;
		B = 1;
		attack = 1;
		timp_ramas = 10.0;
		this->dim = 0.5;
		distrus = false;
}


Planeta::Planeta() {
}

Planeta::~Planeta() {

}