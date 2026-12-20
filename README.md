# CS 210 Project Three: Corner Grocer Item Tracker

Author: Jack Jensen  
Instructor: Professor Noss  
Course: CS-210  
Assignment: Project Three  
Date: December 20, 2026

---

## Files in This Project

- CS210_ProjectThree_Documentation_JackJensen.pdf: project documentation with output screenshots
- GroceryTracker.h: class declaration
- GroceryTracker.cpp: class implementation
- main.cpp: menu and program flow
- CS210_Project_Three_Input_File.txt: purchase records
---

## Project Summary

Question: Summarize the project and what problem it was solving.

This project is a C++ program for the Corner Grocer that reads a daily purchase file, counts how many times each item was bought, and lets the user look at those counts through a menu. The store had a plain text list with one item per line and no quick way to see which produce sold the most. My program loads CS210_Project_Three_Input_File.txt, automatically writes the counts to frequency.dat as a backup, and then offers a menu to look up one item, print every item with its count, print a histogram of asterisks, or exit. I used one class, GroceryTracker, split into GroceryTracker.h and GroceryTracker.cpp, and main.cpp holds the menu. The counts are stored in a private std::map so each item is a unique key with its count, and the items stay in alphabetical order without extra sorting.

## Strengths

Question: What did you do particularly well?

I think I did a few things well. The map is private, so the only way to change the data is through the public methods, which keeps main.cpp from accidentally breaking the counts. I used a private NormalizeName helper so searching for "broccoli", "BROCCOLI", or "Broccoli" all return the same result, and it also strips stray carriage returns from the end of each line, which mattered because the input file uses Windows line endings. I also used find instead of the bracket operator when searching, so a lookup of an item that is not in the file returns 0 without adding a new key to the map. Input validation was another strength. If the user types letters or a number outside 1 to 4, the program clears the error state, discards the bad input, and shows a message instead of crashing or looping forever.

## Areas for Improvement

Question: Where could you enhance your code? How would these improvements make your code more efficient, secure, and so on?

There are places where I could improve the code. Right now the file names are hard coded constants in main.cpp, so a better version would let the user pass them in as command line arguments or read them from a config file, which would make it more adaptable. I could use std::unordered_map if I only needed fast lookups, since it averages constant time instead of logarithmic time, but I kept std::map because the sorted output is needed for the reports. For security and reliability, I could check the item lengths and the file size when loading so a corrupted or oversized file cannot use too much memory, and I could check that the backup file was written completely instead of only checking that it opened. The histogram could also be scaled for very large counts so the lines do not get too long. Finally, the lookup in option one prints the text the user typed, and I could print the normalized name so the output looks consistent.

## Challenges and Support Network

Question: Which pieces of the code did you find most challenging to write, and how did you overcome this? What tools or resources are you adding to your support network?

The most challenging part was handling input correctly. Mixing cin >> for the menu number with getline for the item name caused the newline from the number to be read as an empty search at first. I fixed it by calling cin.ignore after reading the menu choice so the buffer is clean before the next getline. The carriage returns in the input file were also tricky, because items looked identical when printed but did not match when searched. I figured that out by printing the string lengths while debugging and then trimming whitespace in NormalizeName. To get through these problems I relied on the course materials, the cppreference website for the map and string methods, and stepping through the code in the Visual Studio debugger. I am adding cppreference and the debugger to my support network, along with testing small cases on purpose, like an empty line or a misspelled item, before trusting the program.

## Transferable Skills

Question: What skills from this project will be particularly transferable to other projects or course work?

Several skills from this project will transfer to other work. Splitting a program into a header, an implementation file, and a main file is something I will use in any larger C++ project. I also learned how to choose a data structure based on what the problem needs, how to validate user input safely, and how to read and write files with error checks, which will come up again in database and security courses where bad input has to be handled carefully. Writing tests for edge cases, like different capitalization and missing items, is a habit I plan to keep.

## Maintainability and Readability

Question: How did you make this program maintainable, readable, and adaptable?

To make the program maintainable, readable, and adaptable, I put a header comment at the top of every file and a comment block above every method that lists the parameters and return value. I used descriptive names like itemFrequencies, GetItemFrequency, and WriteBackupFile instead of short names, and I kept each method focused on one job so a change to the output format only touches one function. Encapsulation helps too, since the data is private and the interface is small, so I could change the map to another container later without changing main.cpp. The file names are kept as named constants instead of being repeated through the code, and the menu logic is separated into DisplayMenu and GetMenuChoice so the main function stays short and easy to follow.
