#include "WrongAnimal.hpp"
#include <iostream>

WrongAnimal::WrongAnimal() : _type("WrongAnimal") { std::cout << "WrongAnimal constructed" << std::endl; }
WrongAnimal::WrongAnimal(const WrongAnimal &o) : _type(o._type) { std::cout << "WrongAnimal copy constructed" << std::endl; }
WrongAnimal &WrongAnimal::operator=(const WrongAnimal &o) { if (this != &o) _type = o._type; return *this; }
WrongAnimal::~WrongAnimal() { std::cout << "WrongAnimal destroyed" << std::endl; }

void WrongAnimal::makeSound() const { std::cout << "..." << std::endl; }
std::string WrongAnimal::getType() const { return _type; }
