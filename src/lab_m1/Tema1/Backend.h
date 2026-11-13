#pragma once


#include "Carte.h"
#include <vector>


class Backend {
public:

	Backend();
	~Backend();

	
	int player_mana = 4, computer_mana, max_mana = 7;

	// vectori cu carti
	Carte player_hero, computer_hero;
	std::vector<Carte> player_stack, computer_stack;
	std::vector<Carte> player_hand, player_table;
	std::vector<Carte> computer_hand, computer_table;


	// functii/date pentru afisare

	// useri
	// runde
};