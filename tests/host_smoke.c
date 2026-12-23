/* Host smoke tests — no InkView.
 *   cc -O2 -Wall -o tests/host_smoke tests/host_smoke.c game.c i18n.c questions.c && ./tests/host_smoke
 */
#include "../game.h"
#include "../i18n.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "../questions.h"

static int fails;

static void ok(int cond, const char *name) {
  if (cond) {
    printf("  OK  %s\n", name);
  } else {
    printf("  FAIL  %s\n", name);
    fails++;
  }
}

static int test_i18n(void) {
  int id, lang, bad = 0;
  for (id = 0; id < STR_COUNT; id++) {
    for (lang = 0; lang < N_LANGS; lang++) {
      const char *s = tr(lang, id);
      if (!s || !s[0]) bad++;
    }
  }
  return bad == 0;
}

static int test_bank(void) {
  int L, i, a, lang;
  if (questions_min_count() < 20) return 0;
  if (N_LEVELS != 12) return 0;
  for (L = 0; L < N_LEVELS; L++) {
    int n = questions_count(L);
    if (n < 20) return 0;
    for (i = 0; i < n; i++) {
      const Question *q = questions_get(L, i);
      if (!q || q->correct != 0) return 0;
      for (lang = 0; lang < N_LANGS; lang++) {
        if (!q->text[lang] || !q->text[lang][0]) return 0;
        if (!q->note[lang] || !q->note[lang][0]) return 0;
        for (a = 0; a < N_ANSWERS; a++) {
          if (!q->ans[a][lang] || !q->ans[a][lang][0]) return 0;
        }
      }
    }
  }
  return 1;
}

static int test_ranks(void) {
  if (game_rank_for_corrects(0) != RANK_DISCIPULUS) return 0;
  if (game_rank_for_corrects(3) != RANK_SCHOLARIS) return 0;
  if (game_rank_for_corrects(6) != RANK_BACCALAUREUS) return 0;
  if (game_rank_for_corrects(9) != RANK_MAGISTER) return 0;
  if (game_rank_for_corrects(12) != RANK_DOCTOR) return 0;
  if (strcmp(game_rank_name(RANK_DOCTOR), "Doctor") != 0) return 0;
  if (!game_is_safe_level(2) || !game_is_safe_level(8)) return 0;
  if (game_is_safe_level(0) || game_is_safe_level(11)) return 0;
  return 1;
}

static int test_una(void) {
  Game g;
  int i, hidden, keep_ok;
  game_init(&g, LANG_EN, 42);
  game_new_round(&g);
  if (!game_use_una(&g)) return 0;
  if (game_use_una(&g)) return 0;
  hidden = 0;
  keep_ok = 0;
  for (i = 0; i < 4; i++) {
    if (game_slot_hidden(&g, i)) hidden++;
    else if (i == game_correct_slot(&g)) keep_ok = 1;
  }
  return hidden == 1 && keep_ok;
}

static int test_nota(void) {
  Game g;
  const Question *q;
  game_init(&g, LANG_EN, 7);
  game_new_round(&g);
  q = game_question(&g);
  if (!q || !q->note[LANG_EN][0]) return 0;
  if (!game_use_nota(&g)) return 0;
  if (!g.used_nota) return 0;
  if (!game_use_nota(&g)) return 0; /* re-read allowed */
  return 1;
}

static int test_alia(void) {
  Game g;
  int first;
  game_init(&g, LANG_EN, 11);
  game_new_round(&g);
  first = g.q_index;
  if (!game_use_alia(&g)) return 0;
  if (g.q_index == first) return 0;
  if (game_use_alia(&g)) return 0;
  return g.level == 0;
}

static int hidden_count(const Game *g) {
  int i, n = 0;
  for (i = 0; i < 4; i++) {
    if (game_slot_hidden(g, i)) n++;
  }
  return n;
}

static int test_alia_keeps_una(void) {
  Game g;
  game_init(&g, LANG_EN, 21);
  game_new_round(&g);
  if (!game_use_una(&g)) return 0;
  if (hidden_count(&g) != 1) return 0;
  if (!game_use_alia(&g)) return 0;
  if (!g.used_una || !g.used_alia) return 0;
  if (hidden_count(&g) != 1) return 0;
  if (game_slot_hidden(&g, game_correct_slot(&g))) return 0;
  return 1;
}

static int test_unique_questions(void) {
  int L, i, M, j;
  for (L = 0; L < N_LEVELS; L++) {
    for (i = 0; i < questions_count(L); i++) {
      const char *a = questions_get(L, i)->text[LANG_EN];
      for (M = L; M < N_LEVELS; M++) {
        int start = (M == L) ? i + 1 : 0;
        for (j = start; j < questions_count(M); j++) {
          const char *b = questions_get(M, j)->text[LANG_EN];
          if (a && b && strcmp(a, b) == 0) return 0;
        }
      }
    }
  }
  return 1;
}

static int test_load_sanitizes(void) {
  Game a, b;
  const char *path = "tests/_smoke_quaestio_bad.ini";
  FILE *f = fopen(path, "w");
  if (!f) return 0;
  fprintf(f, "lang=99\nstatus=99\nlevel=3\nq_index=1\nselected=9\n");
  fprintf(f, "order=1,1,1,1\nhidden=1,1,1,1\nin_progress=1\n");
  fclose(f);
  game_init(&b, LANG_EN, 1);
  if (!game_load(&b, path)) return 0;
  unlink(path);
  if (b.lang != LANG_EN) return 0;
  if (b.order[0] == b.order[1]) return 0;
  if (b.selected != -1) return 0;
  if (b.hidden[0] && b.hidden[1] && b.hidden[2] && b.hidden[3]) return 0;
  (void)a;
  return 1;
}

static int test_walk_and_wrong(void) {
  Game g;
  game_init(&g, LANG_EN, 1);
  game_new_round(&g);
  if (game_walk_rank(&g) != RANK_DISCIPULUS) return 0;
  if (game_wrong_rank(&g) != RANK_DISCIPULUS) return 0;
  g.level = 3;
  if (game_walk_rank(&g) != RANK_SCHOLARIS) return 0;
  if (game_wrong_rank(&g) != RANK_SCHOLARIS) return 0;
  g.level = 9;
  if (game_walk_rank(&g) != RANK_MAGISTER) return 0;
  if (game_wrong_rank(&g) != RANK_MAGISTER) return 0;
  g.level = 2;
  if (game_wrong_rank(&g) != RANK_DISCIPULUS) return 0;
  return 1;
}

static int test_full_unique_game(void) {
  Game g;
  int L;
  game_init(&g, LANG_EN, 123456);
  game_new_round(&g);
  for (L = 0; L < N_LEVELS; L++) {
    int slot;
    if (g.level != L) return 0;
    slot = game_correct_slot(&g);
    game_select(&g, slot);
    if (!game_lock_answer(&g)) return 0;
    if (L < N_LEVELS - 1) {
      if (g.status != GAME_PLAYING) return 0;
      game_advance(&g);
    }
  }
  if (g.status != GAME_WON) return 0;
  if (game_payout_rank(&g) != RANK_DOCTOR) return 0;
  return 1;
}

static int test_wrong_lock(void) {
  Game g;
  int i, cs;
  game_init(&g, LANG_EN, 3);
  game_new_round(&g);
  cs = game_correct_slot(&g);
  for (i = 0; i < 4; i++) {
    if (i != cs && !game_slot_hidden(&g, i)) {
      game_select(&g, i);
      if (game_lock_answer(&g)) return 0;
      return g.status == GAME_LOST && game_payout_rank(&g) == RANK_DISCIPULUS;
    }
  }
  return 0;
}

static int test_save_load(void) {
  Game a, b;
  const char *path = "tests/_smoke_quaestio.ini";
  game_init(&a, LANG_DE, 55);
  game_new_round(&a);
  game_add_score(&a, RANK_MAGISTER, 1700000000, LANG_DE, 9);
  a.in_progress = 1;
  a.level = 3;
  a.q_index = 2;
  a.order[0] = 2;
  a.order[1] = 0;
  a.order[2] = 1;
  a.order[3] = 3;
  if (!game_save(&a, path)) return 0;
  game_init(&b, LANG_EN, 1);
  if (!game_load(&b, path)) return 0;
  unlink(path);
  if (b.lang != LANG_DE) return 0;
  if (b.score_n < 1 || b.scores[0].rank != RANK_MAGISTER) return 0;
  if (b.scores[0].lang != LANG_DE) return 0;
  if (!game_can_resume(&b)) return 0;
  if (b.level != 3 || b.order[0] != 2) return 0;
  if (b.recent_n[0] < 1) return 0;
  return 1;
}

static int test_finish_and_date(void) {
  Game g;
  char d[24];
  game_init(&g, LANG_PL, 9);
  game_new_round(&g);
  g.status = GAME_WON;
  game_finish(&g, 1700000000);
  if (g.games_played != 1) return 0;
  if (g.doctors != 1) return 0;
  if (g.in_progress) return 0;
  if (g.score_n < 1 || g.scores[0].rank != RANK_DOCTOR) return 0;
  game_format_date(1700000000, d, sizeof(d));
  return d[0] >= '0' && d[0] <= '9';
}

static int test_lang_switch(void) {
  const char *en = tr(LANG_EN, STR_PLAY);
  const char *pl = tr(LANG_PL, STR_PLAY);
  const char *de = tr(LANG_DE, STR_PLAY);
  if (strcmp(en, "Enter") != 0) return 0;
  if (strcmp(pl, "Wejdź") != 0) return 0;
  if (strcmp(de, "Eintreten") != 0) return 0;
  if (strcmp(tr(LANG_EN, STR_APP), "Quaestio") != 0) return 0;
  return 1;
}

int main(void) {
  printf("host_smoke\n");
  ok(test_i18n(), "i18n all strings");
  ok(test_bank(), "question bank");
  ok(test_ranks(), "ranks");
  ok(test_una(), "una");
  ok(test_nota(), "nota");
  ok(test_alia(), "alia");
  ok(test_alia_keeps_una(), "alia keeps una");
  ok(test_unique_questions(), "unique questions");
  ok(test_load_sanitizes(), "load sanitizes");
  ok(test_walk_and_wrong(), "leave / conferred rank");
  ok(test_full_unique_game(), "12 correct");
  ok(test_wrong_lock(), "wrong answer");
  ok(test_save_load(), "save/load");
  ok(test_finish_and_date(), "finish / date");
  ok(test_lang_switch(), "language");
  if (fails) {
    fprintf(stderr, "%d test(s) failed\n", fails);
    return 1;
  }
  printf("host_smoke: OK  (min bank %d / level)\n", questions_min_count());
  return 0;
}
