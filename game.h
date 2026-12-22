#ifndef QUAESTIO_GAME_H
#define QUAESTIO_GAME_H

#include "questions.h"

#define N_SAFE 2
#define N_RANKS 5
#define N_SCORES 10
#define N_RECENT 48

enum {
  GAME_PLAYING = 0,
  GAME_WON = 1,
  GAME_LOST = 2,
  GAME_WALKED = 3
};

enum {
  RANK_DISCIPULUS = 0,
  RANK_SCHOLARIS = 1,
  RANK_BACCALAUREUS = 2,
  RANK_MAGISTER = 3,
  RANK_DOCTOR = 4
};

typedef struct {
  int rank;
  int level; /* questions answered correctly, 0–12 */
  long when;
  int lang;
} ScoreEntry;

typedef struct {
  int lang;
  int run_lang;
  int level;
  int q_index;
  int q_id;
  int order[N_ANSWERS];
  int hidden[N_ANSWERS];
  int selected;
  int used_nota;
  int used_una;
  int used_alia;
  int status;
  int used_in_game[N_LEVELS];
  int recent[N_LEVELS][N_RECENT];
  int recent_n[N_LEVELS];
  ScoreEntry scores[N_SCORES];
  int score_n;
  unsigned rng;
  int in_progress;
  int awaiting_advance;
  int games_played;
  int best_level;
  int doctors;
} Game;

void game_seed(Game *g, unsigned seed);
int game_rand(Game *g);

void game_init(Game *g, int lang, unsigned seed);
void game_set_lang(Game *g, int lang);
void game_new_round(Game *g);
void game_clear_progress(Game *g);
int game_can_resume(const Game *g);
void game_finish(Game *g, long when);

const Question *game_question(const Game *g);
int game_canonical(const Game *g, int slot);
int game_correct_slot(const Game *g);
int game_slot_hidden(const Game *g, int slot);

void game_select(Game *g, int slot);
int game_lock_answer(Game *g);
void game_advance(Game *g);
void game_walk_away(Game *g);
int game_payout_rank(const Game *g);
int game_corrects(const Game *g);

int game_use_nota(Game *g);
int game_use_una(Game *g);
int game_use_alia(Game *g);

int game_rank_for_corrects(int corrects);
int game_held_rank(const Game *g);
int game_walk_rank(const Game *g);
int game_wrong_rank(const Game *g);
int game_is_safe_level(int level_index);
const char *game_rank_name(int rank);

void game_format_date(long when, char *buf, int bufsz);
void game_add_score(Game *g, int rank, long when, int lang, int level);

int game_save(const Game *g, const char *path);
int game_load(Game *g, const char *path);

#endif
