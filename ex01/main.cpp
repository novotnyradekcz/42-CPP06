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

#include "Serializer.hpp"
#include <iostream>

int main(int argc, char *argv[])
{
	(void)argc;
	(void)argv;

	// Create a Data object
	Data original;
	original.id = 42;
	original.name = "Test Data";
	original.value = 3.14159;

	std::cout << "Original Data:" << std::endl;
	std::cout << "  Address: " << &original << std::endl;
	std::cout << "  ID: " << original.id << std::endl;
	std::cout << "  Name: " << original.name << std::endl;
	std::cout << "  Value: " << original.value << std::endl;
	std::cout << std::endl;

	// Serialize
	uintptr_t raw = Serializer::serialize(&original);
	std::cout << "Serialized: " << raw << std::endl;
	std::cout << std::endl;

	// Deserialize
	Data* deserialized = Serializer::deserialize(raw);
	std::cout << "Deserialized Data:" << std::endl;
	std::cout << "  Address: " << deserialized << std::endl;
	std::cout << "  ID: " << deserialized->id << std::endl;
	std::cout << "  Name: " << deserialized->name << std::endl;
	std::cout << "  Value: " << deserialized->value << std::endl;
	std::cout << std::endl;

	// Verify pointers are equal
	if (deserialized == &original)
		std::cout << "Success: Pointers match!" << std::endl;
	else
		std::cout << "Error: Pointers don't match!" << std::endl;

	return 0;
}