![Terminal of Truth](assets/banner.png)

# Terminal of Truth

Terminal of Truth is a detective game that runs entirely in the terminal.
The player examines evidence, interrogates witnesses, and accuses one of
five suspects. After the accusation, the program works through the proof
using mathematical logic: universal statements are attacked with
counterexamples, existential claims are confirmed by finding instances,
and the case is settled by proof by cases.

## How it works

The prologue sets the case: Professor Raka's laptop is stolen from Lab 3
on a Friday afternoon. The main menu offers: 1 lab info, 2 examine
evidence (9 items: door card log, two CCTV feeds, Wi-Fi log, emergency
door sensor, searched backpacks, etc.), 3 interrogate witnesses (3
questions each), 4 accuse a suspect, 0 quit.

The key moment: the Wi-Fi drops at 16.48, exactly when the emergency door
sensor fires. Anyone whose recorded timeline cannot explain being outside
that 40-second window is the thief. The game ends on any accusation and
prints the full proof; a wrong accusation prints the proof under the
header "Belum tepat". All in-game text is Indonesian.

## Build and run

Any C compiler with a C99 standard library (gcc shown).

```
gcc main.c -o terminal-of-truth
./terminal-of-truth        # Linux / macOS
.\terminal-of-truth.exe    # Windows
```

Input is numeric menu choices only; invalid input re-prompts; EOF exits.

## Project structure

| Path             | Purpose                                    |
|------------------|--------------------------------------------|
| `main.c`         | Single-file game: story data, menu, proof engine |
| `assets/banner.png` | README banner                            |

## Notes

- Written in C99, standard library only, no dependencies.
- Single-case design; no progress saving.
- In-game text is in Indonesian.
