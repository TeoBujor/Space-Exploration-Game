#pragma once

class Carte {
public:

	Carte(int tip);
	Carte();
	~Carte();

	int tip;
	int attack, life, mana;
	float R, G, B;
	int x, y;
};