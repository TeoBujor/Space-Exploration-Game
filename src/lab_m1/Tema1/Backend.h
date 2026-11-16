#pragma once


#include "Carte.h"
#include <vector>


class Backend {
public:

	Backend();
	~Backend();

	void next_round();
	void computer_move();
	void attack(int player_card_index, int computer_card_index);
	void computer_attack(int player_card_index, int computer_card_index);
	void attack_computer_hero(int player_card_index);
	void attack_player_hero(int computer_card_index);

	int player_mana, computer_mana, max_mana;
	int runda;
	bool joc_incheiat = false;
	int castigator;
	float timp_ramas = 30;

	// vectori cu carti
	Carte player_hero, computer_hero;
	std::vector<Carte> player_stack, computer_stack;
	std::vector<Carte> player_hand, player_table;
	std::vector<Carte> computer_hand, computer_table;

	int computer_tank = -1, player_tank = -1;

	// functii/date pentru afisare

	// useri
	// runde
};