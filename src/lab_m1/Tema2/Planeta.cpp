#include "Planeta.h"

Planeta::Planeta(int tip, int inel, float dim_parinte) {
	x = 0;
	y = 0;
	z = 0;
	unghi = 0;
	this->tip = tip;
	this->inel = inel;

	// un switch cu initializari pentru fiecare tip
	switch (tip) {
	// soare
	case 0:
	{
		R = 1;
		G = 0.8;
		B = 0.1;
		this->raza = 0;
		this->dim = 15;
		attack = 0;
		break;
	}
	// planeta 1
	case 1:
	{
		R = 0.4;
		G = 0.8;
		B = 0.4;
		attack = 1;
		this->raza = 10 + inel * 30;
		this->dim = 2;
		
		break;
	}
	// planeta 2
	case 2:
	{
		R = 0.8;
		G = 0.5;
		B = 0.6;
		attack = 1;
		this->raza = 10 + inel * 30;
		this->dim = 4;
		break;
	}
	// planeta 3
	case 3:
	{
		R = 0.2;
		G = 0.6;
		B = 0.2;
		attack = 1;
		this->raza = 10 + inel * 30;
		this->dim = 8;
		break;
	}
	// planeta 4
	case 4:
	{
		R = 1;
		G = 0.6;
		B = 0;
		this->raza = 10 + inel * 30;
		this->dim = 10;
		break;
	}
	// planeta 5
	case 5:
	{
		R = 0.8;
		G = 0.2;
		B = 0.6;
		attack = 1;
		this->raza = 10 + inel * 30;
		this->dim = 5;
		break;
	}
	// satelit
	case 6:
	{
		R = 0.2;
		G = 0.2;
		B = 0.6;
		attack = 1;
		this->raza = inel * 30 + 10 + dim_parinte;
		this->dim = 1;
		break;
	}
	// asteroid
	case 7:
	{
		attack = 1;
		life = 3;
		break;
	}


	}

}

Planeta::Planeta() {
}

Planeta::~Planeta() {

}