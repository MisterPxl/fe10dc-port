#ifndef FE10_GAME_RULES_H
#define FE10_GAME_RULES_H
/* Rules that the player can change (mod menu "Game Rules", port/rvl-extra/gameplay.cpp). On the Wii each macro is the
   comparison that the game makes: difficulty 2 is the western Hard. */
#if TARGET_PC
#ifdef __cplusplus
extern "C" {
#endif
int fe10_hard_help(int which);   /* 1 = the player keeps this on Hard */
int fe10_rule_casual(void);
int fe10_rule_exp(const void* unit, int exp);   /* 0..100 */
int fe10_rule_weapon_exp(const void* unit, int gain);
int fe10_rule_unbreakable(const void* unit);
int fe10_rule_bow_penalty(int penalty);
int fe10_levelup_none(void);
#ifdef __cplusplus
}
#endif
#define FE10_IS_HARD(difficulty, help) ((difficulty) == 2 && !fe10_hard_help(help))
#define FE10_NOT_HARD(difficulty, help) ((difficulty) != 2 || fe10_hard_help(help))
#else
#define FE10_IS_HARD(difficulty, help) difficulty == 2
#define FE10_NOT_HARD(difficulty, help) difficulty != 2
#endif
#define FE10_HELP_TRIANGLE 0
#define FE10_HELP_AFFINITY 1
#define FE10_HELP_RANGES 2
#endif
