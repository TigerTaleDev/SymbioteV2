#pragma once
#include <unordered_map>
#include "Room.h"

class World {
private:
    std::unordered_map<int, Room> rooms;
    int startingRoomId;

public:
    World();

    void addRoom(Room room);
    Room* getRoom(int roomId);
    const Room* getRoom(int roomId) const;
    bool hasRoom(int roomId) const;

    int getStartingRoomId() const;
    void setStartingRoomId(int roomId);

    void loadDemoWorld();
};
