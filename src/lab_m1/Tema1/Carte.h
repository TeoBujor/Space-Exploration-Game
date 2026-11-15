#pragma once

class Carte {
public:

	Carte(int tip);
	Carte();
	~Carte();

	int tip;
	int attack, life, mana;
	float R, G, B;
	float x, y;
	int attack_shake;

	bool attack_available;
};