#ifndef GAME_LONGRANGE_ATTACK_ABILITY_H_
#define GAME_LONGRANGE_ATTACK_ABILITY_H_

#include "abilities/ability.h"

class LongrangeAttackAbility : public Ability {
  public:
  LongrangeAttackAbility(int damage, int energy_cost);

  bool UseAbility(Robot& robot, GameField& field, int goal_x, int goal_y) override;
  int GetEnergyCost() const override;
  void Upgrade() override;
  AbilityType GetType() const override;
  int GetUpgradeCount() const override;

  private:
  int damage_;
  int energy_cost_;
  int upgrade_count_;

  static constexpr int kRadiusLongrangeAttack = 3;
};

#endif