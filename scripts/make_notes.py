#!/usr/bin/env python3
"""Build one-line Nota glosses that hint at the topic without naming the answer."""
from __future__ import annotations

import re

# (needles in EN/PL/DE question, EN note, PL note, DE note)
# More specific topics first.
TOPICS = [
    (("chemical symbol", "atomic number", "symbol chemiczny", "chemisches symbol", "ordnungszahl"),
     "The table of elements follows atomic number, not the English spelling of the name.",
     "Układ okresowy idzie za liczbą atomową, nie za polską pisownią nazwy.",
     "Das Periodensystem folgt der Ordnungszahl, nicht der deutschen Schreibweise."),
    (("capital", "stolic", "hauptstadt"),
     "The seat of government is not always the largest or most famous city.",
     "Siedziba władz nie zawsze jest największym ani najsłynniejszym miastem.",
     "Der Regierungssitz ist nicht immer die größte oder bekannteste Stadt."),
    (("who wrote", "who composed", "who painted", "who formulated", "who directed", "who sculpted",
      "who published", "painted", "wrote ", "philosopher", "astronomer", "mathematician",
      "physicist", "chemist", "artist", "chronicle",
      "kto napisa", "kto namalowa", "kto skomponowa", "kto wyreżyser", "namalowa",
      "wer schrieb", "wer malte", "wer komponierte", "wer drehte", "philosoph"),
     "Match the work to the author's language, period, and usual form.",
     "Dopasuj dzieło do języka, epoki i zwykłej formy autora.",
     "Ordnen Sie das Werk Sprache, Epoche und üblicher Form des Urhebers zu."),
    (("in which year", "which year", "w którym roku", "in welchem jahr"),
     "Place the event among neighbouring treaties, battles, or reforms of the same generation.",
     "Umieść wydarzenie wśród pobliskich traktatów, bitew lub reform tej samej epoki.",
     "Ordnen Sie das Ereignis benachbarten Verträgen, Schlachten oder Reformen derselben Zeit zu."),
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
    (("vitamin", "scurvy", "witamin", "szkorbut", "skorbut"),
     "Name the nutrient by the illness that appears when it is missing.",
     "Nazwij składnik po chorobie, która zjawia się, gdy go brakuje.",
     "Benennen Sie den Nährstoff nach der Krankheit, die bei Mangel entsteht."),
    (("chess", "szach", "schach"),
     "Read the piece by how it moves, not by how valuable it looks.",
     "Czytaj figurę po tym, jak się rusza, nie po tym, jak cennie wygląda.",
     "Lesen Sie die Figur an ihrer Gangart, nicht an ihrem Wert allein."),
    (("piano", "guitar", "instrument", "keys", "strun", "saiten", "klawisz", "taste"),
     "Count the usual concert form, then set aside rare variants.",
     "Licz zwykłą formę koncertową, a rzadkie odmiany odłóż na bok.",
     "Zählen Sie die übliche Konzertform und lassen Sie seltene Varianten beiseite."),
    (("how many", "ile ", "wie viele"),
     "Count the usual modern form, not a rare variant.",
     "Licz zwykłą współczesną postać, nie rzadki wariant.",
     "Zählen Sie die übliche heutige Form, nicht eine seltene Variante."),
    (("planet", "ocean", "river", "continent", "planeta", "ocean", "rzeka", "kontynent",
      "planet", "ozean", "fluss", "kontinent"),
     "Compare size, position, and the neighbouring bodies named in the answers.",
     "Porównaj wielkość, położenie i sąsiednie obiekty z odpowiedzi.",
     "Vergleichen Sie Größe, Lage und die in den Antworten genannten Nachbarn."),
    (("sport", "olympic", "tennis", "golf", "football", "soccer", "hockey",
      "sport", "olimp", "tenis", "piłk", "hokej", "sportart", "olymp", "fußball"),
     "Place the term in the rules of that game, not in everyday speech.",
     "Umieść termin w przepisach tej gry, nie w codziennej mowie.",
     "Ordnen Sie den Begriff den Regeln dieses Spiels zu, nicht der Alltagssprache."),
    (("mammal", "reptile", "animal", "bird", "insect", "whale", "bee", "fruit", "moon of",
      "ssak", "gad", "zwierzę", "ptak", "owad", "wieloryb", "pszczo", "owoc", "księżyc",
      "säugetier", "reptil", "tier", "vogel", "insekt", "wal", "biene", "frucht", "mond"),
     "Sort the creature by body plan and young, not by where it happens to live.",
     "Sortuj stworzenie po budowie ciała i młodych, nie po miejscu, gdzie akurat żyje.",
     "Ordnen Sie das Wesen nach Körperbau und Nachwuchs, nicht nach dem Wohnort."),
    (("language", "poem", "haiku", "word '", "język", "wiersz", "słowo",
      "sprache", "gedicht", "wort "),
     "Trace the word or form to the language that first used it in this sense.",
     "Poprowadź słowo albo formę do języka, który pierwszy użył jej w tym sensie.",
     "Führen Sie Wort oder Form auf die Sprache zurück, die sie zuerst so gebrauchte."),
    (("organ", "insulin", "blood", "bone", "heart", "narząd", "krew", "kość", "serce",
      "organ", "blut", "knochen", "herz"),
     "Name the tissue by the substance it makes or the work it does.",
     "Nazwij tkankę po substancji, którą wytwarza, albo po pracy, którą wykonuje.",
     "Benennen Sie das Gewebe nach dem Stoff, den es bildet, oder nach seiner Arbeit."),
    (("gas", "oxygen", "breathe", "boiling", "celsius", "element", "formula", "stand for",
      "abbreviation", " si unit", "unit of", "unit measures", "particle", "prime number",
      "mineral", "metal", "discovered", "invent", "cpu", "dna", "ph value", "pencil",
      "periodic table", "richter", "relativity", "isotope", "amino", "meissner",
      "paradox", "conjecture", "synthesized", "heliocentric", "supernova", "constellation",
      "notation", "library", "sun's core", "produces its energy",
      "gaz", "tlen", "oddych", "wrzen", "celsjusz", "pierwiast", "wzór", "oznacza",
      "jednostk", "odkry", "wynalaz",
      "gas", "sauerstoff", "atm", "siede", "celsius", "formel", "steht für",
      "einheit", "entdeckt", "erfand"),
     "Use the schoolroom definition, then check the units named in the question.",
     "Użyj szkolnej definicji, potem sprawdź jednostki podane w pytaniu.",
     "Nutzen Sie die Schuldefinition und prüfen Sie dann die genannten Einheiten."),
    (("colour", "color", "primary", "kolor", "barw", "farbe", "grundfar"),
     "Stay with the painter's primaries, not the light primaries of a screen.",
     "Zostań przy barwach podstawowych malarza, nie przy barwach światła na ekranie.",
     "Bleiben Sie bei den Grundfarben der Malerei, nicht bei den Lichtfarben eines Bildschirms."),
    (("season", "spring", "summer", "winter", "autumn", "pora roku", "wiosna", "lato",
      "jahreszeit", "frühling", "sommer"),
     "Follow the northern calendar named in the question, one step at a time.",
     "Idź za kalendarzem północnym z pytania, krok po kroku.",
     "Folgen Sie dem im Fragetext genannten nördlichen Kalender, Schritt für Schritt."),
    (("pyramid", "temple", "ruins", "ancient", "castle", "cathedral",
      "piramid", "świątyn", "ruiny", "antyczn", "zamek", "katedr",
      "pyramide", "tempel", "ruinen", "antik", "burg", "dom"),
     "Place the monument by the culture that built it, not by a modern nickname.",
     "Umieść zabytek przy kulturze, która go wzniosła, nie przy współczesnym przydomku.",
     "Ordnen Sie das Denkmal der Kultur zu, die es baute, nicht einem modernen Beinamen."),
    (("country", "nation", "kingdom", "republic", "kraj", "państw", "land", "staat"),
     "Match the clue to the modern state, even if the older name is more famous.",
     "Dopasuj wskazówkę do współczesnego państwa, nawet jeśli starsza nazwa jest słynniejsza.",
     "Ordnen Sie den Hinweis dem heutigen Staat zu, auch wenn der ältere Name bekannter ist."),
    (("city", "town", "hosted", "miasto", "stadt"),
     "Separate the city named in the clue from a larger neighbour that often steals the fame.",
     "Oddziel miasto ze wskazówki od większego sąsiada, który często przejmuje sławę.",
     "Trennen Sie die genannte Stadt von einem größeren Nachbarn, der oft den Ruhm nimmt."),
    (("book", "novel", "play", "opera", "symphony", "fairy", "tale",
      "książk", "powieść", "sztuk", "opera", "baśń",
      "buch", "roman", "stück", "oper", "märchen"),
     "Match the work to its form first: poem, play, novel, opera, or tale.",
     "Najpierw dopasuj dzieło do formy: wiersz, sztuka, powieść, opera czy baśń.",
     "Ordnen Sie das Werk zuerst der Form zu: Gedicht, Stück, Roman, Oper oder Märchen."),
    (("king", "queen", "emperor", "president", "first woman", "space",
      "król", "cesarz", "prezydent", "kobiet", "kosmos",
      "könig", "kaiser", "präsident", "frau", "weltraum"),
     "Place the ruler in the right century before you weigh the names.",
     "Umieść władcę we właściwym stuleciu, zanim zaczniesz ważyć nazwiska.",
     "Ordnen Sie den Herrscher dem richtigen Jahrhundert zu, bevor Sie die Namen wägen."),
    (("myth", "god", "goddess", "legend", "mit", "bóg", "bogini", "legenda",
      "mythos", "gott", "göttin", "sage"),
     "Keep the pantheon straight: Greek, Roman, and Norse names are not interchangeable.",
     "Pilnuj panteonu: imiona greckie, rzymskie i nordyckie nie są wymienne.",
     "Halten Sie das Pantheon auseinander: griechische, römische und nordische Namen sind nicht austauschbar."),
    (("film", "movie", "directed", "film", "wyreżyser", "kino"),
     "Match the film to the director's country and decade, not to a later remake.",
     "Dopasuj film do kraju i dekady reżysera, nie do późniejszego remake'u.",
     "Ordnen Sie den Film Land und Jahrzehnt der Regie zu, nicht einem späteren Remake."),
    (("mountain", "lake", "island", "desert", "sea", "góra", "jezioro", "wyspa", "pustyn", "morze",
      "berg", "see", "insel", "wüste", "meer"),
     "Use the map: neighbouring lands and waters usually settle the name.",
     "Użyj mapy: sąsiednie lądy i wody zwykle rozstrzygają nazwę.",
     "Nutzen Sie die Karte: Nachbarländer und Gewässer entscheiden meist den Namen."),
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
    en = "Set the four answers beside the exact wording of the question."
    pl = "Zestaw cztery odpowiedzi z dokładnym brzmieniem pytania."
    de = "Stellen Sie die vier Antworten neben den genauen Wortlaut der Frage."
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
