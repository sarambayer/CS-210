#include "GroceryTracker.h"
#include <fstream>
#include <iostream>
#include <iomanip>
#include <cctype>

// Normalize words so searches are not case-sensitive.
static std::string Normalize(std::string item) {
    for (char& letter : item) {
        letter = static_cast<char>(std::tolower(static_cast<unsigned char>(letter)));
    }
    if (!item.empty()) {
        item[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(item[0])));
    }
    return item;
}

bool GroceryTracker::LoadItems(const std::string& filename) {
    std::ifstream input(filename);
    if (!input) return false;
    itemFrequencies.clear();
    std::string item;
    // Each occurrence increments the corresponding map entry.
    while (input >> item) {
        ++itemFrequencies[Normalize(item)];
    }
    return input.eof() && !input.bad();
}

bool GroceryTracker::SaveBackup(const std::string& filename) const {
    std::ofstream output(filename);
    if (!output) return false;
    for (const auto& entry : itemFrequencies) {
        output << entry.first << ' ' << entry.second << '\n';
    }
    output.close();
    return !output.fail();
}

int GroceryTracker::GetFrequency(const std::string& item) const {
    // find avoids inserting items that were never purchased.
    auto entry = itemFrequencies.find(Normalize(item));
    return entry == itemFrequencies.end() ? 0 : entry->second;
}

void GroceryTracker::PrintFrequencies() const {
    std::cout << "\nItem frequencies\n";
    for (const auto& entry : itemFrequencies) {
        std::cout << std::left << std::setw(15) << entry.first << entry.second << '\n';
    }
}

void GroceryTracker::PrintHistogram() const {
    std::cout << "\nPurchase histogram\n";
    for (const auto& entry : itemFrequencies) {
        std::cout << std::left << std::setw(15) << entry.first
                  << std::string(entry.second, '*') << '\n';
    }
}
