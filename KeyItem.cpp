#include "KeyItem.h"

KeyItem::KeyItem(const std::string& name,
                 const std::string& description,
                 const std::string& keyId,
                 bool isConsumable)
    : Item(name, description, isConsumable), keyId(keyId) {}

bool KeyItem::use(Player&) {
    return false;
}

const std::string& KeyItem::getKeyId() const { return keyId; }
