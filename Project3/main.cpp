/*
 * main.cpp
 * Displays a menu to the user to prompt the user to
 * lookup an item and display its quantity or print all
 * the items plus quantity and optionally quantity as 
 * a histogram.
 *
 *  Date: 4-20-2026
 *  Author: Jeremy Boggs
 */

#include <iostream>
#include <map>
#include <fstream>

#include "GroceryItem.h"

// Display the menu to the user
void DisplayMenu()
{
	std::cout << "                    Corner Grocer" << std::endl;
	std::cout << "****************************************************" << std::endl;
	std::cout << "1 - Enter the item you are looking for" << std::endl;
	std::cout << "2 - Print all the items plus quantity" << std::endl;
	std::cout << "3 - Print all the items plus quantity as a histogram" << std::endl;
	std::cout << "4 - Exit program" << std::endl;
	std::cout << "****************************************************" << std::endl;
	std::cout << "Enter choice: ";
}

// Asks the user for an item name and displays the quantity if it exists
// I passed the GroceryItems map as a pointer so that I can access it in the function.
// This goes for the follow two functions below this one as well.
//@param items - the items map
void LookupName(std::map<std::string, GroceryItem*> *items)
{
	std::cout << std::endl; // Visual padding

	std::string name;
	std::cout << "Name: ";
	std::cin >> name;
	std::cout << std::endl;

	// [Note]: I didn't see anything about casings on the assignment so I made this
	// for quality of life. In a real world scenario, you probably do not want 
	// to do this as some items may have special casings on purpose.
	// Change the first letter to uppercase and the rest to lower. I do this
	// so that apples & Apples will work regardless of case.
	name[0] = std::toupper(name[0]);
	for (int i = 1; i < name.size(); i++)
	{
		name[i] = std::tolower(name[i]);
	}
	
	if (items->count(name) > 0) {
		std::cout << items->at(name)->getQuantity() << std::endl;
		std::cout << std::endl;
	}
}

// Displays all the items in the GroceryItem's map plus a numerical quantity
//@param items - the items map
void DisplayFrequency(std::map<std::string, GroceryItem*>* items)
{
	std::cout << std::endl; // Visual padding

	std::map<std::string, GroceryItem*>::iterator it;
	for (it = items->begin(); it != items->end(); it++)
	{
		std::cout << it->second->getName() << " " << it->second->getQuantity() << std::endl;
	}
}

// Displays all the items in the GroceryItem's map plus the quantity as a histogram
//@param items - the items map
void DisplayFrequencyWithHistogram(std::map<std::string, GroceryItem*>* items)
{
	std::cout << std::endl; // Visual padding

	std::map<std::string, GroceryItem*>::iterator it;
	for (it = items->begin(); it != items->end(); it++)
	{
		std::cout << it->second->getName() << " ";
		for (int i = 0; i < it->second->getQuantity(); ++i)
		{
			std::cout << "*";
		}
		std::cout << std::endl; // Visual padding
	}
}

int main()
{
	// Stores the grocery item's data
	// Using a map since we can lookup an item based on it's `key`, in this case
	// I use a string which is the item's name - and can lookup if this key exists or not
	// and create or update an item based on this lookup.
	std::map<std::string, GroceryItem*> items;
	std::map<std::string, GroceryItem*>::iterator it;
	std::string name;	// Temp store name from input

	std::ifstream inFS;
	std::ofstream outFS;

	char choice;
	bool running = true; // Exit program

	// Continue running the program until the user exists
	while (running)
	{
		std::cout << std::endl; // Visual padding
		DisplayMenu();
		std::cin >> choice;

		// The item data can change, so it is reloaded every run.
		// Since the items are pointers, they need to be deleted first
		// before clearing the items map - otherwise this will cause a memory leak
		for (it = items.begin(); it != items.end(); it++)
		{
			delete it->second;
		}
		items.clear();

		// Open file and validate it opened without errors
		inFS.open("inventory.txt");
		if (!inFS.is_open())
		{
			std::cout << "Cout not open file: inventory.txt" << std::endl;
			return 1;
		}

		// Read the file until the end.
		// Check if the item already exists in the items map, if so
		// update the quantity on it, if not, create a new GroceryItem
		// and add that to the items map
		while (!inFS.eof()) {
			inFS >> name;
			// Exists
			if (items.count(name) > 0) {
				items.at(name)->addItem();
			}
			// Doesn't exist
			else {
				items.emplace(name, new GroceryItem(name, 1));
			}
		}

		inFS.close();

		// Create a backup file and output the accumulated data in it
		outFS.open("frequency.dat");
		if (!outFS.is_open())
		{
			std::cout << "Cout not open file: frequency.data" << std::endl;
		}

		// Writes the data to the file in the format of `name <quantity>` aka `Apples 4`
		for (it = items.begin(); it != items.end(); it++)
		{
			outFS << it->second->getName() << " " << it->second->getQuantity() << std::endl;
		}
		outFS.close();

		
		switch (choice)
		{
			case '1':
			{
				LookupName(&items);
			} break;
			case '2':
			{
				DisplayFrequency(&items);
			} break;
			case '3':
			{
				DisplayFrequencyWithHistogram(&items);
			} break;
			case '4':
			{
				std::cout << "Exiting program..." << std::endl;
				running = false;
			} break;
			default:
			{
				// If input is not 1-4, then it is invalid
				std::cout << std::endl;
				std::cout << "Invalid choice. Try again." << std::endl;
			}
		}
	}


	return 0;
}