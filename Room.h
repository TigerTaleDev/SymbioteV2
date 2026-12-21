#pragma once
#include <cstddef>
#include <memory>
#include <optional>
#include <string>
#include <vector>
#include "Item.h"

class Player;    // Forward declaration: avoids including Player.h here
enum class Form; // Forward declaration: valid in C++17 because enum class defaults to int

struct Exit {
    std::string direction;
    int targetRoomId;
    std::optional<Form> requiredForm = std::nullopt;
    std::string blockedMessage = "";
    std::string traverseMessage = "";
    bool isLocked = false;
    std::string requiredKeyId = "";
    std::string lockedMessage = "";
    std::string unlockMessage = "";
};

class Room {
private:
    int id;
    std::string name;
    std::string description;
    std::vector<std::unique_ptr<Item>> floorItems;
    std::vector<Exit> exits;

public:
    Room(int id, const std::string& name, const std::string& description);

    // Floor items
    bool addItem(std::unique_ptr<Item> item);
    std::unique_ptr<Item> takeItem(size_t index);
    size_t getItemCount() const;
    const Item* getItem(size_t index) const;

    // Exits and obstacles
    void addExit(const Exit& exit);
    const Exit* getExit(const std::string& direction) const;
    bool canPassExit(const std::string& direction, const Player& player) const;
    const Exit* unlockExit(const std::string& keyId);
    const std::vector<Exit>& getExits() const;

    // Read-only getters
    int getId() const;
    const std::string& getName() const;
    const std::string& getDescription() const;
};
