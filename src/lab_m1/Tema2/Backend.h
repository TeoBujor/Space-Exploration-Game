#pragma once


#include "Planeta.h"
#include <vector>


class Backend {
public:

	Backend();
	~Backend();
	std::vector<Planeta> planete;
	std::vector<Planeta> asteroizi;
	std::vector<Planeta> nave_autonome;


};