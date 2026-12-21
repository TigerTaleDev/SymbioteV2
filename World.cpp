#include "World.h"
#include "BiomassVial.h"
#include "KeyItem.h"
#include "Player.h"
#include <memory>
#include <utility>

World::World() : startingRoomId(1) {}

void World::addRoom(Room room) {
    int id = room.getId();
    rooms.insert_or_assign(id, std::move(room));
}

Room* World::getRoom(int roomId) {
    auto it = rooms.find(roomId);
    if (it == rooms.end()) {
        return nullptr;
    }
    return &it->second;
}

const Room* World::getRoom(int roomId) const {
    auto it = rooms.find(roomId);
    if (it == rooms.end()) {
        return nullptr;
    }
    return &it->second;
}

bool World::hasRoom(int roomId) const {
    return rooms.find(roomId) != rooms.end();
}

int World::getStartingRoomId() const { return startingRoomId; }
void World::setStartingRoomId(int roomId) { startingRoomId = roomId; }

void World::loadDemoWorld() {
    rooms.clear();

    // Room 1: Crash Site (Liquid-only grate + locked Human-only bulkhead)
    Room crashSite(
        1,
        "Crash Site - Hull Breach",
        "Twisted alloy ribs hiss with escaping coolant around your shattered escape pod. "
        "To the north, a rusted drainage grate drops into the sub-level ducts. "
        "To the east, a heavy manual bulkhead wheel seals an auxiliary airlock beside a dead fuse panel."
    );
    crashSite.addItem(std::make_unique<BiomassVial>(
        "Small Biomass Vial",
        "A cracked containment ampule pulsing with raw cellular matter (+25 Biomass).",
        25
    ));
    crashSite.addExit({
        "north",
        2,
        Form::Liquid,
        "The rusted drainage grate is welded shut—far too narrow for a human body.",
        "Your liquid form pours thickly through the rusted drainage grate, pooling into the sub-level ducts..."
    });
    crashSite.addExit({
        "east",
        2,
        Form::Human,
        "The heavy manual bulkhead wheel requires solid human hands to turn.",
        "You brace your hands against the heavy wheel and wrench the powered bulkhead open...",
        true,
        "bulkhead_fuse",
        "The auxiliary bulkhead is locked down—its fuse panel is burned out and empty.",
        "You press the Bulkhead Fuse into the burned-out panel. Relays click and power surges into the east airlock!"
    });

    // Room 2: Maintenance Conduit (holds the Bulkhead Fuse to unlock Room 1's east exit)
    Room conduit(
        2,
        "Sub-Level 1 - Maintenance Conduit",
        "Dim amber emergency strips flicker over slick industrial grating. "
        "A collapsed service corridor to the south leads freely back to the crash site."
    );
    conduit.addItem(std::make_unique<BiomassVial>(
        "Concentrated Biomass Vial",
        "Dense, dark-red organic slurry sealed in thick glass (+40 Biomass).",
        40
    ));
    conduit.addItem(std::make_unique<KeyItem>(
        "Bulkhead Fuse",
        "A heavy-duty industrial fuse salvaged from a junction box.",
        "bulkhead_fuse",
        true
    ));
    conduit.addExit({
        "south",
        1,
        std::nullopt,
        "",
        ""
    });

    addRoom(std::move(crashSite));
    addRoom(std::move(conduit));
    startingRoomId = 1;
}
