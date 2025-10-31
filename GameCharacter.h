#pragma once
#include <iostream>
#include <string>

using std::string;
using std::cout;
using std::cin;
using std::endl;

class GameCharacter
{
	public:
		GameCharacter(string setName, string setArc, string setDescription) : name(setName), storyArc(setArc), description(setDescription) { }
		void displayCharacter();

		// Getters
		string getName() { return name; }
		string getStoryArc() { return storyArc; }
		string getDescription() { return description; }

	private:
		string name;
		string storyArc;
		string description;
};