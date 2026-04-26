/*
 * GroceryItem.h
 * Class that represents a grocery item.
 *
 *  Date: 4-20-2026
 *  Author: Jeremy Boggs
 */

#pragma once
#include <string>

class GroceryItem
{
public:
	// Create an item of name with a quantity
	//@param name - name of the item
	//@param quantity - quantity of the item
	GroceryItem(std::string& name, int quantity);

	// Returns the item's name
	//@returns - std::string name
	std::string getName() const;

	// Returns the quantity
	//@returns - int quantity
	int getQuantity() const;

	// Increases the quantity of the item
	void addItem();

private:
	std::string name;
	int quantity;
};

