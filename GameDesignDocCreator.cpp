#include <iostream>
#include "GameDesignDoc.h"
#include "GameAnalyzer.h"

using std::cout;
using std::cin;
using std::endl;

int main()
{
   GameDesignDoc document;
   string aiResponse;
   cout << "=== This is a game design document generator ===" << endl;
   cout << "You will be asked to include a couple of different game design document sections to the design document. Enter information until you've completed your work." << endl;

   int userChoice = 1;

   while (userChoice != 0) 
   {
      cout << "\nHere are your available actions:" << endl;
      cout << "0. Quit the program" << endl;
      cout << "1. Load a document in" << endl;
      cout << "2. Save current document to a file" << endl;
      cout << "3. View current document" << endl;
      cout << "4. Edit the current document" << endl;
      cout << "5. Get analysis on saved gdd" << endl;
      cout << "Please select what you would like to do: ";
      cin >> userChoice;

      switch (userChoice)
      {
      case 0:
         break;
      case 1:
         document.loadFromJson();
         break;
      case 2:
         document.saveAsJson();
         document.saveAsText();
         break;
      case 3:
         document.displayDocument();
         break;
      case 4:
         document.docHandler();
         break;
      case 5:
         GameAnalyzer ga;
         aiResponse = ga.getAnalysis("gameDesignDoc.txt");
         cout << "Here are some insights regarding your game: " << endl;
         cout << aiResponse << endl << endl;
         ga.saveAnalyzedFile("gameDesignDoc.txt", aiResponse);
         break;
      default:
         cout << "That was not a valid option, please select something else." << endl;
      }
   }
}