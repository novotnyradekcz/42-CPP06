/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rnovotny <rnovotny@student.42prague.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/02 21:13:26 by rnovotny          #+#    #+#             */
/*   Updated: 2026/03/02 21:48:03 by rnovotny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Base.hpp"
#include "A.hpp"
#include "B.hpp"
#include "C.hpp"
#include <iostream>
#include <cstdlib>
#include <ctime>

Base * generate(void)
{
	int random = rand() % 3;
	
	switch (random)
	{
		case 0:
			std::cout << "Generated type A" << std::endl;
			return new A();
		case 1:
			std::cout << "Generated type B" << std::endl;
			return new B();
		case 2:
			std::cout << "Generated type C" << std::endl;
			return new C();
		default:
			return NULL;
	}
}

void identify(Base* p)
{
	if (dynamic_cast<A*>(p))
		std::cout << "A" << std::endl;
	else if (dynamic_cast<B*>(p))
		std::cout << "B" << std::endl;
	else if (dynamic_cast<C*>(p))
		std::cout << "C" << std::endl;
	else
		std::cout << "Unknown type" << std::endl;
}

void identify(Base& p)
{
	try
	{
		(void)dynamic_cast<A&>(p);
		std::cout << "A" << std::endl;
		return;
	}
	catch (std::exception&) {}
	
	try
	{
		(void)dynamic_cast<B&>(p);
		std::cout << "B" << std::endl;
		return;
	}
	catch (std::exception&) {}
	
	try
	{
		(void)dynamic_cast<C&>(p);
		std::cout << "C" << std::endl;
		return;
	}
	catch (std::exception&) {}
	
	std::cout << "Unknown type" << std::endl;
}

int main(int argc, char *argv[])
{
	(void)argc;
	(void)argv;
	
	srand(time(NULL));
	
	std::cout << "=== Test 1: Generate and identify with pointer ===" << std::endl;
	Base* ptr1 = generate();
	std::cout << "Identify by pointer: ";
	identify(ptr1);
	std::cout << "Identify by reference: ";
	identify(*ptr1);
	delete ptr1;
	std::cout << std::endl;
	
	std::cout << "=== Test 2: Generate and identify with pointer ===" << std::endl;
	Base* ptr2 = generate();
	std::cout << "Identify by pointer: ";
	identify(ptr2);
	std::cout << "Identify by reference: ";
	identify(*ptr2);
	delete ptr2;
	std::cout << std::endl;
	
	std::cout << "=== Test 3: Generate and identify with pointer ===" << std::endl;
	Base* ptr3 = generate();
	std::cout << "Identify by pointer: ";
	identify(ptr3);
	std::cout << "Identify by reference: ";
	identify(*ptr3);
	delete ptr3;
	std::cout << std::endl;
	
	std::cout << "=== Test 4: Direct instantiation ===" << std::endl;
	A a;
	B b;
	C c;
	
	std::cout << "A by pointer: ";
	identify(&a);
	std::cout << "A by reference: ";
	identify(a);
	
	std::cout << "B by pointer: ";
	identify(&b);
	std::cout << "B by reference: ";
	identify(b);
	
	std::cout << "C by pointer: ";
	identify(&c);
	std::cout << "C by reference: ";
	identify(c);

	return 0;
}