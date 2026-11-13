#include "Carte.h"

Carte::Carte(int tip) {
	this->x = 0;
	this->y = 0;
	this->tip = tip;
	// un switch cu initializari pentru fiecare tip
	attack = 4;
	life = 6;
}

Carte::Carte() {
}

Carte::~Carte() {

}