#pragma once
#include <string>
#include "Item.h"

class BiomassVial : public Item {
private:
    int restoreAmount;

public:
    BiomassVial(const std::string& name, const std::string& description, int restoreAmount);

    bool use(Player& player) override;
    int getRestoreAmount() const;
};
