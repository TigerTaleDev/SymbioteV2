#pragma once
#include <cstddef>
#include <memory>
#include <string>
#include <vector>
#include "Item.h"

enum class Form {
    Human,
    Liquid
};

class Player {
private:
    int maxBiomass; // Declared before biomass so initialization order is safe
    int biomass;
    Form currentForm;
    size_t maxInventorySlots;
    std::vector<std::unique_ptr<Item>> inventory;

public:
    // Constructor: starts the player at full biomass in Human form with 16 slots
    explicit Player(int startingMaxBiomass = 100);

    // Form control (free to shift; returns false if already in that form)
    bool shiftForm(Form targetForm);

    // Biomass economy
    bool spendBiomass(int amount); // Returns false if it would leave < 1 biomass
    void takeDamage(int amount);   // Clamps at 0
    void gainBiomass(int amount);  // Clamps at maxBiomass
    void increaseMaxBiomass(int amount); // Permanently raises maxBiomass and heals by the added amount

    // Inventory management
    bool addItem(std::unique_ptr<Item> item);
    bool useItem(size_t index);
    bool removeItem(size_t index);
    size_t getInventoryCount() const;
    size_t getMaxInventorySlots() const;
    const Item* getItem(size_t index) const;

    // Read-only getters
    int getBiomass() const;
    int getMaxBiomass() const;
    Form getForm() const;
    std::string getFormName() const;
    bool isAlive() const;
};
