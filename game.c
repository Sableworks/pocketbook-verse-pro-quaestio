#include "game.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static const int SAFE_AFTER[N_SAFE] = {2, 8}; /* after questions 3 and 9 */

static const char *RANK_NAME[N_RANKS] = {
  "Discipulus", "Scholaris", "Baccalaureus", "Magister", "Doctor"
};

void game_seed(Game *g, unsigned seed) {
  g->rng = seed ? seed : 1u;
}

int game_rand(Game *g) {
  g->rng = g->rng * 1103515245u + 12345u;
  return (int)((g->rng >> 16) & 32767);
}

static int rand_n(Game *g, int n) {
  if (n <= 1) return 0;
  return game_rand(g) % n;
}

const char *game_rank_name(int rank) {
  if (rank < 0) rank = 0;
  if (rank >= N_RANKS) rank = N_RANKS - 1;
  return RANK_NAME[rank];
}

int game_rank_for_corrects(int corrects) {
  if (corrects >= 12) return RANK_DOCTOR;
  if (corrects >= 9) return RANK_MAGISTER;
  if (corrects >= 6) return RANK_BACCALAUREUS;
  if (corrects >= 3) return RANK_SCHOLARIS;
  return RANK_DISCIPULUS;
}

int game_is_safe_level(int level_index) {
  int i;
  for (i = 0; i < N_SAFE; i++) {
    if (SAFE_AFTER[i] == level_index) return 1;
  }
  return 0;
}

int game_held_rank(const Game *g) {
  return game_rank_for_corrects(game_corrects(g));
}

int game_walk_rank(const Game *g) {
  if (g->level <= 0) return RANK_DISCIPULUS;
  return game_rank_for_corrects(g->level);
}

int game_wrong_rank(const Game *g) {
  int i, best = 0;
  for (i = 0; i < N_SAFE; i++) {
    if (g->level > SAFE_AFTER[i]) best = SAFE_AFTER[i] + 1;
  }
  return game_rank_for_corrects(best);
}

int game_corrects(const Game *g) {
  if (g->status == GAME_WON) return N_LEVELS;
  return g->level;
}

void game_format_date(long when, char *buf, int bufsz) {
  time_t t;
  struct tm *tm;
  if (!buf || bufsz <= 0) return;
  if (when <= 0) {
    snprintf(buf, (size_t)bufsz, "—");
    return;
  }
  t = (time_t)when;
  tm = localtime(&t);
  if (!tm) {
    snprintf(buf, (size_t)bufsz, "—");
    return;
  }
  snprintf(buf, (size_t)bufsz, "%04d-%02d-%02d", tm->tm_year + 1900, tm->tm_mon + 1,
           tm->tm_mday);
}

void game_set_lang(Game *g, int lang) {
  if (lang < 0 || lang >= N_LANGS) lang = LANG_EN;
  g->lang = lang;
}

static int in_recent(const Game *g, int level, int idx) {
  int i;
  for (i = 0; i < g->recent_n[level]; i++) {
    if (g->recent[level][i] == idx) return 1;
  }
  return 0;
}

static void remember(Game *g, int level, int idx) {
  int i, cap, n;
  n = questions_count(level);
  cap = n - 1;
  if (cap < 1) cap = 1;
  if (cap > N_RECENT) cap = N_RECENT;
  if (g->recent_n[level] < cap) {
    g->recent[level][g->recent_n[level]++] = idx;
    return;
  }
  for (i = 1; i < g->recent_n[level]; i++) g->recent[level][i - 1] = g->recent[level][i];
  g->recent[level][g->recent_n[level] - 1] = idx;
}

static void shuffle_order(Game *g) {
  int i, j, t;
  for (i = 0; i < N_ANSWERS; i++) g->order[i] = i;
  for (i = N_ANSWERS - 1; i > 0; i--) {
    j = rand_n(g, i + 1);
    t = g->order[i];
    g->order[i] = g->order[j];
    g->order[j] = t;
  }
}

static void deal_question(Game *g, int avoid) {
  int n = questions_count(g->level);
  int i, idx, tries, pick;
  int pool[256];
  int pool_n = 0;

  if (n <= 0) {
    g->status = GAME_LOST;
    return;
  }
  if (n > 256) n = 256;

  for (tries = 0; tries < 3; tries++) {
    pool_n = 0;
    for (i = 0; i < n; i++) {
      if (i == avoid) continue;
      if (tries == 0 && in_recent(g, g->level, i)) continue;
      pool[pool_n++] = i;
    }
    if (pool_n > 0) break;
    if (tries == 1) g->recent_n[g->level] = 0;
  }
  if (pool_n <= 0) {
    g->status = GAME_LOST;
    return;
  }
  pick = pool[rand_n(g, pool_n)];
  idx = pick;
  g->q_index = idx;
  g->q_id = g->level * 1000 + idx;
  g->used_in_game[g->level] = idx;
  remember(g, g->level, idx);
  shuffle_order(g);
  for (i = 0; i < N_ANSWERS; i++) g->hidden[i] = 0;
  g->selected = -1;
}

void game_init(Game *g, int lang, unsigned seed) {
  memset(g, 0, sizeof(*g));
  game_seed(g, seed);
  game_set_lang(g, lang);
  g->run_lang = g->lang;
  g->selected = -1;
}

void game_new_round(Game *g) {
  int lang = g->lang;
  unsigned rng = g->rng;
  int recent[N_LEVELS][N_RECENT];
  int recent_n[N_LEVELS];
  ScoreEntry scores[N_SCORES];
  int score_n = g->score_n;
  int games = g->games_played;
  int best = g->best_level;
  int doctors = g->doctors;
  memcpy(recent, g->recent, sizeof(recent));
  memcpy(recent_n, g->recent_n, sizeof(recent_n));
  memcpy(scores, g->scores, sizeof(scores));
  memset(g, 0, sizeof(*g));
  g->rng = rng;
  g->lang = lang;
  g->run_lang = lang;
  g->score_n = score_n;
  g->games_played = games;
  g->best_level = best;
  g->doctors = doctors;
  memcpy(g->recent, recent, sizeof(recent));
  memcpy(g->recent_n, recent_n, sizeof(recent_n));
  memcpy(g->scores, scores, sizeof(scores));
  g->selected = -1;
  g->in_progress = 1;
  g->awaiting_advance = 0;
  deal_question(g, -1);
}

void game_clear_progress(Game *g) {
  g->in_progress = 0;
  g->awaiting_advance = 0;
  g->status = GAME_PLAYING;
  g->level = 0;
  g->selected = -1;
}

int game_can_resume(const Game *g) {
  return g->in_progress && g->status == GAME_PLAYING;
}

void game_finish(Game *g, long when) {
  int reached = game_corrects(g);
  int rank = game_payout_rank(g);
  g->games_played++;
  if (reached > g->best_level) g->best_level = reached;
  if (g->status == GAME_WON) g->doctors++;
  if (reached > 0 || rank > RANK_DISCIPULUS) game_add_score(g, rank, when, g->lang, reached);
  g->in_progress = 0;
  g->awaiting_advance = 0;
}

const Question *game_question(const Game *g) {
  return questions_get(g->level, g->q_index);
}

int game_canonical(const Game *g, int slot) {
  if (slot < 0 || slot >= N_ANSWERS) return 0;
  return g->order[slot];
}

int game_correct_slot(const Game *g) {
  const Question *q = game_question(g);
  int i;
  if (!q) return 0;
  for (i = 0; i < N_ANSWERS; i++) {
    if (g->order[i] == q->correct) return i;
  }
  return 0;
}

int game_slot_hidden(const Game *g, int slot) {
  if (slot < 0 || slot >= N_ANSWERS) return 1;
  return g->hidden[slot];
}

void game_select(Game *g, int slot) {
  if (g->status != GAME_PLAYING) return;
  if (slot < 0 || slot >= N_ANSWERS) return;
  if (g->hidden[slot]) return;
  g->selected = slot;
}

int game_lock_answer(Game *g) {
  int ok;
  if (g->status != GAME_PLAYING) return 0;
  if (g->selected < 0 || g->hidden[g->selected]) return 0;
  ok = (g->selected == game_correct_slot(g));
  if (ok) {
    if (g->level >= N_LEVELS - 1) {
      g->status = GAME_WON;
      g->awaiting_advance = 0;
    } else {
      g->awaiting_advance = 1;
    }
    return 1;
  }
  g->status = GAME_LOST;
  g->awaiting_advance = 0;
  return 0;
}

void game_advance(Game *g) {
  if (g->status != GAME_PLAYING) return;
  if (g->level >= N_LEVELS - 1) {
    g->status = GAME_WON;
    g->awaiting_advance = 0;
    return;
  }
  g->level++;
  g->awaiting_advance = 0;
  deal_question(g, -1);
}

int game_payout_rank(const Game *g) {
  if (g->status == GAME_WON) return RANK_DOCTOR;
  if (g->status == GAME_WALKED) return game_walk_rank(g);
  if (g->status == GAME_LOST) return game_wrong_rank(g);
  return game_held_rank(g);
}

void game_walk_away(Game *g) {
  if (g->status != GAME_PLAYING) return;
  g->status = GAME_WALKED;
}

int game_use_nota(Game *g) {
  if (g->status != GAME_PLAYING) return 0;
  if (g->used_nota) return 1; /* already granted: allow a re-read */
  g->used_nota = 1;
  return 1;
}

static int hide_one_wrong(Game *g) {
  int wrong[N_ANSWERS];
  int n = 0, i;
  for (i = 0; i < N_ANSWERS; i++) {
    if (!g->hidden[i] && i != game_correct_slot(g)) wrong[n++] = i;
  }
  if (n < 1) return 0;
  g->hidden[wrong[rand_n(g, n)]] = 1;
  if (g->selected >= 0 && g->hidden[g->selected]) g->selected = -1;
  return 1;
}

int game_use_una(Game *g) {
  if (g->status != GAME_PLAYING || g->used_una) return 0;
  if (!hide_one_wrong(g)) return 0;
  g->used_una = 1;
  return 1;
}

int game_use_alia(Game *g) {
  int prev;
  if (g->status != GAME_PLAYING || g->used_alia) return 0;
  if (questions_count(g->level) < 2) return 0;
  prev = g->q_index;
  deal_question(g, prev);
  g->used_alia = 1;
  /* Una stays spent, so the replacement question keeps one wrong answer struck. */
  if (g->used_una) hide_one_wrong(g);
  return 1;
}

static int score_better(const ScoreEntry *a, const ScoreEntry *b) {
  if (a->rank != b->rank) return a->rank > b->rank;
  return a->level > b->level;
}

void game_add_score(Game *g, int rank, long when, int lang, int level) {
  int i, j;
  ScoreEntry key;
  if (rank < 0) rank = 0;
  if (rank >= N_RANKS) rank = N_RANKS - 1;
  if (lang < 0 || lang >= N_LANGS) lang = LANG_EN;
  key.rank = rank;
  key.when = when;
  key.lang = lang;
  key.level = level;
  if (g->score_n < N_SCORES) {
    g->scores[g->score_n++] = key;
  } else if (score_better(&key, &g->scores[N_SCORES - 1])) {
    g->scores[N_SCORES - 1] = key;
  } else {
    return;
  }
  for (i = 1; i < g->score_n; i++) {
    key = g->scores[i];
    j = i - 1;
    while (j >= 0 && score_better(&key, &g->scores[j])) {
      g->scores[j + 1] = g->scores[j];
      j--;
    }
    g->scores[j + 1] = key;
  }
}

int game_save(const Game *g, const char *path) {
  FILE *f;
  int L, i;
  char tmp[512];
  if (!path) return 0;
  if (snprintf(tmp, sizeof(tmp), "%s.tmp", path) >= (int)sizeof(tmp)) return 0;
  f = fopen(tmp, "w");
  if (!f) return 0;
  fprintf(f, "lang=%d\n", g->lang);
  fprintf(f, "run_lang=%d\n", g->run_lang);
  fprintf(f, "rng=%u\n", g->rng);
  fprintf(f, "games=%d\n", g->games_played);
  fprintf(f, "best=%d\n", g->best_level);
  fprintf(f, "doctors=%d\n", g->doctors);
  fprintf(f, "in_progress=%d\n", g->in_progress);
  fprintf(f, "awaiting=%d\n", g->awaiting_advance);
  fprintf(f, "status=%d\n", g->status);
  fprintf(f, "level=%d\n", g->level);
  fprintf(f, "q_index=%d\n", g->q_index);
  fprintf(f, "selected=%d\n", g->selected);
  fprintf(f, "used_nota=%d\n", g->used_nota);
  fprintf(f, "used_una=%d\n", g->used_una);
  fprintf(f, "used_alia=%d\n", g->used_alia);
  fprintf(f, "order=%d,%d,%d,%d\n", g->order[0], g->order[1], g->order[2], g->order[3]);
  fprintf(f, "hidden=%d,%d,%d,%d\n", g->hidden[0], g->hidden[1], g->hidden[2], g->hidden[3]);
  fprintf(f, "scores=%d\n", g->score_n);
  for (i = 0; i < g->score_n; i++) {
    fprintf(f, "score%d=%d,%ld,%d,%d\n", i, g->scores[i].rank, g->scores[i].when,
            g->scores[i].lang, g->scores[i].level);
  }
  for (L = 0; L < N_LEVELS; L++) {
    fprintf(f, "used%d=", L);
    for (i = 0; i < g->recent_n[L]; i++) {
      if (i) fputc(',', f);
      fprintf(f, "%d", g->recent[L][i]);
    }
    fputc('\n', f);
  }
  if (fclose(f) != 0) {
    remove(tmp);
    return 0;
  }
  if (rename(tmp, path) != 0) {
    remove(tmp);
    return 0;
  }
  return 1;
}

static int order_is_perm(const int *order) {
  int seen[N_ANSWERS] = {0, 0, 0, 0};
  int i;
  for (i = 0; i < N_ANSWERS; i++) {
    if (order[i] < 0 || order[i] >= N_ANSWERS || seen[order[i]]) return 0;
    seen[order[i]] = 1;
  }
  return 1;
}

static void sanitize_loaded(Game *g) {
  int i, hidden_n = 0;
  if (g->lang < 0 || g->lang >= N_LANGS) g->lang = LANG_EN;
  if (g->run_lang < 0 || g->run_lang >= N_LANGS) g->run_lang = g->lang;
  if (g->games_played < 0) g->games_played = 0;
  if (g->best_level < 0) g->best_level = 0;
  if (g->best_level > N_LEVELS) g->best_level = N_LEVELS;
  if (g->doctors < 0) g->doctors = 0;
  if (g->status < GAME_PLAYING || g->status > GAME_WALKED) g->status = GAME_PLAYING;
  if (g->level < 0 || g->level >= N_LEVELS) {
    g->in_progress = 0;
    g->level = 0;
  } else {
    int n = questions_count(g->level);
    if (g->q_index < 0 || g->q_index >= n) g->in_progress = 0;
  }
  if (!order_is_perm(g->order)) {
    for (i = 0; i < N_ANSWERS; i++) g->order[i] = i;
  }
  for (i = 0; i < N_ANSWERS; i++) {
    g->hidden[i] = g->hidden[i] ? 1 : 0;
    hidden_n += g->hidden[i];
  }
  if (hidden_n >= N_ANSWERS) {
    for (i = 0; i < N_ANSWERS; i++) g->hidden[i] = 0;
  }
  if (g->selected < -1 || g->selected >= N_ANSWERS) g->selected = -1;
  if (g->selected >= 0 && g->hidden[g->selected]) g->selected = -1;
  if (g->score_n < 0) g->score_n = 0;
  if (g->score_n > N_SCORES) g->score_n = N_SCORES;
  for (i = 0; i < g->score_n; i++) {
    if (g->scores[i].rank < 0) g->scores[i].rank = 0;
    if (g->scores[i].rank >= N_RANKS) g->scores[i].rank = N_RANKS - 1;
    if (g->scores[i].lang < 0 || g->scores[i].lang >= N_LANGS) g->scores[i].lang = LANG_EN;
    if (g->scores[i].level < 0) g->scores[i].level = 0;
    if (g->scores[i].level > N_LEVELS) g->scores[i].level = N_LEVELS;
  }
  if (g->status != GAME_PLAYING) g->in_progress = 0;
  g->q_id = g->level * 1000 + g->q_index;
}

static void parse_used_line(Game *g, int level, const char *val) {
  const char *p = val;
  g->recent_n[level] = 0;
  while (*p && g->recent_n[level] < N_RECENT) {
    char *end = NULL;
    long v = strtol(p, &end, 10);
    if (end == p) break;
    g->recent[level][g->recent_n[level]++] = (int)v;
    p = end;
    if (*p == ',') p++;
  }
}

int game_load(Game *g, const char *path) {
  FILE *f;
  char line[1024];
  if (!path) return 0;
  f = fopen(path, "r");
  if (!f) return 0;
  while (fgets(line, sizeof(line), f)) {
    char *eq = strchr(line, '=');
    char *nl;
    if (!eq) continue;
    *eq = '\0';
    eq++;
    nl = strchr(eq, '\n');
    if (nl) *nl = '\0';
    nl = strchr(eq, '\r');
    if (nl) *nl = '\0';
    if (strcmp(line, "lang") == 0) {
      g->lang = atoi(eq);
      if (g->lang < 0 || g->lang >= N_LANGS) g->lang = LANG_EN;
    } else if (strcmp(line, "run_lang") == 0) {
      g->run_lang = atoi(eq);
      if (g->run_lang < 0 || g->run_lang >= N_LANGS) g->run_lang = g->lang;
    } else if (strcmp(line, "rng") == 0) {
      g->rng = (unsigned)strtoul(eq, NULL, 10);
      if (g->rng == 0) g->rng = 1;
    } else if (strcmp(line, "games") == 0) {
      g->games_played = atoi(eq);
    } else if (strcmp(line, "best") == 0) {
      g->best_level = atoi(eq);
    } else if (strcmp(line, "doctors") == 0) {
      g->doctors = atoi(eq);
    } else if (strcmp(line, "in_progress") == 0) {
      g->in_progress = atoi(eq);
    } else if (strcmp(line, "awaiting") == 0) {
      g->awaiting_advance = atoi(eq);
    } else if (strcmp(line, "status") == 0) {
      g->status = atoi(eq);
    } else if (strcmp(line, "level") == 0) {
      g->level = atoi(eq);
    } else if (strcmp(line, "q_index") == 0) {
      g->q_index = atoi(eq);
    } else if (strcmp(line, "selected") == 0) {
      g->selected = atoi(eq);
    } else if (strcmp(line, "used_nota") == 0) {
      g->used_nota = atoi(eq);
    } else if (strcmp(line, "used_una") == 0) {
      g->used_una = atoi(eq);
    } else if (strcmp(line, "used_alia") == 0) {
      g->used_alia = atoi(eq);
    } else if (strcmp(line, "order") == 0) {
      sscanf(eq, "%d,%d,%d,%d", &g->order[0], &g->order[1], &g->order[2], &g->order[3]);
    } else if (strcmp(line, "hidden") == 0) {
      sscanf(eq, "%d,%d,%d,%d", &g->hidden[0], &g->hidden[1], &g->hidden[2], &g->hidden[3]);
    } else if (strcmp(line, "scores") == 0) {
      g->score_n = atoi(eq);
      if (g->score_n < 0) g->score_n = 0;
      if (g->score_n > N_SCORES) g->score_n = N_SCORES;
    } else if (strncmp(line, "score", 5) == 0) {
      int idx = atoi(line + 5);
      int rank = 0, slang = 0, slev = 0;
      long when = 0;
      if (idx >= 0 && idx < N_SCORES) {
        sscanf(eq, "%d,%ld,%d,%d", &rank, &when, &slang, &slev);
        g->scores[idx].rank = rank;
        g->scores[idx].when = when;
        g->scores[idx].lang = (slang >= 0 && slang < N_LANGS) ? slang : LANG_EN;
        g->scores[idx].level = slev;
      }
    } else if (strncmp(line, "used", 4) == 0) {
      int L = atoi(line + 4);
      if (L >= 0 && L < N_LEVELS) parse_used_line(g, L, eq);
    }
  }
  fclose(f);
  sanitize_loaded(g);
  return 1;
}
