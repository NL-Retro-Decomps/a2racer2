# Plan

Where the project stands and what is next. History is in git.

## State

- **`spel.dat`, the race:** almost all functions are byte-identical; [progress/PROGRESS.md](progress/PROGRESS.md) has the count. What is
  left are near misses. `DirectInputCreateA` (0x43e1c0) is library code (DINPUT.LIB) and is not counted.
- **`menu.dat`, the menus:** started in `src/menu/` (`src/menu/check.sh`). It has the same structure and shares `C:\work\winlib\` with `spel.dat`. Its function lists are in
  `data/menu_*.tsv`.
- **The port** plays the whole game, on Linux and in the browser. It is an engine of its own, written from the research, and does not use
  `src/`.
- **Compiler:** Visual C++ 5.0 as first released, under Wine ([COMPILER.md](COMPILER.md); the options are in
  [MATCHING.md](MATCHING.md), section 1).

## Checks

| check | proves |
|---|---|
| `tools/check.sh` | every function that was byte-identical still is |
| `port/README.md`, "Regression runs" | the port still finishes the stages on its own |

## What is left

1. The near misses of `spel.dat`. The [progress page](https://nl-retro-decomps.github.io/a2racer2/progress/SPELPROGRESS.HTML) shows how
   many instructions of each differ.
2. The compiler options that are still open, and which build `winlib` came from: question 62 in
   [open-questions.md](research/open-questions.md).
3. `menu.dat`.
4. The port's differences from the original: "Known gaps" in [port/README.md](../port/README.md).

## The near misses on the grind machine

On one's own computer: `grind run spel:0xADDR` (the settings are in `grind.toml`); it uploads nothing. On the server: `grind submit`, `grind status`, `grind pull`.
The six functions that were open on 2027-01-01 were sent there. Open since: `in_reach` in `spel.dat`, `handle_special_animation` in `menu.dat`.

- A job on the server holds the whole `spel.dat` or `menu.dat`, and so does what a volunteer gets. The owner decided to allow that for the project's own grind machine;
  whoever gets volunteer rights for `a2racer2` receives those files. `grind submit --no-volunteers` keeps a job on the server.
- The grind machine opens a pull request with a finished job's best find (`--no-pr`: not for that job). Read it before merging: fewer rows can also come from code that computes something else.
- An hour each on one computer gave nothing for `in_reach` and `handle_special_animation` (session 99).
- `rotate_around_y` was matched with the source of Vakantie Racer, a later version of this engine ([MATCHING.md](MATCHING.md), section 8). The best forms of the others are in session 100 of the discoveries.
- `drive_player_2` and `calc_top_speed` were matched by following the compiler's scheduler in an emulator (session 101 of the discoveries). For `in_reach` it gave no answer yet.
- For `handle_special_animation` it showed what is missing: `x` declared before `y`, and `x` and `y` weighing more than `midx` when the registers are handed out (end of session 101). Which C++ does that is open.
- The matches of session 99 came from other ideas, not from more tries: variables shared or split per scope, a wrong variable hidden by swapped stack slots, and two
  exits with a label each. Look for such a thing before starting a long run.
