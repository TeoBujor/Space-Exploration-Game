#include "Carte.h"

Carte::Carte(int tip) {
	this->x = 0;
	this->y = 0;
	attack_available = false;
	this->tip = tip;
	// un switch cu initializari pentru fiecare tip
	switch (tip) {
		// carte erou
	case 0:
	{
		life = 30;
		attack = 0;
		break;
	}
	case 1:
	{
		attack = 1;
		life = 2;
		mana = 1;
		break;
	}
	case 2:
	{
		attack = 1;
		life = 3;
		mana = 1;
		break;
	}
	case 3:
	{
		attack = 4;
		life = 6;
		mana = 3;
		break;
	}
	case 4:
	{
		attack = 5;
		life = 9;
		mana = 5;
		break;
	}
	case 5:
	{
		attack = 3;
		life = 3;
		mana = 2;
		break;
	}
	// lifesteal
	case 6:
	{
		attack = 3;
		life = 3;
		mana = 4;
		break;
	}
	// charge
	case 7:
	{
		attack = 3;
		life = 3;
		mana = 2;
		attack_available = true;
		break;
	}
	// tank
	case 8:
	{
		attack = 3;
		life = 6;
		mana = 2;
		break;
	}
	// silence
	case 9:
	{
		attack = 3;
		life = 3;
		mana = 2;
		break;
	}
	}
	
}

Carte::Carte() {
}

Carte::~Carte() {

}