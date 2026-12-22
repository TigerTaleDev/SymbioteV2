#include "Player.h"
#include <utility>

Player::Player(int startingMaxBiomass)
    : maxBiomass(startingMaxBiomass > 0 ? startingMaxBiomass : 1),
      biomass(maxBiomass),
      currentForm(Form::Human),
      maxInventorySlots(16) {}

bool Player::shiftForm(Form targetForm) {
    if (currentForm == targetForm) {
        return false; // Already in this form
    }
    currentForm = targetForm;
    return true;
}

bool Player::spendBiomass(int amount) {
    if (amount <= 0) {
        return false; // Ignore invalid costs
    }
    if (biomass - amount < 1) {
        return false; // Locked: spending cannot kill the player
    }
    biomass -= amount;
    return true;
}

void Player::takeDamage(int amount) {
    if (amount <= 0) return;

    biomass -= amount;
    if (biomass < 0) {
        biomass = 0;
    }
}

void Player::gainBiomass(int amount) {
    if (amount <= 0) return;

    biomass += amount;
    if (biomass > maxBiomass) {
        biomass = maxBiomass;
    }
}

void Player::increaseMaxBiomass(int amount) {
    if (amount <= 0) return;

    maxBiomass += amount; // Raise the permanent ceiling
    gainBiomass(amount);  // Immediately fill the newly added capacity (clamped at maxBiomass)
}

bool Player::addItem(std::unique_ptr<Item> item) {
    if (!item || inventory.size() >= maxInventorySlots) {
        return false;
    }
    inventory.push_back(std::move(item));
    return true;
}

bool Player::useItem(size_t index) {
    if (index >= inventory.size()) {
        return false;
    }

    bool used = inventory[index]->use(*this);
    if (used && inventory[index]->isConsumable()) {
        inventory.erase(inventory.begin() + index);
    }
    return used;
}

bool Player::removeItem(size_t index) {
    if (index >= inventory.size()) {
        return false;
    }
    inventory.erase(inventory.begin() + index);
    return true;
}

size_t Player::getInventoryCount() const { return inventory.size(); }
size_t Player::getMaxInventorySlots() const { return maxInventorySlots; }

const Item* Player::getItem(size_t index) const {
    if (index >= inventory.size()) {
        return nullptr;
    }
    return inventory[index].get();
}

int Player::getBiomass() const { return biomass; }
int Player::getMaxBiomass() const { return maxBiomass; }
Form Player::getForm() const { return currentForm; }

std::string Player::getFormName() const {
    return (currentForm == Form::Human) ? "Human" : "Liquid";
}

bool Player::isAlive() const { return biomass > 0; }
