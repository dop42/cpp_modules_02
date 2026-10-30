/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Fixed.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmouta-g <lmouta-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/14 14:28:27 by lmouta-g          #+#    #+#             */
/*   Updated: 2026/09/16 16:41:26 by lmouta-g         ###   ########.fr       */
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
	std::cout << "Default constructor called" << std::endl;
}

Fixed::Fixed(const Fixed &other) : _raw(0)
{
	std::cout << "Copy constructor called" << std::endl;
	*this = other;
}

Fixed	&Fixed::operator=(const Fixed &other)
{
	std::cout << "Copy assignment operator called" << std::endl;
	if (this != &other)
		_raw = other.getRawBits();
	return (*this);
}

Fixed::~Fixed(void)
{
	std::cout << "Destructor called" << std::endl;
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
	std::cout << "Int constructor called" << std::endl;
}

Fixed::Fixed(float const value)
	: _raw(checkedRaw(roundf(value * (1 << _fractionalBits))))
{
	std::cout << "Float constructor called" << std::endl;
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
