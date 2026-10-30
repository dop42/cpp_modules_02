/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Fixed.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmouta-g <lmouta-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/20 15:39:27 by lmouta-g          #+#    #+#             */
/*   Updated: 2026/09/22 17:41:33 by lmouta-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/Fixed.hpp"
#include <iostream>
#include <cmath>
#include <limits>
#include <stdexcept>

/* Reject values outside the raw integer range before converting them */
static int	checkedRaw(double value)
{
	if (!(value >= std::numeric_limits<int>::min()
		&& value <= std::numeric_limits<int>::max()))
		throw std::overflow_error("Fixed: value out of range");
	return (static_cast<int>(value));
}

Fixed::Fixed(void) : _raw(0)
{
}

Fixed::Fixed(const Fixed &other) : _raw(0)
{
	*this = other;
}

Fixed	&Fixed::operator=(const Fixed &other)
{
	if (this != &other)
		_raw = other.getRawBits();
	return (*this);
}

Fixed::~Fixed(void)
{
}

int	Fixed::getRawBits(void) const
{
	return (_raw);
}

void	Fixed::setRawBits(int const raw)
{
	_raw = raw;
}

Fixed::Fixed(int const value)
	: _raw(checkedRaw(static_cast<double>(value) * (1 << _fractionalBits)))
{
}

Fixed::Fixed(float const value)
	: _raw(checkedRaw(roundf(value * (1 << _fractionalBits))))
{
}

float	Fixed::toFloat(void) const
{
	return (static_cast<float>(_raw) / (1 << _fractionalBits));
}

int	Fixed::toInt(void) const
{
	return (_raw / (1 << _fractionalBits));
}

std::ostream	&operator<<(std::ostream &out, const Fixed &value)
{
	out << value.toFloat();
	return (out);
}

bool	Fixed::operator>(const Fixed &other) const
{
	return (_raw > other._raw);
}

bool	Fixed::operator<(const Fixed &other) const
{
	return (_raw < other._raw);
}

bool	Fixed::operator>=(const Fixed &other) const
{
	return (_raw >= other._raw);
}

bool	Fixed::operator<=(const Fixed &other) const
{
	return (_raw <= other._raw);
}

bool	Fixed::operator==(const Fixed &other) const
{
	return (_raw == other._raw);
}

bool	Fixed::operator!=(const Fixed &other) const
{
	return (_raw != other._raw);
}

Fixed	Fixed::operator+(const Fixed &other) const
{
	double	raw = static_cast<double>(_raw) + other._raw;
	Fixed	result;

	result.setRawBits(checkedRaw(raw));
	return (result);
}

Fixed	Fixed::operator-(const Fixed &other) const
{
	double	raw = static_cast<double>(_raw) - other._raw;
	Fixed	result;

	result.setRawBits(checkedRaw(raw));
	return (result);
}

Fixed	Fixed::operator*(const Fixed &other) const
{
	double	raw = static_cast<double>(_raw) * other._raw / (1 << _fractionalBits);
	/* Round without converting a value outside the integer range */
	int	integer = checkedRaw(raw);
	if (raw - integer >= 0.5)
		integer = checkedRaw(static_cast<double>(integer) + 1);
	else if (raw - integer <= -0.5)
		integer = checkedRaw(static_cast<double>(integer) - 1);
	raw = integer;
	Fixed	result;

	result.setRawBits(checkedRaw(raw));
	return (result);
}

Fixed	Fixed::operator/(const Fixed &other) const
{
	if (other._raw == 0)
		throw std::domain_error("Fixed: division by zero");
	double	raw = static_cast<double>(_raw) * (1 << _fractionalBits) / other._raw;
	/* Round without converting a value outside the integer range */
	int	integer = checkedRaw(raw);
	if (raw - integer >= 0.5)
		integer = checkedRaw(static_cast<double>(integer) + 1);
	else if (raw - integer <= -0.5)
		integer = checkedRaw(static_cast<double>(integer) - 1);
	raw = integer;
	Fixed	result;

	result.setRawBits(checkedRaw(raw));
	return (result);
}

Fixed	&Fixed::operator++(void)
{
	_raw = checkedRaw(static_cast<double>(_raw) + 1);
	return (*this);
}

Fixed	Fixed::operator++(int)
{
	Fixed	previous(*this);

	++(*this);
	return (previous);
}

Fixed	&Fixed::operator--(void)
{
	_raw = checkedRaw(static_cast<double>(_raw) - 1);
	return (*this);
}

Fixed	Fixed::operator--(int)
{
	Fixed	previous(*this);

	--(*this);
	return (previous);
}

Fixed	&Fixed::min(Fixed &a, Fixed &b)
{
	return (a <= b ? a : b);
}

const Fixed	&Fixed::min(const Fixed &a, const Fixed &b)
{
	return (a <= b ? a : b);
}

Fixed	&Fixed::max(Fixed &a, Fixed &b)
{
	return (a >= b ? a : b);
}

const Fixed	&Fixed::max(const Fixed &a, const Fixed &b)
{
	return (a >= b ? a : b);
}
