#pragma once

#include <array>
#include <cstddef>
#include <string_view>

namespace dnd
{

inline constexpr int MIN_ROOM_COUNT{ 2 };
inline constexpr int MAX_ROOM_COUNT{ 35 };
inline constexpr std::size_t DUNGEON_GRID_COLUMNS{ 7 };
inline constexpr std::size_t DUNGEON_GRID_ROWS{ 5 };
inline constexpr int INITIAL_POTION_COUNT{ 3 };
inline constexpr int POTION_HEAL_AMOUNT{ 30 };
inline constexpr int MEDIUM_POTION_HEAL_AMOUNT{ 55 };
inline constexpr int LARGE_POTION_HEAL_AMOUNT{ 85 };
inline constexpr int SMALL_POTION_PRICE{ 30 };
inline constexpr int MEDIUM_POTION_PRICE{ 50 };
inline constexpr int LARGE_POTION_PRICE{ 70 };
inline constexpr int STONE_SKIN_POTION_PRICE{ 20 };
inline constexpr int STRENGTH_POTION_PRICE{ 20 };
inline constexpr int STONE_SKIN_REDUCTION{ 4 };
inline constexpr int STRENGTH_POTION_DAMAGE{ 5 };
inline constexpr int BUFF_TURNS{ 3 };
inline constexpr int MONSTER_SPAWN_PERCENT{ 50 };
inline constexpr int BASE_EVASION_CHANCE{ 10 };
inline constexpr int EVASION_UPGRADE_AMOUNT{ 5 };
inline constexpr int MAX_EVASION_UPGRADES{ 2 };
inline constexpr int POTION_DROP_CHANCE{ 20 };
inline constexpr int STONE_SKIN_POTION_DROP_CHANCE{ 5 };
inline constexpr int STRENGTH_POTION_DROP_CHANCE{ 5 };
inline constexpr int STONE_SKIN_DAMAGE_REDUCTION{ 3 };
inline constexpr int STRENGTH_POTION_DAMAGE_BONUS{ 3 };
inline constexpr int POTION_EFFECT_TURNS{ 3 };
inline constexpr int SMALL_HEALTH_POTION_HEALING{ 30 };
inline constexpr int MEDIUM_HEALTH_POTION_HEALING{ 60 };
inline constexpr int LARGE_HEALTH_POTION_HEALING{ 90 };
inline constexpr int SMALL_HEALTH_POTION_PRICE{ 30 };
inline constexpr int MEDIUM_HEALTH_POTION_PRICE{ 60 };
inline constexpr int LARGE_HEALTH_POTION_PRICE{ 105 };
inline constexpr int BUFF_POTION_PRICE{ 75 };
inline constexpr int SHOP_ITEM_STOCK{ 2 };
inline constexpr int GOBLIN_GOLD_MIN{ 2 };
inline constexpr int GOBLIN_GOLD_MAX{ 4 };
inline constexpr int SKELETON_GOLD_MIN{ 3 };
inline constexpr int SKELETON_GOLD_MAX{ 6 };
inline constexpr int ORC_GOLD_MIN{ 5 };
inline constexpr int ORC_GOLD_MAX{ 9 };
inline constexpr int BOSS_GOLD_MIN{ 10 };
inline constexpr int BOSS_GOLD_MAX{ 15 };
inline constexpr int DAMAGE_VARIANCE{ 2 };
inline constexpr int BASIC_ATTACK_HIT_CHANCE{ 80 };
inline constexpr int STRONG_ATTACK_HIT_CHANCE{ 60 };
inline constexpr int STRONG_ATTACK_DAMAGE_PERCENT{ 150 };
inline constexpr int SUPER_ATTACK_DAMAGE_PERCENT{ 250 };
inline constexpr int SUPER_ATTACK_KILLS_REQUIRED{ 3 };
inline constexpr int XP_PER_LEVEL{ 50 };
inline constexpr int XP_LEVEL_THRESHOLD_INCREASE{ 15 };
inline constexpr int WEAK_MONSTER_EXPERIENCE{ 20 };
inline constexpr int MEDIUM_MONSTER_EXPERIENCE{ 30 };
inline constexpr int STRONG_MONSTER_EXPERIENCE{ 40 };
inline constexpr int WEAK_MONSTER_COINS{ 4 };
inline constexpr int MEDIUM_MONSTER_COINS{ 7 };
inline constexpr int STRONG_MONSTER_COINS{ 10 };
inline constexpr int HEALTH_UPGRADE_AMOUNT{ 15 };
inline constexpr int DAMAGE_UPGRADE_AMOUNT{ 3 };
inline constexpr int ACCURACY_UPGRADE_AMOUNT{ 10 };
inline constexpr int ENEMY_HARD_STAT_PERCENT{ 110 };
inline constexpr int ENEMY_INSANE_STAT_PERCENT{ 130 };
inline constexpr int MAX_HEALTH_UPGRADES{ 3 };
inline constexpr int MAX_DAMAGE_UPGRADES{ 3 };
inline constexpr int DEFENSE_UPGRADE_AMOUNT{ 2 };
inline constexpr int MAX_DEFENSE_UPGRADES{ 2 };

inline constexpr int WARRIOR_HEALTH{ 120 };
inline constexpr int WARRIOR_DAMAGE{ 8 };
inline constexpr int MAGE_HEALTH{ 100 };
inline constexpr int MAGE_DAMAGE{ 10 };
inline constexpr int ROGUE_HEALTH{ 80 };
inline constexpr int ROGUE_DAMAGE{ 12 };
inline constexpr int PALADIN_HEALTH{ 130 };
inline constexpr int PALADIN_DAMAGE{ 7 };
inline constexpr int RANGER_HEALTH{ 95 };
inline constexpr int RANGER_DAMAGE{ 9 };
inline constexpr int BERSERKER_HEALTH{ 100 };
inline constexpr int BERSERKER_DAMAGE{ 12 };
inline constexpr int CLERIC_HEALTH{ 110 };
inline constexpr int CLERIC_DAMAGE{ 8 };
inline constexpr int MONK_HEALTH{ 90 };
inline constexpr int MONK_DAMAGE{ 10 };
inline constexpr int DRUID_HEALTH{ 110 };
inline constexpr int DRUID_DAMAGE{ 8 };
inline constexpr int ALCHEMIST_HEALTH{ 95 };
inline constexpr int ALCHEMIST_DAMAGE{ 9 };

inline constexpr int GOBLIN_HEALTH{ 30 };
inline constexpr int GOBLIN_DAMAGE{ 5 };
inline constexpr int SKELETON_HEALTH{ 40 };
inline constexpr int SKELETON_DAMAGE{ 6 };
inline constexpr int ORC_HEALTH{ 50 };
inline constexpr int ORC_DAMAGE{ 7 };
inline constexpr int BOSS_HEALTH{ 100 };
inline constexpr int BOSS_DAMAGE{ 10 };

inline constexpr int SLIME_HEALTH{ 24 };
inline constexpr int SLIME_DAMAGE{ 4 };
inline constexpr int SLIME_EXPERIENCE{ 18 };
inline constexpr int SLIME_COINS{ 4 };
inline constexpr int WOLF_HEALTH{ 28 };
inline constexpr int WOLF_DAMAGE{ 6 };
inline constexpr int WOLF_EXPERIENCE{ 22 };
inline constexpr int WOLF_COINS{ 5 };
inline constexpr int BANDIT_HEALTH{ 38 };
inline constexpr int BANDIT_DAMAGE{ 7 };
inline constexpr int BANDIT_EXPERIENCE{ 32 };
inline constexpr int BANDIT_COINS{ 8 };
inline constexpr int WRAITH_HEALTH{ 44 };
inline constexpr int WRAITH_DAMAGE{ 8 };
inline constexpr int WRAITH_EXPERIENCE{ 36 };
inline constexpr int WRAITH_COINS{ 9 };
inline constexpr int TROLL_HEALTH{ 58 };
inline constexpr int TROLL_DAMAGE{ 9 };
inline constexpr int TROLL_EXPERIENCE{ 44 };
inline constexpr int TROLL_COINS{ 11 };
inline constexpr int DEMON_HEALTH{ 62 };
inline constexpr int DEMON_DAMAGE{ 11 };
inline constexpr int DEMON_EXPERIENCE{ 48 };
inline constexpr int DEMON_COINS{ 13 };
inline constexpr int RAT_HEALTH{ 26 };
inline constexpr int RAT_DAMAGE{ 4 };
inline constexpr int RAT_EXPERIENCE{ 16 };
inline constexpr int RAT_COINS{ 3 };
inline constexpr int CULTIST_HEALTH{ 42 };
inline constexpr int CULTIST_DAMAGE{ 8 };
inline constexpr int CULTIST_EXPERIENCE{ 34 };
inline constexpr int CULTIST_COINS{ 8 };
inline constexpr int DRAGON_HEALTH{ 70 };
inline constexpr int DRAGON_DAMAGE{ 12 };
inline constexpr int DRAGON_EXPERIENCE{ 50 };
inline constexpr int DRAGON_COINS{ 15 };
inline constexpr int MINI_BOSS_HEALTH{ 120 };
inline constexpr int MINI_BOSS_DAMAGE{ 12 };
inline constexpr int MINI_BOSS_EXPERIENCE{ 70 };
inline constexpr int MINI_BOSS_COINS{ 18 };

struct DifficultySettings
{
    std::string_view name;
    int roomCount;
    int monsterSpawnPercent;
    int potionCount;
    int enemyStatPercent;
};

inline constexpr std::array<DifficultySettings, 3> DIFFICULTY_SETTINGS{
    DifficultySettings{ "Нормальная", 20, 50, 3, 100 },
    DifficultySettings{ "Сложная", 30, 60, 5, ENEMY_HARD_STAT_PERCENT },
    DifficultySettings{ "Безумная", 35, 65, 7, ENEMY_INSANE_STAT_PERCENT }
};

}
