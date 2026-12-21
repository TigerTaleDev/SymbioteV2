#pragma once
#include <string>

class Player; // Forward declaration: avoids circular include with Player.h

class Item {
private:
    std::string name;
    std::string description;
    bool consumable;

public:
    Item(const std::string& name, const std::string& description, bool isConsumable);
    virtual ~Item() = default;

    // Pure virtual: every concrete item subclass must define its own behavior
    virtual bool use(Player& player) = 0;

    const std::string& getName() const;
    const std::string& getDescription() const;
    bool isConsumable() const;
};
