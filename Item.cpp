#include "Item.h"

Item::Item(const std::string& name, const std::string& description, bool isConsumable)
    : name(name), description(description), consumable(isConsumable) {}

const std::string& Item::getName() const { return name; }
const std::string& Item::getDescription() const { return description; }
bool Item::isConsumable() const { return consumable; }
