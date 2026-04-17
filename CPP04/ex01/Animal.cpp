#include "Animal.hpp"
#include <iostream>

Animal::Animal() : _type("Animal") { std::cout << "Animal constructed" << std::endl; }
Animal::Animal(const Animal &o) : _type(o._type) { std::cout << "Animal copy constructed" << std::endl; }
Animal &Animal::operator=(const Animal &o) { if (this != &o) _type = o._type; return *this; }
Animal::~Animal() { std::cout << "Animal destroyed" << std::endl; }
void Animal::makeSound() const { std::cout << "..." << std::endl; }
std::string Animal::getType() const { return _type; }
