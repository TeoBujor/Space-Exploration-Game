#include "Backend.h"
#include "lab_m1/Tema1/desene.h"
#include <iostream>

 using namespace desene; 

Backend::Backend() {
	int i;
	Carte* temp; // = new Carte(0);
	
	player_mana = 1;
	computer_mana = 1;
	max_mana = 1;
	runda = 1;


	// initializez mainile
	for (i = 1; i <= 5; i++) {
		temp = new Carte(i);
		temp->x = x_player_stack;
		temp->y = y_player_stack;
		player_hand.push_back(*temp);
		
		temp = new Carte(i);
		temp->x = x_player_stack;
		temp->y = y_computer_stack;
		computer_hand.push_back(*temp);
	}

	// as putea folosi asa ceva la prezentare ca sa incep in mana cu toate cartile cu abilitati
	//for (i = 6; i <= 9; i++) {
	//	temp = new Carte(i);
	//	temp->x = x_player_stack;
	//	temp->y = y_player_stack;
	//	player_hand.push_back(*temp);
	//}


	// initializez stack-urile
	for (i = 1; i <= 25; i++) {
		temp = new Carte(i % 9 + 1);
		temp->x = x_player_stack;
		temp->y = y_player_stack;
		player_stack.push_back(*temp);

		temp = new Carte(i % 9 + 1);
		temp->x = x_player_stack;
		temp->y = y_computer_stack;
		computer_stack.push_back(*temp);
	}

	player_hero = *(new Carte(0));
	computer_hero = *(new Carte(0));


}


Backend::~Backend() {

}


void Backend::attack(int player_card_index, int computer_card_index) {
	// doar in caz ca formula face ceva ciudat
	if (player_card_index < 1 || player_card_index > player_table.size()) 
		return;
	if (computer_card_index < 1 || computer_card_index > computer_table.size()) 
		return;
	Carte &player_card = player_table.at(player_card_index - 1);
	Carte &computer_card = computer_table.at(computer_card_index - 1);
	// daca are tank sunt obligat sa-l atac
	if (computer_tank != -1 && computer_card.tip != 8) {
		return;
	}
	if (player_card.attack_available == true)
		player_card.attack_available = false;
	else
		return;
	computer_card.attack_shake = 5;
	player_card.attack_shake = 5;
	computer_card.life -= player_card.attack;
	player_card.life -= computer_card.attack;
	// daca este lifesteal
	if (player_card.tip == 6)
		player_hero.life += player_card.attack;
	
	if (player_card.life <= 0) {
		int tip_carte_moarta = player_card.tip;
		player_table.erase(player_table.begin() + player_card_index - 1);
		if (tip_carte_moarta == 8) {
			int sw = 0;
			for (Carte temp : player_table)
				if (temp.tip == 8) {
					sw = 1;
					break;
				}
			if (sw == 0)
				player_tank = -1;
		}
	}
	if (computer_card.life <= 0) {
		int tip_carte_moarta = computer_card.tip;
		computer_table.erase(computer_table.begin() + computer_card_index - 1);
		if (tip_carte_moarta == 8) {
			int sw = 0;
			for (Carte temp : computer_table)
				if (temp.tip == 8) {
					sw = 1;
					break;
				}
			if (sw == 0)
				computer_tank = -1;
		}
	}
}
void Backend::computer_attack(int player_card_index, int computer_card_index) {
	Carte& player_card = player_table.at(player_card_index - 1);
	Carte& computer_card = computer_table.at(computer_card_index - 1);
	// daca are tank sunt obligat sa-l atac
	if (player_tank != -1 && player_card.tip != 8) {
		return;
	}
	if (computer_card.attack_available == true)
		computer_card.attack_available = false;
	else
		return;
	computer_card.attack_shake = 5;
	player_card.attack_shake = 5;
	computer_card.life -= player_card.attack;
	player_card.life -= computer_card.attack;
	// daca este lifesteal
	if (computer_card.tip == 6)
		computer_hero.life += computer_card.attack;

	if (player_card.life <= 0) {
		int tip_carte_moarta = player_card.tip;
		player_table.erase(player_table.begin() + player_card_index - 1);
		if (tip_carte_moarta == 8) {
			int sw = 0;
			for (Carte temp : player_table)
				if (temp.tip == 8) {
					sw = 1;
					break;
				}
			if (sw == 0)
				player_tank = -1;
		}
	}
	if (computer_card.life <= 0) {
		int tip_carte_moarta = computer_card.tip;
		computer_table.erase(computer_table.begin() + computer_card_index - 1);
		if (tip_carte_moarta == 8) {
			int sw = 0;
			for (Carte temp : computer_table)
				if (temp.tip == 8) {
					sw = 1;
					break;
				}
			if (sw == 0)
				computer_tank = -1;
		}
	}
}
void Backend::attack_computer_hero(int player_card_index) {
	Carte& player_card = player_table.at(player_card_index - 1);
	// daca are tank sunt obligat sa-l atac
	if (computer_tank != -1) {
		return;
	}
	if (player_card.attack_available == true)
		player_card.attack_available = false;
	else
		return;
	computer_hero.life -= player_card.attack;
	// daca este lifesteal
	if (player_card.tip == 6)
		player_hero.life += player_card.attack;
	if (computer_hero.life <= 0) {
		std::cout << "eroul computerului a fost omorat";
		joc_incheiat = true;
		castigator = 0;
	}
}
void Backend::attack_player_hero(int computer_card_index) {
	std::cout << "atac eroul playerului" << "\n";
	Carte& computer_card = computer_table.at(computer_card_index - 1);
	// daca are tank sunt obligat sa-l atac
	if (player_tank != -1) {
		return;
	}
	if (computer_card.attack_available == true)
		computer_card.attack_available = false;
	else
		return;
	player_hero.life -= computer_card.attack;
	// daca este lifesteal
	if (computer_card.tip == 6)
		computer_hero.life += computer_card.attack;
	if (player_hero.life <= 0) {
		std::cout << "eroul playerului a fost omorat";
		joc_incheiat = true;
		castigator = 1;
	}
}



void Backend::next_round() {
	timp_ramas = 30;

	Carte temp;
	if (computer_hand.size() < 15 && !computer_stack.empty()) {
		temp = computer_stack.back(); computer_stack.pop_back();
		temp.x = x_player_stack;
		temp.y = y_computer_stack;
		computer_hand.push_back(temp);
	}

	for (Carte& carte : computer_table) {
		carte.attack_available = true;
	}
	computer_move();

	if (max_mana < 10)
		max_mana++;
	computer_mana = max_mana;
	player_mana = max_mana;

	// computerul si-a finalizat runda
	if (player_hand.size() < 15 && !player_stack.empty()) {
		temp = player_stack.back(); player_stack.pop_back();
		temp.x = x_player_stack;
		temp.y = y_player_stack;
		player_hand.push_back(temp);
	}

	// incarca iar cartile pentru atac
	for (Carte &carte : player_table) {
		carte.attack_available = true;
	}


}

void Backend::computer_move() {	
	int index;
	// atacuri
	int i;
	// aici parcurg invers pentru ca atunci cand o carte este distrusa apar probleme
	for (i = computer_table.size(); i >= 1; i--) {
		index = rand() % (player_table.size() + 1);
		// ataca eroul
		if (index == 0) {
			attack_player_hero(i);
			continue;
		}
		// ataca o carte
		computer_attack(index, i);
	}

	// pune carti pe masa
	for (i = 0; i < 5; i++) {
		// pot pune maxim 12 carti pe tabla
		if (computer_table.size() > 11)
			return;
		if (computer_hand.empty())
			return;
		// aleg o carte random din mana

		index = rand() % computer_hand.size();
		Carte carte_aleasa = computer_hand.at(index);
		// daca are mana suficienta, o pune pe tabla
		if (carte_aleasa.mana <= computer_mana) {
			// daca pune pe masa o carte tank
			if (carte_aleasa.tip == 8)
				computer_tank = computer_table.size();
			computer_table.push_back(carte_aleasa);
			computer_mana -= carte_aleasa.mana;
			computer_hand.erase(computer_hand.begin() + index);
		}
	}

}