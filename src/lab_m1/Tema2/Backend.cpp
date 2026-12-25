#include "Backend.h"
#include <iostream>

Backend::Backend() {
	int i;
	Planeta* planeta;
	planeta = new Planeta(0, 0, 0);

	// initializez soarele
	planete[0].push_back(*planeta);

	// initializez planetele si soarele
	for (i = 1; i <= 5; i++)
	{
		// initializez planeta
		planeta = new Planeta(i, i, 0);
		planete[i].push_back(*planeta);

		// for (i = 0; i < nr_sateliti; i++)
		// initializez satelitii
		planeta = new Planeta(6, i, planeta->dim);
		planete[i].push_back(*planeta);

	}

}


Backend::~Backend() {

}


