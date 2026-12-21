#include "BiomassVial.h"
#include "Player.h"

BiomassVial::BiomassVial(const std::string& name, const std::string& description, int restoreAmount)
    : Item(name, description, true),
      restoreAmount(restoreAmount > 0 ? restoreAmount : 0) {}

bool BiomassVial::use(Player& player) {
    if (restoreAmount <= 0) {
        return false;
    }
    if (player.getBiomass() >= player.getMaxBiomass()) {
        return false; // Already at full biomass; keep the vial
    }

    player.gainBiomass(restoreAmount);
    return true;
}

int BiomassVial::getRestoreAmount() const { return restoreAmount; }
