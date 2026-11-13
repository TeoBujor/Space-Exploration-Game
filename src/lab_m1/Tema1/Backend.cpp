#include "Backend.h"

Backend::Backend() {
	int i;
	Carte* temp; // = new Carte(0);
	
	// initializez pachetele
	

	// initializez mainile
	for (i = 1; i <= 5; i++) {
		temp = new Carte(i);
		player_hand.push_back(*temp);
		temp = new Carte(i);
		computer_hand.push_back(*temp);
	}

	// initializez stack-urile
	for (i = 1; i <= 25; i++) {
		temp = new Carte(i % 5 + 1);
		player_stack.push_back(*temp);
		temp = new Carte(i % 5 + 1);
		computer_stack.push_back(*temp);
	}


}


Backend::~Backend() {

}