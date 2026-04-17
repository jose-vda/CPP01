#include "Cat.hpp"
#include <iostream>

Cat::Cat() : _brain(new Brain())
{
	_type = "Cat";
	std::cout << "Cat constructed" << std::endl;
}

Cat::Cat(const Cat &o) : Animal(o), _brain(new Brain(*o._brain))
{
	std::cout << "Cat copy constructed" << std::endl;
}

Cat &Cat::operator=(const Cat &o)
{
	if (this != &o)
	{
		Animal::operator=(o);
		delete _brain;
		_brain = new Brain(*o._brain);
	}
	return *this;
}

Cat::~Cat()
{
	delete _brain;
	std::cout << "Cat destroyed" << std::endl;
}

void Cat::makeSound() const { std::cout << "Meow!" << std::endl; }
