# LO21 Project - Simplified Genetic Algorithm

## Project structure
- `include/`: header files.
- `src/individu.c`, `src/population.c`: implementation of the algorithms described in `algorithmes.md` for individuals and populations.
- `src/main.c`: main program and command-line argument handling.
- `src/utils/`:
    - `utils.c`: random number generation, power calculation and memory swapping.
    - `individual_utils.c`: basic individual list operations and quality functions (`f1`, `f2`).
    - `population_utils.c`: basic population list operations.

## Build and run

### Linux / macOS
```sh
make
make run
make clean
```

### Windows (MinGW)
```powershell
mingw32-make
mingw32-make run
mingw32-make clean
```

## Command-line options
```sh
./genetic_simulation [--size N] [--select R] [--generations N] [--function f1|f2] [--seed S] [--verbose] [--help]
```

Example:
```sh
./genetic_simulation --size 100 --select 0.5 --generations 50 --seed 123
```