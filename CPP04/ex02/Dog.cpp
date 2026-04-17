#include "Dog.hpp"
#include <iostream>

Dog::Dog() : _brain(new Brain())
{
	_type = "Dog";
	std::cout << "Dog constructed" << std::endl;
}

Dog::Dog(const Dog &o) : Animal(o), _brain(new Brain(*o._brain))
{
	std::cout << "Dog copy constructed" << std::endl;
}

Dog &Dog::operator=(const Dog &o)
{
	if (this != &o)
	{
		Animal::operator=(o);
		delete _brain;
		_brain = new Brain(*o._brain);
	}
	return *this;
}

Dog::~Dog()
{
	delete _brain;
	std::cout << "Dog destroyed" << std::endl;
}

void Dog::makeSound() const { std::cout << "Woof!" << std::endl; }
