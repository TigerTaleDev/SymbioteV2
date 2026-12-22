#include "MutagenX9.h"
#include "Player.h"

MutagenX9::MutagenX9(const std::string& name, const std::string& description, int maxBiomassBonus)
    : Item(name, description, true),
      maxBiomassBonus(maxBiomassBonus > 0 ? maxBiomassBonus : 0) {}

bool MutagenX9::use(Player& player) {
    if (maxBiomassBonus <= 0) {
        return false;
    }

    // Unlike BiomassVial, Mutagen X-9 works even at full biomass
    player.increaseMaxBiomass(maxBiomassBonus);
    return true;
}

int MutagenX9::getMaxBiomassBonus() const {
    return maxBiomassBonus;
}
