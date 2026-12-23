#include "i18n.h"

#include "questions.h"

static const char *T[STR_COUNT][N_LANGS] = {
  {"Quaestio", "Quaestio", "Quaestio"},
  {"Twelve questions. Three helps. Five ranks.",
   "Dwanaście pytań. Trzy pomoce. Pięć rang.",
   "Zwölf Fragen. Drei Hilfen. Fünf Ränge."},
  {"made by Mateusz Blumensztajn (Sableworks)",
   "made by Mateusz Blumensztajn (Sableworks)",
   "made by Mateusz Blumensztajn (Sableworks)"},
  {"Enter", "Wejdź", "Eintreten"},
  {"Resume", "Wznów", "Fortsetzen"},
  {"Language", "Język", "Sprache"},
  {"How to play", "Jak grać", "So wird gespielt"},
  {"Roll of honour", "Tablica", "Ehrentafel"},
  {"Exit", "Wyjście", "Beenden"},
  {"Back", "Wstecz", "Zurück"},
  {"Continue", "Dalej", "Weiter"},
  {"Hall", "Atrium", "Halle"},
  {"OK", "OK", "OK"},
  {"Yes", "Tak", "Ja"},
  {"No", "Nie", "Nein"},
  {"Leave", "Odejdź", "Gehen"},
  {"Leave with this rank?",
   "Odejść z tą rangą?",
   "Mit diesem Rang gehen?"},
  {"Leave as Discipulus?",
   "Odejść jako Discipulus?",
   "Als Discipulus gehen?"},
  {"Seal this answer?",
   "Pieczętować tę odpowiedź?",
   "Diese Antwort siegeln?"},
  {"Well answered.", "Dobra odpowiedź.", "Gut geantwortet."},
  {"Not so.", "Nie tak.", "Nicht so."},
  {"The examination is complete.",
   "Egzamin zakończony.",
   "Die Prüfung ist vollendet."},
  {"DOCTOR", "DOCTOR", "DOCTOR"},
  {"You leave as", "Odchodzisz jako", "Sie gehen als"},
  {"You hold", "Masz rangę", "Sie halten"},
  {"The true answer was",
   "Prawdziwa odpowiedź to",
   "Die wahre Antwort war"},
  {"No names yet. Sit the examination.",
   "Brak wpisów. Podejdź do egzaminu.",
   "Noch keine Namen. Legen Sie die Prüfung ab."},
  {"Nota", "Nota", "Nota"},
  {"Una", "Una", "Una"},
  {"Alia", "Alia", "Alia"},
  {"A note from the margin",
   "Nota z marginesu",
   "Eine Randbemerkung"},
  {"Quaestio %d of 12", "Quaestio %d z 12", "Quaestio %d von 12"},
  {"Sitting for", "Zdajesz na", "Sie prüfen für"},
  {"Held so far", "Dotąd", "Bisher"},
  {"A rank is conferred.", "Nadano rangę.", "Ein Rang wird verliehen."},
  {"This rank stays yours if a later answer fails.",
   "Ta ranga zostaje, nawet jeśli później się pomylisz.",
   "Dieser Rang bleibt Ihnen, auch wenn eine spätere Antwort fällt."},
  {"Let us see…", "Sprawdźmy…", "Sehen wir…"},
  {"Ranks", "Rangi", "Ränge"},
  {"Sittings: %d", "Podejścia: %d", "Prüfungen: %d"},
  {"Best: question %d", "Najlepiej: pytanie %d", "Beste: Frage %d"},
  {"Doctors: %d", "Doctores: %d", "Doctores: %d"},
  {"Answer 12 questions, each harder than the last.\n\n"
   "A, B, C, D — choose one, then seal it.\n\n"
   "Helps (once each):\n"
   "• Nota — a line of context; the answer is still yours to find\n"
   "• Una — one wrong answer is struck\n"
   "• Alia — this question is set aside; another of the same step appears\n\n"
   "Ranks: Discipulus, Scholaris, Baccalaureus, Magister, Doctor.\n"
   "Scholaris is kept after question 3. Baccalaureus is named after question 6.\n"
   "Magister is kept after question 9.\n"
   "Leave to keep the rank you already hold.\n"
   "A wrong answer returns you to the last conferred rank.\n\n"
   "Tap the rank line to open the full roll.\n"
   "Home saves the sitting — you can resume later.\n\n"
   "Hardware: ◄ ► choose  ·  OK seal  ·  Back leave  ·  Menu hall  ·  Home exit",
   "Odpowiedz na 12 coraz trudniejszych pytań.\n\n"
   "A, B, C, D — wybierz, potem zapieczętuj.\n\n"
   "Pomoce (każda raz):\n"
   "• Nota — linijka kontekstu; odpowiedź nadal znajdujesz sam\n"
   "• Una — skreśla jedną błędną odpowiedź\n"
   "• Alia — to pytanie odchodzi; przychodzi inne z tego samego stopnia\n\n"
   "Rangi: Discipulus, Scholaris, Baccalaureus, Magister, Doctor.\n"
   "Scholaris zostaje po pytaniu 3. Baccalaureus pada po pytaniu 6.\n"
   "Magister — po pytaniu 9.\n"
   "Odejście zostawia rangę, którą już masz.\n"
   "Błąd cofa do ostatniej nadanej rangi.\n\n"
   "Stuknij linię rangi, żeby otworzyć cały zwój.\n"
   "Home zapisuje egzamin — możesz wrócić.\n\n"
   "Przyciski: ◄ ► wybór  ·  OK pieczęć  ·  Back odejście  ·  Menu atrium  ·  Home koniec",
   "Beantworten Sie 12 immer schwerere Fragen.\n\n"
   "A, B, C, D — wählen, dann siegeln.\n\n"
   "Hilfen (jeweils einmal):\n"
   "• Nota — eine Zeile Kontext; die Antwort finden Sie selbst\n"
   "• Una — eine falsche Antwort wird gestrichen\n"
   "• Alia — diese Frage tritt zurück; eine andere derselben Stufe erscheint\n\n"
   "Ränge: Discipulus, Scholaris, Baccalaureus, Magister, Doctor.\n"
   "Scholaris bleibt nach Frage 3. Baccalaureus wird nach Frage 6 genannt.\n"
   "Magister nach Frage 9.\n"
   "Gehen behält den Rang, den Sie schon halten.\n"
   "Eine falsche Antwort führt zum letzten verliehenen Rang zurück.\n\n"
   "Tippen Sie auf die Rangzeile für die ganze Rolle.\n"
   "Home speichert die Prüfung — Sie können fortsetzen.\n\n"
   "Tasten: ◄ ► wählen  ·  OK siegeln  ·  Zurück gehen  ·  Menü Halle  ·  Home beenden"},
  {"English", "English", "English"},
  {"Polski", "Polski", "Polski"},
  {"Deutsch", "Deutsch", "Deutsch"},
  {"New sitting", "Nowe podejście", "Neue Prüfung"},
  {"Set aside the current sitting?",
   "Odłożyć bieżące podejście?",
   "Die laufende Prüfung beiseitelegen?"},
  {"Seal", "Pieczęć", "Siegeln"},
  {"Leave this sitting? Progress is saved.",
   "Opuścić to podejście? Postęp zostanie zapisany.",
   "Diese Prüfung verlassen? Der Stand wird gespeichert."},
  {"The examination begins", "Egzamin się zaczyna", "Die Prüfung beginnt"}
};

const char *tr(int lang, int id) {
  if (lang < 0 || lang >= N_LANGS) lang = LANG_EN;
  if (id < 0 || id >= STR_COUNT) return "";
  return T[id][lang];
}

const char *lang_name(int lang) {
  if (lang == LANG_PL) return "Polski";
  if (lang == LANG_DE) return "Deutsch";
  return "English";
}
