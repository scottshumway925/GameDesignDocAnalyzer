#include "GameDesignDoc.h"

using std::cout;
using std::endl;
using std::string;
using std::cin;

void GameDesignDoc::displayDocument() 
{
	cout << "\n === " << docName << " === \n" << endl;
	cout << " - Description - " << endl;
	cout << description << "\n" << endl;
	cout << " - Story - " << endl;
	cout << story << "\n" << endl;
	cout << " - Features - " << endl;
	displayFeatureList();
	cout << " - Characters - " << endl;
	displayCharacters();
	cout << " === === === === === === " << endl;
}

void GameDesignDoc::displayFeatureList() 
{
	cout << endl;
	for (std::string feature : featureList)
	{
		cout << " * " << feature << endl;
	}
	cout << endl;
}

void GameDesignDoc::addToFeaturesList() 
{
	string newFeature;
	cout << "Please enter the feature you would like to add: " << endl;
	getline(cin, newFeature);
	featureList.push_back(newFeature);
}

void GameDesignDoc::changeFeature()
{
	cout << "Here is a list of your features: " << endl;
	for (int i = 0; i < featureList.size(); i++)
	{
		cout << i << " --- " << featureList[i] << endl;
	}

	int userChoice;
	string editedFeature;

	cout << "Select the feature that you would like to edit: ";
	string input;
	getline(cin, input);
	userChoice = std::stoi(input);
	cout << "Please re-enter the feature: " << endl;
	getline(cin, editedFeature);

	featureList[userChoice] = editedFeature;
}

void GameDesignDoc::addStory()
{
	string newStory;
	cout << "Enter the overall story of this game: " << endl;
	getline(cin, newStory);
	story = newStory;
}

void GameDesignDoc::changeName() 
{
	string newDocName;
	cout << "What would you like to change the name to: ";
	getline(cin, newDocName);
	docName = newDocName;
}

void GameDesignDoc::changeDescription()
{
	string newDescription;
	cout << "Enter the games description: \n";
	getline(cin, newDescription);
	description = newDescription;
}

void GameDesignDoc::addCharacter() 
{
	string cName;
	string cArc;
	string cDescription;
	cout << "Enter the character name: ";
	getline(cin, cName);
	cout << "Enter the character description: ";
	getline(cin, cDescription);
	cout << "Enter the characters story arc: ";
	getline(cin, cArc);
	
	GameCharacter newCharacter = GameCharacter(cName, cArc, cDescription);
	characterList.push_back(newCharacter);
	cout << endl;
}

void GameDesignDoc::displayCharacters()
{
	for (GameCharacter character : characterList)
	{
		character.displayCharacter();
		cout << endl;
	}
}

void GameDesignDoc::docHandler() 
{
	cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	int editChoice = 1;

	while (editChoice != 0) 
	{

		cout << "\n Select what you would like to do with your document:" << endl;
		cout << "0. Back to main menu" << endl;
		cout << "1. Change / Create document name" << endl;
		cout << "2. Add a new feature" << endl;
		cout << "3. Edit existing feature" << endl;
		cout << "4. Add overall description" << endl;
		cout << "5. Add new character" << endl;
		cout << "6. Add story" << endl;
		cout << " > ";
		string input;
		getline(cin, input);
		editChoice = std::stoi(input);

		switch (editChoice)
		{
			case 0:
				break;
			case 1:
				changeName();
				break;
			case 2:
				addToFeaturesList();
				break;
			case 3:
				changeFeature();
				break;
			case 4:
				changeDescription();
				break;
			case 5:
				addCharacter();
				break;
			case 6:
				addStory();
				break;
			default:
				break;
		}
	}
}

void GameDesignDoc::saveAsJson()
{
	json j;
	j["docName"] = docName;
	j["description"] = description;
	j["story"] = story;
	j["featureList"] = featureList;

	j["characters"] = json::array();

	for (GameCharacter& c : characterList) 
	{
		json characterJson = 
		{
			{"name", c.getName()},
			{"arc", c.getStoryArc()},
			{"description", c.getDescription()}
		};
		j["characters"].push_back(characterJson);
	}

	std::ofstream fout("gameDesignDoc.json");
	if (fout.is_open()) {
		fout << j.dump(4);
	}

	fout.close();
}

void GameDesignDoc::saveAsText()
{
	std::ofstream fout("gameDesignDoc.txt");
	if (!fout.is_open())
		return;

	fout << " === " << docName << " === \n" << endl;
	fout << " - Description - " << endl;
	fout << description << "\n" << endl;
	fout << " - Story - " << endl;
	fout << story << "\n" << endl;
	fout << " - Features - " << endl;
	
	for (int i = 0; i < featureList.size(); i++)
	{
		fout << i << " --- " << featureList[i] << endl;
	}
	fout << endl;

	fout << " - Characters - " << endl << endl;
	
	for (GameCharacter character : characterList)
	{
		fout << "Name: " << character.getName() << endl;
		fout << "Description: " << character.getDescription() << endl;
		fout << "Story Implications: " << character.getStoryArc() << endl << endl;
	}

	fout << " === === === === === === ";

	fout.close();
}

void GameDesignDoc::loadFromJson()
{
	std::ifstream fout("gameDesignDoc.json");
	if (!fout.is_open()) 
		return;

	json j;
	fout >> j;

	docName = j["docName"].get<string>();
	description = j["description"].get<string>();
	story = j["story"].get<string>();
	featureList = j["featureList"].get<std::vector<string>>();

	characterList.clear();
	for (auto& c : j["characters"]) 
	{
		string cName = c["name"].get<string>();
		string cArc = c["arc"].get<string>();
		string cDescription = c["description"].get<string>();
		GameCharacter gc = GameCharacter(cName, cArc, cDescription);
		characterList.push_back(gc);
	}

	fout.close();
}