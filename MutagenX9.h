#pragma once
#include <string>
#include "Item.h"

class MutagenX9 : public Item {
private:
    int maxBiomassBonus;

public:
    MutagenX9(const std::string& name, const std::string& description, int maxBiomassBonus);

    bool use(Player& player) override;
    int getMaxBiomassBonus() const;
};