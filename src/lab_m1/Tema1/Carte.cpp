#include "Carte.h"

Carte::Carte(int tip) {
	this->x = 0;
	this->y = 0;
	attack_available = false;
	this->tip = tip;
	// un switch cu initializari pentru fiecare tip
	attack = 4;
	life = 6;
	switch (tip)
		// carte erou
		case 0:
		{
			life = 30;
			attack = 0;
		}
	
}

Carte::Carte() {
}

Carte::~Carte() {

}