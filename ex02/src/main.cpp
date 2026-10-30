/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmouta-g <lmouta-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/22 18:56:40 by lmouta-g          #+#    #+#             */
/*   Updated: 2026/09/24 18:04:52 by lmouta-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/Fixed.hpp"
#include <cassert>
#include <iostream>

int	main(void)
{
	Fixed		a;
	Fixed const	b(Fixed(5.05f) * Fixed(2));

	std::cout << a << std::endl;
	std::cout << ++a << std::endl;
	std::cout << a << std::endl;
	std::cout << a++ << std::endl;
	std::cout << a << std::endl;
	std::cout << b << std::endl;
	std::cout << Fixed::max(a, b) << std::endl;
	Fixed	x(2);
	Fixed	y(3);
	assert(x < y && y > x && x <= y && y >= x);
	assert(x == Fixed(2) && x != y && x <= x && x >= x);
	assert((x + y) == Fixed(5));
	assert((x - y) == Fixed(-1));
	assert((x * y) == Fixed(6));
	assert((y / x) == Fixed(1.5f));
	assert(&Fixed::min(x, y) == &x && &Fixed::max(x, y) == &y);
	const Fixed	cx(2);
	const Fixed	cy(3);
	assert(&Fixed::min(cx, cy) == &cx && &Fixed::max(cx, cy) == &cy);
	Fixed	step;
	assert((step--).getRawBits() == 0);
	assert(step.getRawBits() == -1);
	assert((--step).getRawBits() == -2);
	assert((++step).getRawBits() == -1);
	assert((step++).getRawBits() == -1 && step.getRawBits() == 0);
	return (0);
}
