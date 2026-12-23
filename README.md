# PocketBook Verse Pro Color — Quaestio

**Quaestio** is an original examination quiz for the **PocketBook Verse Pro Color (B300)**. Built with InkView / SDK 6. Other PocketBook models are untested — use at your own risk.

The default language is **English**. Polish and German can be switched in the Language menu.

Launch shows the Sableworks logo, then the Quaestio logo, then the menu.

## Download

**[Download the latest release](https://github.com/Sableworks/pocketbook-verse-pro-quaestio/releases/latest)** — ZIP with `quaestio.app` and `quaestio.png`, ready for your PocketBook. No build tools required.

(GitHub does not allow uploading bare `.app` files, so the binary ships inside a ZIP.)

## Install on device

1. Download the ZIP from the [latest release](https://github.com/Sableworks/pocketbook-verse-pro-quaestio/releases/latest) and unzip it.
2. Connect the PocketBook via USB (PC Link / mass storage).
3. Copy `quaestio.app` **and** `quaestio.png` to `applications/` on device storage (`/mnt/ext1/applications/`).
4. **Disconnect USB** (important — with PC Link active, apps often cannot see files).
5. Launch **Quaestio** from the applications menu.

Home saves a sitting in progress. The next launch offers **Resume**. Language, question memory, stats, and the roll of honour live in `/mnt/ext1/.quaestio.ini`.

## How it plays

Twelve questions, each harder than the last. A short summons names the rank you sit for, then you seal an answer. After questions 3 and 9 a rank is conferred and kept. Home does not throw the sitting away.

The play screen keeps the question plus A–D and three helps. The roll of ranks opens when you tap the rank line. Nota stays on the same question as a margin note. Changing A–D uses a partial refresh so the panel does not flash the whole page.

| Help | What it does |
| --- | --- |
| **Nota** | One line of context. The answer is still yours to find |
| **Una** | One wrong answer is struck |
| **Alia** | This question is set aside; another of the same step appears |

Leave to keep the rank you already hold. A wrong answer returns you to the last conferred rank. Miss before question 3 and you leave as **Discipulus**.

Ranks, in order: **Discipulus**, **Scholaris**, **Baccalaureus**, **Magister**, **Doctor**.

The question bank has **20+ unique items per step** (hundreds in total), in all three languages. The game avoids recently used questions so a new sitting is not the same twelve items.

## Controls

| Action | Gesture / key |
| --- | --- |
| Choose A–D | Tap an answer, or **◄ / ►** |
| Seal | **Seal** button, or **OK** |
| Helps | Tap Nota / Una / Alia |
| Leave | **Leave**, or **Back** |
| Hall | **Menu** (progress is saved) |
| Exit app | **Home** |

## Build from source (optional)

Only needed if you want to modify or rebuild the app. End users should use the [prebuilt release](https://github.com/Sableworks/pocketbook-verse-pro-quaestio/releases/latest).

The Docker image is the PocketBook ARM toolchain (`SDK-B300` 6.8). On Apple Silicon, force `linux/amd64`.

If you already built `pb-rsvp-builder` for another Sableworks PocketBook app, reuse that image:

```bash
python3 scripts/gen_questions.py

docker run --rm --platform linux/amd64 -v "$(pwd):/project" pb-rsvp-builder \
  -c 'mkdir -p build && cd build && cmake -DCMAKE_TOOLCHAIN_FILE=/SDK/share/cmake/arm_conf.cmake .. && cmake --build .'
```

First-time image (downloads the SDK):

```bash
docker build --platform linux/amd64 -t pb-rsvp-builder .
```

Output: `build/quaestio.app` and `build/quaestio.png`.

## Host tests (optional)

Game logic (ranks, helps, languages, question bank) without InkView:

```bash
python3 scripts/gen_questions.py
cc -O2 -Wall -o tests/host_smoke tests/host_smoke.c game.c i18n.c questions.c && ./tests/host_smoke
```

## Credits

Made by Mateusz Blumensztajn ([Sableworks](https://github.com/Sableworks)).
