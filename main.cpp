/**
This program will analyze the Corner Grocer purchase records. It reads
CS210_Project_Three_Input_File.txt, automatically saves the item counts to
frequency.dat, and then shows a menu so the user can look up one item,
print all frequencies, print a histogram, or exit.
Author: Jack Jensen
Date: December 13, 2026
*/

#include "GroceryTracker.h"

#include <iostream>
#include <limits>
#include <string>

using namespace std;

/**
This method will display the menu options to the user.
Parameter - none
Return - nothing (void)
*/
void DisplayMenu() {
    cout << endl;
    cout << "========== Corner Grocer ==========" << endl;
    cout << "1. Look up an item's frequency" << endl;
    cout << "2. Print all item frequencies" << endl;
    cout << "3. Print item histogram" << endl;
    cout << "4. Exit" << endl;
    cout << "Enter your choice (1-4): ";
}

/**
This method will read a menu choice and validate it.
Parameter - none
Return menuChoice - Integer, a number from 1 to 4 (0 if input was invalid)
*/
int GetMenuChoice() {
    int menuChoice = 0;

    // If the user typed letters or symbols, clear the error and discard it
    if (!(cin >> menuChoice)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return 0;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (menuChoice < 1 || menuChoice > 4) {
        return 0;
    }
    return menuChoice;
}

/**
This is the main function. It loads the data, creates the backup file,
and runs the menu loop until the user chooses to exit.
Parameter - none
Return exitCode - Integer, 0 for success and 1 if the input file failed
*/
int main() {
    const string INPUT_FILE_NAME = "CS210_Project_Three_Input_File.txt";
    const string BACKUP_FILE_NAME = "frequency.dat";

    GroceryTracker groceryTracker;

    // Load the purchase records, and quit if the file is missing
    if (!groceryTracker.LoadItems(INPUT_FILE_NAME)) {
        cout << "Error: could not open " << INPUT_FILE_NAME << endl;
        return 1;
    }

    // The backup file is created automatically with no user input
    if (!groceryTracker.WriteBackupFile(BACKUP_FILE_NAME)) {
        cout << "Warning: could not create " << BACKUP_FILE_NAME << endl;
    }

    int menuChoice = 0;
    while (menuChoice != 4) {
        DisplayMenu();
        menuChoice = GetMenuChoice();

        if (menuChoice == 1) {
            // Option one: search for a single item
            string searchItem;
            cout << "Enter the item to look for: ";
            getline(cin, searchItem);
            cout << searchItem << " was purchased "
                 << groceryTracker.GetItemFrequency(searchItem)
                 << " time(s)." << endl;
        }
        else if (menuChoice == 2) {
            // Option two: numeric list of every item
            groceryTracker.PrintFrequencies();
        }
        else if (menuChoice == 3) {
            // Option three: text histogram of every item
            groceryTracker.PrintHistogram();
        }
        else if (menuChoice == 4) {
            cout << "Goodbye!" << endl;
        }
        else {
            // Input validation message for anything outside 1 to 4
            cout << "Invalid choice. Please enter a number from 1 to 4." << endl;
        }
    }

    return 0;
}
