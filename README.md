![Terminal of Truth](assets/banner.png)

# Terminal of Truth

Terminal of Truth is a detective game that runs entirely in the terminal.
The player examines evidence, interrogates witnesses, and accuses one of
five suspects. After the accusation, the program works through the proof
using mathematical logic: universal statements are attacked with
counterexamples, existential claims are confirmed by finding instances,
and the case is settled by proof by cases.

## Build and run

Any C compiler with a C99 standard library (gcc shown).

```
git clone https://github.com/mawannnn/Terminal-of-truth.git
gcc main.c -o terminal-of-truth
./terminal-of-truth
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
