#pragma once
#include <string>
#include <vector>
#include <iostream>
#include <limits>
#include <fstream>
#include "json.hpp"
#include "GameCharacter.h"

using std::string;
using nlohmann::json;

class GameDesignDoc
{
	public: 
		// The display functions
		void displayDocument();
		void displayFeatureList();
		void displayCharacters();

		// Feature list functions
		void addToFeaturesList();
		void changeFeature();

		// Name functions
		void changeName();

		// Description functions
		void changeDescription();
		
		// Character functions
		void addCharacter();

		// Story functions
		void addStory();

		// Handle editing the doc
		void docHandler();

		// Saving and loading the file
		void saveAsJson();
		void saveAsText();
		void loadFromJson();

   private:
		string docName;
		std::vector<string> featureList;
		string description;
		string characters;
		string story;
		std::vector<GameCharacter> characterList;
};