#include "Room.h"
#include "Player.h"
#include <utility>

Room::Room(int id, const std::string& name, const std::string& description)
    : id(id), name(name), description(description) {}

bool Room::addItem(std::unique_ptr<Item> item) {
    if (!item) {
        return false;
    }
    floorItems.push_back(std::move(item));
    return true;
}

std::unique_ptr<Item> Room::takeItem(size_t index) {
    if (index >= floorItems.size()) {
        return nullptr;
    }
    std::unique_ptr<Item> pickedUp = std::move(floorItems[index]);
    floorItems.erase(floorItems.begin() + index);
    return pickedUp;
}

size_t Room::getItemCount() const { return floorItems.size(); }

const Item* Room::getItem(size_t index) const {
    if (index >= floorItems.size()) {
        return nullptr;
    }
    return floorItems[index].get();
}

void Room::addExit(const Exit& exit) {
    exits.push_back(exit);
}

const Exit* Room::getExit(const std::string& direction) const {
    for (const auto& exit : exits) {
        if (exit.direction == direction) {
            return &exit;
        }
    }
    return nullptr;
}

bool Room::canPassExit(const std::string& direction, const Player& player) const {
    const Exit* exit = getExit(direction);
    if (!exit || exit->isLocked) {
        return false;
    }
    if (!exit->requiredForm.has_value()) {
        return true; // Open exit: any form can pass
    }
    return player.getForm() == exit->requiredForm.value();
}

const Exit* Room::unlockExit(const std::string& keyId) {
    if (keyId.empty()) {
        return nullptr;
    }
    for (auto& exit : exits) {
        if (exit.isLocked && exit.requiredKeyId == keyId) {
            exit.isLocked = false;
            return &exit;
        }
    }
    return nullptr;
}

const std::vector<Exit>& Room::getExits() const { return exits; }

int Room::getId() const { return id; }
const std::string& Room::getName() const { return name; }
const std::string& Room::getDescription() const { return description; }
