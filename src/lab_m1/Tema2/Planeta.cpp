#include "Planeta.h"

Planeta::Planeta(int tip, int inel, float dim_parinte) {
	x = 0;
	y = 0;
	z = 0;
	unghi = 0;
	this->tip = tip;
	this->inel = inel;
	this->raza = 3 + inel * 10;
	int nr_sateliti = 0, i;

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
		attack = 0;
		break;
	}
	// planeta 1
	case 1:
	{
		R = 0.4;
		G = 0.8;
		B = 0.4;
		this->dim = 1;
		this->viteza = 40;
		attack = 1;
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
		this->viteza = 30;
		attack = 1;
		nr_sateliti = 1;
		break;
	}
	// planeta 3
	case 3:
	{
		R = 0.2;
		G = 0.6;
		B = 0.2;
		attack = 1;
		this->dim = 4;
		this->viteza = 20;
		nr_sateliti = 1;
		break;
	}
	// planeta 4
	case 4:
	{
		R = 1;
		G = 0.6;
		B = 0;
		this->dim = 5;
		this->viteza = 15;
		nr_sateliti = 1;
		break;
	}
	// planeta 5
	case 5:
	{
		R = 0.8;
		G = 0.2;
		B = 0.6;
		attack = 1;
		this->dim = 2.5;
		this->viteza = 70;
		nr_sateliti = 1;
		break;
	}
	//satelit
	case 6:
	{
		R = 0.2;
		G = 0.2;
		B = 0.6;
		attack = 1;
		// distanta pana la centrul planetei mama
		this->raza = dim_parinte;
		this->dim = 0.5;
		this->viteza = 200;
		break;
	}
	// asteroid
	//case 7:
	//{
	//	attack = 1;
	//	life = 3;
	//	break;
	//}
	}

	for (i = 0; i < nr_sateliti; i++) {
		sateliti.push_back(*new Planeta(6, inel, this->dim));
	}

}

Planeta::Planeta() {
}

Planeta::~Planeta() {

}