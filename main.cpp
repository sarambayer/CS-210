#include "GroceryTracker.h"
#include <iostream>
#include <sstream>
#include <string>

int main() {
    GroceryTracker tracker;
    // Load purchases and create the backup before displaying the menu.
    if (!tracker.LoadItems("CS210_Project_Three_Input_File.txt")) {
        std::cerr << "Error: Unable to read the grocery input file.\n";
        return 1;
    }
    if (!tracker.SaveBackup("frequency.dat")) {
        std::cerr << "Error: Unable to write frequency.dat.\n";
        return 1;
    }
    while (true) {
        std::cout << "\n=== CORNER GROCER TRACKER ===\n"
                  << "1. Search for an item\n"
                  << "2. Display all item frequencies\n"
                  << "3. Display purchase histogram\n"
                  << "4. Exit program\n"
                  << "Enter selection (1-4): ";
        std::string line;
        if (!std::getline(std::cin, line)) break;
        std::istringstream selection(line);
        int choice;
        char extra;
        // Reject nonnumeric input, extra characters, and out-of-range choices.
        if (!(selection >> choice) || (selection >> extra) || choice < 1 || choice > 4) {
            std::cout << "Invalid selection. Enter a number from 1 to 4.\n";
            continue;
        }
        switch (choice) {
        case 1: {
            std::cout << "Enter item name: ";
            if (!std::getline(std::cin, line)) return 0;
            std::istringstream search(line);
            std::string item;
            if (!(search >> item) || (search >> extra)) {
                std::cout << "Please enter one item name.\n";
            } else {
                std::cout << item << ": " << tracker.GetFrequency(item) << '\n';
            }
            break;
        }
        case 2: tracker.PrintFrequencies(); break;
        case 3: tracker.PrintHistogram(); break;
        case 4: std::cout << "Goodbye!\n"; return 0;
        }
    }
    return 0;
}
