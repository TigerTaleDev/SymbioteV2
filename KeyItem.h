#pragma once
#include <string>
#include "Item.h"

class KeyItem : public Item {
private:
    std::string keyId;

public:
    KeyItem(const std::string& name,
            const std::string& description,
            const std::string& keyId,
            bool isConsumable);

    // KeyItems act on room exits rather than player stats
    bool use(Player& player) override;
    const std::string& getKeyId() const;
};
