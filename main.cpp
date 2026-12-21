// Compile on Linux:
// g++ -std=c++17 -Wall -Wextra Player.cpp Item.cpp BiomassVial.cpp KeyItem.cpp Room.cpp World.cpp main.cpp -o symbiote

#include <algorithm>
#include <cctype>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

#include "Item.h"
#include "KeyItem.h"
#include "Player.h"
#include "Room.h"
#include "World.h"

namespace {

std::string toLower(std::string text) {
    for (char& c : text) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return text;
}

struct PrefixMatch {
    std::string resolved;
    std::vector<std::string> candidates;
};

// Matches a typed prefix against valid options if it is unique (or an exact match)
PrefixMatch resolvePrefix(const std::string& rawInput, const std::vector<std::string>& options) {
    std::string input = toLower(rawInput);
    PrefixMatch result;

    if (input.empty()) {
        return result;
    }

    for (const auto& opt : options) {
        std::string lowerOpt = toLower(opt);
        if (lowerOpt == input) {
            result.resolved = opt;
            result.candidates = {opt};
            return result;
        }
        if (lowerOpt.rfind(input, 0) == 0) {
            result.candidates.push_back(opt);
        }
    }

    if (result.candidates.size() == 1) {
        result.resolved = result.candidates[0];
    }
    return result;
}

void printAmbiguous(const std::string& input, const std::vector<std::string>& candidates) {
    std::cout << "Ambiguous input '" << input << "'. Did you mean: ";
    for (size_t i = 0; i < candidates.size(); ++i) {
        std::cout << candidates[i] << (i + 1 < candidates.size() ? ", " : "?\n");
    }
}

bool parseIndex(const std::string& text, size_t& outIndex) {
    if (text.empty() || text[0] == '-') {
        return false;
    }
    try {
        size_t pos = 0;
        unsigned long value = std::stoul(text, &pos);
        if (pos != text.size()) {
            return false;
        }
        outIndex = static_cast<size_t>(value);
        return true;
    } catch (...) {
        return false;
    }
}

void printHelp() {
    std::cout << "\n--- Commands (unique prefixes work, e.g. 'l', 'sh l', 'g n') ---\n"
              << "  look                 - Inspect the current room, items, and exits\n"
              << "  status               - Show Biomass, Form, and bag capacity\n"
              << "  shift <human|liquid> - Shift your symbiote form\n"
              << "  take <index>         - Pick up a floor item by its number\n"
              << "  inventory            - List items in your bag\n"
              << "  use <index>          - Use an item from your bag by its number\n"
              << "  go <direction>       - Move through an exit\n"
              << "  help                 - Show this command list\n"
              << "  quit                 - Exit the game\n";
}

void printStatus(const Player& player) {
    std::cout << "\n[STATUS] Biomass: " << player.getBiomass() << "/" << player.getMaxBiomass()
              << " | Form: " << player.getFormName()
              << " | Inventory: " << player.getInventoryCount() << "/" << player.getMaxInventorySlots()
              << "\n";
}

void printRoom(const Room& room) {
    std::cout << "\n=== " << room.getName() << " ===\n"
              << room.getDescription() << "\n";

    std::cout << "\nItems on the floor:\n";
    if (room.getItemCount() == 0) {
        std::cout << "  (none)\n";
    } else {
        for (size_t i = 0; i < room.getItemCount(); ++i) {
            const Item* item = room.getItem(i);
            std::cout << "  [" << i << "] " << item->getName()
                      << " - " << item->getDescription() << "\n";
        }
    }

    std::cout << "\nExits:\n";
    for (const auto& exit : room.getExits()) {
        std::cout << "  - " << exit.direction;
        if (exit.requiredForm.has_value()) {
            std::cout << " (" << (exit.requiredForm.value() == Form::Liquid ? "Liquid" : "Human") << " form)";
        }
        if (exit.isLocked) {
            std::cout << " [LOCKED]";
        }
        std::cout << "\n";
    }
}

void printInventory(const Player& player) {
    std::cout << "\n--- Inventory (" << player.getInventoryCount()
              << "/" << player.getMaxInventorySlots() << ") ---\n";
    if (player.getInventoryCount() == 0) {
        std::cout << "  (empty)\n";
        return;
    }
    for (size_t i = 0; i < player.getInventoryCount(); ++i) {
        const Item* item = player.getItem(i);
        std::cout << "  [" << i << "] " << item->getName()
                  << " - " << item->getDescription() << "\n";
    }
}

} // namespace

int main() {
    Player player(100);
    player.takeDamage(25); // Crash-landing impact: start at 75/100 Biomass

    World world;
    world.loadDemoWorld();
    int currentRoomId = world.getStartingRoomId();

    const std::vector<std::string> commands = {
        "look", "status", "shift", "take", "inventory", "use", "go", "help", "quit"
    };
    const std::vector<std::string> forms = {"human", "liquid"};

    std::cout << "========================================\n"
              << "             SYMBIOTE  v2               \n"
              << "========================================\n"
              << "Your pod tears through the industrial crust and slams to a halt.\n"
              << "The impact costs you 25 Biomass, but the alien nano-mesh knits you together.\n"
              << "Type 'help' for commands.\n";

    printStatus(player);
    if (const Room* startRoom = world.getRoom(currentRoomId)) {
        printRoom(*startRoom);
    }

    bool running = true;
    std::string line;

    while (running && player.isAlive()) {
        Room* currentRoom = world.getRoom(currentRoomId);
        if (!currentRoom) {
            std::cout << "Error: current room ID " << currentRoomId << " does not exist.\n";
            break;
        }

        std::cout << "\n> ";
        if (!std::getline(std::cin, line)) {
            break; // Clean exit on EOF
        }

        std::istringstream iss(line);
        std::string rawCmd;
        std::string arg;
        iss >> rawCmd >> arg;

        if (rawCmd.empty()) {
            continue;
        }

        PrefixMatch cmdMatch = resolvePrefix(rawCmd, commands);
        if (cmdMatch.resolved.empty()) {
            if (cmdMatch.candidates.size() > 1) {
                printAmbiguous(rawCmd, cmdMatch.candidates);
            } else {
                std::cout << "Unknown command '" << rawCmd << "'. Type 'help' for a list of commands.\n";
            }
            continue;
        }

        const std::string& cmd = cmdMatch.resolved;

        if (cmd == "look") {
            printRoom(*currentRoom);
        } else if (cmd == "status") {
            printStatus(player);
        } else if (cmd == "help") {
            printHelp();
        } else if (cmd == "inventory") {
            printInventory(player);
        } else if (cmd == "quit") {
            std::cout << "Exiting Symbiote. Stay intact.\n";
            running = false;
        } else if (cmd == "shift") {
            if (arg.empty()) {
                std::cout << "Shift into what? Try 'shift human' or 'shift liquid'.\n";
                continue;
            }
            PrefixMatch formMatch = resolvePrefix(arg, forms);
            if (formMatch.resolved.empty()) {
                if (formMatch.candidates.size() > 1) {
                    printAmbiguous(arg, formMatch.candidates);
                } else {
                    std::cout << "Unknown form '" << arg << "'. Valid forms: human, liquid.\n";
                }
                continue;
            }
            Form target = (formMatch.resolved == "liquid") ? Form::Liquid : Form::Human;
            if (player.shiftForm(target)) {
                std::cout << "Your biomass ripples and reforms into " << player.getFormName() << " form.\n";
            } else {
                std::cout << "You are already in " << player.getFormName() << " form.\n";
            }
        } else if (cmd == "take") {
            size_t index = 0;
            if (!parseIndex(arg, index)) {
                std::cout << "Usage: take <item number> (e.g. 'take 0').\n";
                continue;
            }
            std::unique_ptr<Item> pickedUp = currentRoom->takeItem(index);
            if (!pickedUp) {
                std::cout << "No item at index " << index << " on the floor.\n";
                continue;
            }
            std::string itemName = pickedUp->getName();
            if (player.addItem(std::move(pickedUp))) {
                std::cout << "Picked up: " << itemName << ".\n";
            } else {
                currentRoom->addItem(std::move(pickedUp));
                std::cout << "Your inventory is full (" << player.getMaxInventorySlots()
                          << " slots). You leave the " << itemName << " on the floor.\n";
            }
        } else if (cmd == "use") {
            size_t index = 0;
            if (!parseIndex(arg, index)) {
                std::cout << "Usage: use <inventory number> (e.g. 'use 0').\n";
                continue;
            }
            const Item* targetItem = player.getItem(index);
            if (!targetItem) {
                std::cout << "No item at inventory slot " << index << ".\n";
                continue;
            }
            std::string itemName = targetItem->getName();

            // Check if the item is a KeyItem (acts on a locked exit in the current room)
            if (const KeyItem* keyItem = dynamic_cast<const KeyItem*>(targetItem)) {
                bool consumable = keyItem->isConsumable();
                const Exit* unlocked = currentRoom->unlockExit(keyItem->getKeyId());
                if (unlocked) {
                    if (!unlocked->unlockMessage.empty()) {
                        std::cout << unlocked->unlockMessage << "\n";
                    } else {
                        std::cout << "Unlocked the " << unlocked->direction << " exit with " << itemName << ".\n";
                    }
                    if (consumable) {
                        player.removeItem(index);
                        std::cout << "(" << itemName << " remains slotted in place.)\n";
                    }
                } else {
                    std::cout << "There is nothing here that accepts " << itemName << ".\n";
                }
            } else if (player.useItem(index)) {
                std::cout << "Used " << itemName << ". Biomass is now "
                          << player.getBiomass() << "/" << player.getMaxBiomass() << ".\n";
            } else {
                std::cout << "Could not use " << itemName
                          << " right now (already at full Biomass?).\n";
            }
        } else if (cmd == "go") {
            if (arg.empty()) {
                std::cout << "Go where? Type 'look' to see available exits.\n";
                continue;
            }
            std::vector<std::string> exitNames;
            for (const auto& exit : currentRoom->getExits()) {
                exitNames.push_back(exit.direction);
            }
            PrefixMatch exitMatch = resolvePrefix(arg, exitNames);
            if (exitMatch.resolved.empty()) {
                if (exitMatch.candidates.size() > 1) {
                    printAmbiguous(arg, exitMatch.candidates);
                } else {
                    std::cout << "There is no exit '" << arg << "' here.\n";
                }
                continue;
            }
            const Exit* exit = currentRoom->getExit(exitMatch.resolved);
            if (currentRoom->canPassExit(exitMatch.resolved, player)) {
                if (!world.hasRoom(exit->targetRoomId)) {
                    std::cout << "That passage leads nowhere yet.\n";
                    continue;
                }
                currentRoomId = exit->targetRoomId;
                if (!exit->traverseMessage.empty()) {
                    std::cout << exit->traverseMessage << "\n";
                } else if (player.getForm() == Form::Liquid) {
                    std::cout << "Your liquid form flows thickly " << exit->direction << "...\n";
                } else {
                    std::cout << "You move " << exit->direction << "...\n";
                }
                printRoom(*world.getRoom(currentRoomId));
            } else if (exit->isLocked) {
                std::cout << exit->lockedMessage << "\n";
            } else {
                std::cout << exit->blockedMessage << "\n";
            }
        }
    }

    if (!player.isAlive()) {
        std::cout << "\nYour biomass collapses to zero. You have perished.\n";
    }

    return 0;
}
