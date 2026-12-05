# 🎄 Advent of Code in C
 
My solutions to the [Advent of Code](https://adventofcode.com/) puzzles, written in C.
 
Each day of the challenge has its own folder containing the solution and the puzzle input.
 
## Repository structure
 
```
.
├── day_1/
│   ├── main.c       # Solution for day 1
│   └── input.txt    # Puzzle input for day 1 (not committed)
├── day_2/
│   ├── main.c
│   └── input.txt
├── ...
└── README.md
```
 
| File        | Description                                   |
|-------------|-----------------------------------------------|
| `main.c`    | Solution for the day's puzzle (part 1 and 2)  |
| `input.txt` | Your puzzle input for that day (git-ignored)  |
 
## Requirements
 
- A C compiler (`gcc` or `clang`)
- A Unix-like shell (Linux, macOS, or WSL on Windows)
 
## Building and running
 
Go into the folder of the day you want to run, compile, and run:
 
```bash
cd day_1
gcc -Wall -Wextra -O2 -o main main.c
./main
```
 
The program reads `input.txt` from the current directory, so run it from inside the day's folder.
 
To build and run every day in one go:
 
```bash
for d in day_*/; do
    echo "=== ${d%/} ==="
    (cd "$d" && gcc -Wall -Wextra -O2 -o main main.c && ./main)
done
```
 
## Progress
 
| Day | Part 1 | Part 2 |
|-----|:------:|:------:|
| 1   | ⭐     | ⭐     |
| 2   | ⭐     | ⭐     |
| 3   | ⭐     | ⭐     |
| 4   | ⭐     | ⬜     |
| 5   | ⬜     | ⬜     |
 
Replace ⬜ with ⭐ as you solve each part.
 
## Puzzle inputs
 
Puzzle inputs are not included in this repository: Advent of Code asks participants not to publish them, so `input.txt` is listed in `.gitignore`.
 
To run a solution, log in to [Advent of Code](https://adventofcode.com/), copy your own input for that day, and save it as `input.txt` in the matching `day_x` folder.
 
## License
 
Solutions are free to use. Puzzles and inputs belong to [Advent of Code](https://adventofcode.com/) by Eric Wastl.
