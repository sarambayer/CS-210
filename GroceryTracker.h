#ifndef GROCERY_TRACKER_H
#define GROCERY_TRACKER_H
#include <map>
#include <string>

class GroceryTracker {
public:
    bool LoadItems(const std::string& filename);
    bool SaveBackup(const std::string& filename) const;
    int GetFrequency(const std::string& item) const;
    void PrintFrequencies() const;
    void PrintHistogram() const;
private:
    std::map<std::string, int> itemFrequencies;
};
#endif
