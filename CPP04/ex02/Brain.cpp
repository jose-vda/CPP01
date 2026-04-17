#include "Brain.hpp"
#include <iostream>

Brain::Brain() { std::cout << "Brain constructed" << std::endl; }
Brain::Brain(const Brain &o) { *this = o; std::cout << "Brain copy constructed" << std::endl; }
Brain &Brain::operator=(const Brain &o)
{
	if (this != &o)
		for (int i = 0; i < 100; i++) ideas[i] = o.ideas[i];
	return *this;
}
Brain::~Brain() { std::cout << "Brain destroyed" << std::endl; }
