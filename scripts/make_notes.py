#!/usr/bin/env python3
"""Build one-line Nota glosses that hint at the topic without naming the answer."""
from __future__ import annotations

import re

# (needles in EN question, EN note, PL note, DE note)
TOPICS = [
    (("capital", "stolic", "hauptstadt"),
     "The seat of government is not always the largest or most famous city.",
     "Siedziba władz nie zawsze jest największym ani najsłynniejszym miastem.",
     "Der Regierungssitz ist nicht immer die größte oder bekannteste Stadt."),
    (("who wrote", "who composed", "who painted", "who formulated", "kto napisa", "wer schrieb", "wer malte"),
     "Match the work to the author's language, period, and usual form.",
     "Dopasuj dzieło do języka, epoki i zwykłej formy autora.",
     "Ordnen Sie das Werk Sprache, Epoche und üblicher Form des Urhebers zu."),
    (("in which year", "which year", "w którym roku", "in welchem jahr"),
     "Place the event among neighbouring treaties, battles, or reforms of the same generation.",
     "Umieść wydarzenie wśród pobliskich traktatów, bitew lub reform tej samej epoki.",
     "Ordnen Sie das Ereignis benachbarten Verträgen, Schlachten oder Reformen derselben Zeit zu."),
    (("chemical symbol", "atomic number", "symbol chemiczny", "chemisches symbol", "ordnungszahl"),
     "The table of elements follows atomic number, not the English spelling of the name.",
     "Układ okresowy idzie za liczbą atomową, nie za polską pisownią nazwy.",
     "Das Periodensystem folgt der Ordnungszahl, nicht der deutschen Schreibweise."),
    (("planet", "ocean", "river", "planeta", "ocean", "rzeka", "planet", "ozean", "fluss"),
     "Compare size, position, and the neighbouring bodies named in the answers.",
     "Porównaj wielkość, położenie i sąsiednie obiekty z odpowiedzi.",
     "Vergleichen Sie Größe, Lage und die in den Antworten genannten Nachbarn."),
    (("currency", "waluta", "währung"),
     "A country's money often keeps an older local name.",
     "Pieniądz kraju często zachowuje starszą, lokalną nazwę.",
     "Das Geld eines Landes behält oft einen älteren örtlichen Namen."),
    (("nobel",),
     "The award follows the field of the work, not later fame alone.",
     "Wyróżnienie idzie za dziedziną pracy, nie tylko za późniejszą sławą.",
     "Die Auszeichnung folgt dem Fach der Arbeit, nicht nur späterem Ruhm."),
    (("battle", "treaty", "peace of", "union of", "bitw", "traktat", "pokój", "unia", "schlacht", "frieden"),
     "Wars and treaties are dated by the campaign or the signing, not by later memory.",
     "Wojny i traktaty datuje się kampanią lub podpisaniem, nie późniejszą pamięcią.",
     "Kriege und Verträge datiert man nach Feldzug oder Unterzeichnung, nicht nach späterer Erinnerung."),
    (("organ", "insulin", "narząd", "organ"),
     "Name the tissue by the substance it makes or the work it does.",
     "Nazwij tkankę po substancji, którą wytwarza, albo po pracy, którą wykonuje.",
     "Benennen Sie das Gewebe nach dem Stoff, den es bildet, oder nach seiner Arbeit."),
    (("how many", "ile ", "wie viele"),
     "Count the usual modern form, not a rare variant.",
     "Licz zwykłą współczesną postać, nie rzadki wariant.",
     "Zählen Sie die übliche heutige Form, nicht eine seltene Variante."),
]


def _norm(s: str) -> str:
    return re.sub(r"\s+", " ", s).strip().lower()


def _contains_answer(note: str, answers: list[str]) -> bool:
    n = _norm(note)
    for a in answers:
        a = _norm(a)
        if len(a) >= 3 and a in n:
            return True
    return False


def notes_for(en_q: str, en_ans: list[str], pl_q: str, pl_ans: list[str],
              de_q: str, de_ans: list[str]) -> tuple[str, str, str]:
    blob = " ".join([en_q, pl_q, de_q]).lower()
    en = "Read the question for the field it belongs to, then weigh each answer against that field."
    pl = "Odczytaj dziedzinę pytania i zestaw z nią każdą odpowiedź."
    de = "Lesen Sie das Fach der Frage und prüfen Sie jede Antwort daran."
    for needles, e, p, d in TOPICS:
        if any(n in blob for n in needles):
            en, pl, de = e, p, d
            break
    # Never leak the keyed answer.
    if _contains_answer(en, en_ans):
        en = "Set the four answers beside the exact wording of the question."
    if _contains_answer(pl, pl_ans):
        pl = "Zestaw cztery odpowiedzi z dokładnym brzmieniem pytania."
    if _contains_answer(de, de_ans):
        de = "Stellen Sie die vier Antworten neben den genauen Wortlaut der Frage."
    return en, pl, de
