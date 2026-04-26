#include "GroceryItem.h"

GroceryItem::GroceryItem(std::string& name, int quantity)
{
	this->name = name;
	this->quantity = quantity;
}

std::string GroceryItem::getName() const
{
	return this->name;
}
int GroceryItem::getQuantity() const
{
	return this->quantity;
}

void GroceryItem::addItem()
{
	this->quantity++;
}