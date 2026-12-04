#include "robots/robot.h"
#include "abilities/ability_constants.h"
#include "abilities/heal_ability.h"

HealAbility::HealAbility(int heal_amount, int energy_cost)
    : heal_amount_(heal_amount),
      energy_cost_(energy_cost),
      upgrade_count_(0) {}

bool HealAbility::UseAbility(Robot& robot, GameField&, int, int) {
    if (!robot.SpendEnergy(energy_cost_)) {
        return false;
    }

    int missing_health = robot.GetMaxHealth() - robot.GetHealth();
    robot.Heal(heal_amount_);
    int over_heal = heal_amount_ - missing_health;

    if (over_heal > 0) {
        robot.AddStatus(StatusType::kShield, over_heal);
    }

    return true;
}

int HealAbility::GetEnergyCost() const {
    return energy_cost_;
}

void HealAbility::Upgrade() {
    heal_amount_ += kAbilityUpgradeStep;
    ++upgrade_count_;
}

AbilityType HealAbility::GetType() const {
    return AbilityType::kHeal;
}

int HealAbility::GetUpgradeCount() const {
    return upgrade_count_;
}