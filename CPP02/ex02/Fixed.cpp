#include "Fixed.hpp"
#include <iostream>
#include <cmath>

Fixed::Fixed() : _value(0) {}
Fixed::Fixed(const int n) : _value(n << _bits) {}
Fixed::Fixed(const float f) : _value((int)roundf(f * (1 << _bits))) {}
Fixed::Fixed(const Fixed &other) : _value(other._value) {}

Fixed &Fixed::operator=(const Fixed &other)
{
	if (this != &other)
		_value = other._value;
	return *this;
}

Fixed::~Fixed() {}

int		Fixed::getRawBits() const { return _value; }
void	Fixed::setRawBits(int const raw) { _value = raw; }
float	Fixed::toFloat() const { return (float)_value / (1 << _bits); }
int		Fixed::toInt() const { return _value >> _bits; }

bool Fixed::operator>(const Fixed &o)  const { return _value > o._value; }
bool Fixed::operator<(const Fixed &o)  const { return _value < o._value; }
bool Fixed::operator>=(const Fixed &o) const { return _value >= o._value; }
bool Fixed::operator<=(const Fixed &o) const { return _value <= o._value; }
bool Fixed::operator==(const Fixed &o) const { return _value == o._value; }
bool Fixed::operator!=(const Fixed &o) const { return _value != o._value; }

Fixed Fixed::operator+(const Fixed &o) const
{
	Fixed r;
	r._value = _value + o._value;
	return r;
}

Fixed Fixed::operator-(const Fixed &o) const
{
	Fixed r;
	r._value = _value - o._value;
	return r;
}

Fixed Fixed::operator*(const Fixed &o) const
{
	Fixed r;
	r._value = (int)(((long long)_value * o._value) >> _bits);
	return r;
}

Fixed Fixed::operator/(const Fixed &o) const
{
	Fixed r;
	r._value = (int)(((long long)_value << _bits) / o._value);
	return r;
}

Fixed Fixed::operator++(int)
{
	Fixed tmp(*this);
	_value++;
	return tmp;
}

Fixed Fixed::operator--(int)
{
	Fixed tmp(*this);
	_value--;
	return tmp;
}

Fixed &Fixed::operator++() { _value++; return *this; }
Fixed &Fixed::operator--() { _value--; return *this; }

Fixed &Fixed::min(Fixed &a, Fixed &b) { return a < b ? a : b; }
const Fixed &Fixed::min(const Fixed &a, const Fixed &b) { return a < b ? a : b; }
Fixed &Fixed::max(Fixed &a, Fixed &b) { return a > b ? a : b; }
const Fixed &Fixed::max(const Fixed &a, const Fixed &b) { return a > b ? a : b; }

std::ostream &operator<<(std::ostream &os, const Fixed &f)
{
	os << f.toFloat();
	return os;
}
