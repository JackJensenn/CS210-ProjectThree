/**
This file defines the GroceryTracker class methods. It counts purchases
from the input file in a map and supports searching, printing, drawing a
histogram, and saving the counts to a backup file.
Author: Jack Jensen
Date: December 13, 2026
*/

#include "GroceryTracker.h"

#include <cctype>
#include <fstream>
#include <iostream>

using namespace std;

/**
This method will format a name so searches ignore letter case.
Parameter rawName - String, the name exactly as read or typed
Return formattedName - String, first letter upper, the rest lower
*/
string GroceryTracker::NormalizeName(const string& rawName) const {
    string formattedName = rawName;

    // Remove stray carriage returns or spaces from the end of the name
    while (!formattedName.empty() &&
           isspace(static_cast<unsigned char>(formattedName.back()))) {
        formattedName.pop_back();
    }

    // Lowercase everything, then capitalize the first letter
    for (size_t i = 0; i < formattedName.size(); ++i) {
        formattedName[i] = static_cast<char>(
            tolower(static_cast<unsigned char>(formattedName[i])));
    }
    if (!formattedName.empty()) {
        formattedName[0] = static_cast<char>(
            toupper(static_cast<unsigned char>(formattedName[0])));
    }

    return formattedName;
}

/**
This method will load every item from the input file and count it.
Parameter inputFileName - String, name of the purchase record file
Return success - Boolean, true if the file opened and was read
*/
bool GroceryTracker::LoadItems(const string& inputFileName) {
    ifstream inputFile(inputFileName);

    // Stop early if the file could not be opened
    if (!inputFile.is_open()) {
        return false;
    }

    // Read one item per line and add one to its count in the map
    string itemName;
    while (getline(inputFile, itemName)) {
        itemName = NormalizeName(itemName);
        if (!itemName.empty()) {
            ++itemFrequencies[itemName];
        }
    }

    inputFile.close();
    return true;
}

/**
This method will look up how many times one item was purchased.
Parameter itemName - String, the item the user is searching for
Return frequency - Integer, the purchase count (0 if not found)
*/
int GroceryTracker::GetItemFrequency(const string& itemName) const {
    // find avoids adding a new key the way operator[] would
    map<string, int>::const_iterator foundItem =
        itemFrequencies.find(NormalizeName(itemName));

    if (foundItem == itemFrequencies.end()) {
        return 0;
    }
    return foundItem->second;
}

/**
This method will print every item with its purchase count.
Parameter - none
Return - nothing (void)
*/
void GroceryTracker::PrintFrequencies() const {
    for (map<string, int>::const_iterator currentItem = itemFrequencies.begin();
         currentItem != itemFrequencies.end(); ++currentItem) {
        cout << currentItem->first << " " << currentItem->second << endl;
    }
}

/**
This method will print every item with one asterisk per purchase.
Parameter - none
Return - nothing (void)
*/
void GroceryTracker::PrintHistogram() const {
    for (map<string, int>::const_iterator currentItem = itemFrequencies.begin();
         currentItem != itemFrequencies.end(); ++currentItem) {
        cout << currentItem->first << " "
             << string(currentItem->second, '*') << endl;
    }
}

/**
This method will write every item and its count to a backup file.
Parameter backupFileName - String, name of the file to create
Return success - Boolean, true if the file was written
*/
bool GroceryTracker::WriteBackupFile(const string& backupFileName) const {
    ofstream backupFile(backupFileName);

    // Stop early if the backup file could not be created
    if (!backupFile.is_open()) {
        return false;
    }

    for (map<string, int>::const_iterator currentItem = itemFrequencies.begin();
         currentItem != itemFrequencies.end(); ++currentItem) {
        backupFile << currentItem->first << " " << currentItem->second << endl;
    }

    backupFile.close();
    return true;
}
