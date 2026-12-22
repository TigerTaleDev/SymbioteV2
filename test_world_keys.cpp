// Compile & run in GitHub Codespaces:
// g++ -std=c++17 -Wall -Wextra Player.cpp Item.cpp BiomassVial.cpp KeyItem.cpp Room.cpp World.cpp test_world_keys.cpp -o test_world_keys
// ./test_world_keys

#include <iostream>
#include <memory>
#include <string>

#include "BiomassVial.h"
#include "Item.h"
#include "KeyItem.h"
#include "MutagenX9.h"
#include "Player.h"
#include "Room.h"
#include "World.h"

namespace {

int passed = 0;
int failed = 0;

void check(bool condition, const std::string& testName) {
    if (condition) {
        std::cout << "[PASS] " << testName << "\n";
        ++passed;
    } else {
        std::cout << "[FAIL] " << testName << "\n";
        ++failed;
    }
}

} // namespace

int main() {
    std::cout << "=== Step 5A: World & KeyItem Test Harness ===\n\n";

    // 1. KeyItem properties (consumable fuse vs. reusable keycard)
    {
        Player player(100);
        KeyItem fuse("Bulkhead Fuse", "Industrial fuse.", "bulkhead_fuse", true);
        KeyItem card("Security Keycard", "Reusable keycard.", "sec_card", false);

        check(fuse.getName() == "Bulkhead Fuse", "Consumable KeyItem stores name");
        check(fuse.getKeyId() == "bulkhead_fuse", "Consumable KeyItem stores keyId");
        check(fuse.isConsumable() == true, "Consumable KeyItem isConsumable() == true");
        check(fuse.use(player) == false, "KeyItem::use(Player&) returns false");

        check(card.getKeyId() == "sec_card", "Reusable KeyItem stores keyId");
        check(card.isConsumable() == false, "Reusable KeyItem isConsumable() == false");
    }

    // 2. Player::removeItem() bounds and removal
    {
        Player player(100);
        check(player.removeItem(0) == false, "removeItem(0) on empty bag returns false");

        player.addItem(std::make_unique<KeyItem>("Fuse", "Desc", "fuse_1", true));
        player.addItem(std::make_unique<KeyItem>("Card", "Desc", "card_1", false));
        check(player.getInventoryCount() == 2, "Inventory has 2 items before removeItem");

        check(player.removeItem(2) == false, "removeItem(out-of-bounds) returns false");
        check(player.removeItem(0) == true, "removeItem(0) removes first item");
        check(player.getInventoryCount() == 1, "Inventory count drops to 1");
        check(player.getItem(0)->getName() == "Card", "Remaining item shifts cleanly to index 0");
    }

    // 3. Room::unlockExit() and locked + form-gated exit behavior
    {
        Player player(100); // Starts in Form::Human
        Room room(10, "Test Airlock", "A sealed test chamber.");
        room.addExit({
            "east",
            11,
            Form::Human,
            "Needs human hands.",
            "You wrench it open.",
            true,
            "bulkhead_fuse",
            "Fuse panel is empty.",
            "Power surges into the airlock!"
        });

        check(room.canPassExit("east", player) == false, "Locked exit blocks passage even in required form");
        check(room.unlockExit("") == nullptr, "unlockExit(\"\") returns nullptr");
        check(room.unlockExit("wrong_key") == nullptr, "unlockExit with wrong keyId returns nullptr");
        check(room.getExit("east")->isLocked == true, "Exit stays locked after wrong key");

        const Exit* unlocked = room.unlockExit("bulkhead_fuse");
        check(unlocked != nullptr, "unlockExit with matching keyId succeeds");
        check(unlocked->direction == "east", "unlockExit returns pointer to the unlocked Exit");
        check(room.getExit("east")->isLocked == false, "Exit is now unlocked");
        check(room.unlockExit("bulkhead_fuse") == nullptr, "Unlocking an already-unlocked exit returns nullptr");

        // Verify form gate still applies after unlocking
        player.shiftForm(Form::Liquid);
        check(room.canPassExit("east", player) == false, "Unlocked Human-only exit still blocks Liquid form");
        player.shiftForm(Form::Human);
        check(room.canPassExit("east", player) == true, "Unlocked Human-only exit allows Human form");
    }

    // 4. World room storage, lookup, and loadDemoWorld()
    {
        World world;
        check(world.hasRoom(1) == false, "Empty World does not have room 1");
        check(world.getRoom(1) == nullptr, "getRoom on missing ID returns nullptr");

        world.loadDemoWorld();
        check(world.getStartingRoomId() == 1, "Demo world startingRoomId is 1");
        check(world.hasRoom(1) && world.hasRoom(2), "Demo world loads rooms 1 and 2");
        check(world.hasRoom(99) == false, "Demo world does not have room 99");

        Room* r1 = world.getRoom(1);
        Room* r2 = world.getRoom(2);
        check(r1 != nullptr && r2 != nullptr, "getRoom returns valid pointers for rooms 1 and 2");
        check(r1->getExit("east")->isLocked == true, "Demo Room 1 east exit starts locked");
        check(r2->getItemCount() == 2, "Demo Room 2 has 2 floor items (Vial + Fuse)");

        // End-to-end fuse pickup and unlock
        Player player(100);
        auto fusePtr = r2->takeItem(1);
        const KeyItem* keyCheck = dynamic_cast<const KeyItem*>(fusePtr.get());
        check(keyCheck != nullptr && keyCheck->getKeyId() == "bulkhead_fuse",
              "Demo Room 2 slot 1 is the bulkhead_fuse KeyItem");

        player.addItem(std::move(fusePtr));
        const KeyItem* heldKey = dynamic_cast<const KeyItem*>(player.getItem(0));
        check(r2->unlockExit(heldKey->getKeyId()) == nullptr, "Fuse does not unlock anything in Room 2");
        check(r1->unlockExit(heldKey->getKeyId()) != nullptr, "Fuse unlocks Room 1 east exit");
        if (heldKey->isConsumable()) {
            player.removeItem(0);
        }
        check(player.getInventoryCount() == 0, "Consumable fuse is removed after unlocking");
        check(r1->canPassExit("east", player) == true, "Human player can now pass Room 1 east exit");
    }
    // 5. Player::increaseMaxBiomass() (Mutagen X-9 foundation)
    {
        Player player(100);
        player.increaseMaxBiomass(0);
        player.increaseMaxBiomass(-10);
        check(player.getMaxBiomass() == 100 && player.getBiomass() == 100,
              "increaseMaxBiomass ignores 0 and negative amounts");

        player.takeDamage(25); // Now 75/100
        player.increaseMaxBiomass(25);
        check(player.getMaxBiomass() == 125,
              "increaseMaxBiomass(25) raises maxBiomass to 125");
        check(player.getBiomass() == 100,
              "increaseMaxBiomass(25) heals damaged player from 75 to 100");

        player.gainBiomass(50); // Should clamp at the new 125 ceiling
        check(player.getBiomass() == 125,
              "gainBiomass respects new maxBiomass ceiling of 125");

        player.increaseMaxBiomass(25); // Full player -> 150/150
        check(player.getMaxBiomass() == 150 && player.getBiomass() == 150,
              "increaseMaxBiomass(25) at full biomass raises both to 150");
    }

    // 6. MutagenX9 item class (permanent maxBiomass upgrade + heal)
    {
        MutagenX9 sample("Mutagen X-9", "Prototype bio-serum (+25 Max Biomass).", 25);
        MutagenX9 invalid("Diluted Mutagen", "Inert sample.", -10);

        check(sample.getName() == "Mutagen X-9", "MutagenX9 stores name");
        check(sample.isConsumable() == true, "MutagenX9 is consumable");
        check(sample.getMaxBiomassBonus() == 25, "MutagenX9 stores maxBiomassBonus");
        check(invalid.getMaxBiomassBonus() == 0, "MutagenX9 clamps non-positive bonus to 0");

        // Inert sample (0 bonus) fails to use and stays in inventory
        Player inertPlayer(100);
        inertPlayer.addItem(std::make_unique<MutagenX9>("Diluted Mutagen", "Inert.", 0));
        check(inertPlayer.useItem(0) == false && inertPlayer.getInventoryCount() == 1,
              "Zero-bonus MutagenX9 returns false and stays in inventory");

        // Using MutagenX9 at full biomass (100/100 -> 125/125) still succeeds and consumes the item
        Player fullPlayer(100);
        fullPlayer.addItem(std::make_unique<MutagenX9>("Mutagen X-9", "Prototype serum.", 25));
        check(fullPlayer.useItem(0) == true,
              "Using MutagenX9 at full biomass succeeds");
        check(fullPlayer.getMaxBiomass() == 125 && fullPlayer.getBiomass() == 125,
              "MutagenX9 raises full player from 100/100 to 125/125");
        check(fullPlayer.getInventoryCount() == 0,
              "MutagenX9 is consumed after use at full biomass");

        // Using MutagenX9 while damaged (75/100 -> 100/125) raises ceiling and heals by bonus
        Player damagedPlayer(100);
        damagedPlayer.takeDamage(25);
        damagedPlayer.addItem(std::make_unique<MutagenX9>("Mutagen X-9", "Prototype serum.", 25));
        check(damagedPlayer.useItem(0) == true &&
                  damagedPlayer.getBiomass() == 100 &&
                  damagedPlayer.getMaxBiomass() == 125,
              "MutagenX9 heals damaged player from 75/100 to 100/125");
        check(damagedPlayer.getInventoryCount() == 0,
              "MutagenX9 is consumed after use while damaged");
    }
    
    std::cout << "\n=== Test Summary ===\n"
              << "Total Passed: " << passed << "\n"
              << "Total Failed: " << failed << "\n";

    return (failed == 0) ? 0 : 1;
}
