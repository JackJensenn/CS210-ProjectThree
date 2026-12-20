/**
This file declares the GroceryTracker class, which reads the Corner Grocer
purchase records, counts how many times each item was bought, and provides
the lookup, list, histogram, and backup file features the menu needs.
Author: Jack Jensen
Date: December 13, 2026
*/

#ifndef GROCERY_TRACKER_H
#define GROCERY_TRACKER_H

#include <map>
#include <string>

/**
This class stores the purchase frequency of every grocery item and
provides the operations the menu uses to report on those frequencies.
*/
class GroceryTracker {
public:
    /**
    This method will load every item from the input file and count it.
    Parameter inputFileName - String, name of the purchase record file
    Return success - Boolean, true if the file opened and was read
    */
    bool LoadItems(const std::string& inputFileName);

    /**
    This method will look up how many times one item was purchased.
    Parameter itemName - String, the item the user is searching for
    Return frequency - Integer, the purchase count (0 if not found)
    */
    int GetItemFrequency(const std::string& itemName) const;

    /**
    This method will print every item with its purchase count.
    Parameter - none
    Return - nothing (void)
    */
    void PrintFrequencies() const;

    /**
    This method will print every item with one asterisk per purchase.
    Parameter - none
    Return - nothing (void)
    */
    void PrintHistogram() const;

    /**
    This method will write every item and its count to a backup file.
    Parameter backupFileName - String, name of the file to create
    Return success - Boolean, true if the file was written
    */
    bool WriteBackupFile(const std::string& backupFileName) const;

private:
    // Maps each item name to the number of times it was purchased
    std::map<std::string, int> itemFrequencies;

    /**
    This method will format a name so searches ignore letter case.
    Parameter rawName - String, the name exactly as read or typed
    Return formattedName - String, first letter upper, the rest lower
    */
    std::string NormalizeName(const std::string& rawName) const;
};

#endif
