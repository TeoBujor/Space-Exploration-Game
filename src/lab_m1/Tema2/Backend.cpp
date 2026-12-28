#include "Backend.h"
#include <iostream>

Backend::Backend() {
	int i;
	Planeta* planeta;
	Planeta* asteroid;
	Planeta* nava_autonoma;

	
	// initializez soarele
	planeta = new Planeta(0, 0, 0);
	planete.push_back(*planeta);
	// initializez planetele si 
	for (i = 1; i <= 5; i++)
	{
		// initializez planeta
		planeta = new Planeta(i, i, 0);
		planete.push_back(*planeta);
	}

	// initializez asteroizii
	for (i = 1; i <= 10; i++)
	{
		asteroid = new Planeta(7, i, i);
		asteroizi.push_back(*asteroid);
	}

	// initializez navele autonome
	for (i = 1; i <= 3; i++)
	{
		nava_autonoma = new Planeta(8, 0, 0);
		nave_autonome.push_back(*nava_autonoma);
	}



}


Backend::~Backend() {
}


