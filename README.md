# ElectrostatiC

An interactive 2D electrostatics simulation written in C99 using [raylib](https://www.raylib.com/).

## Features
- Place positive (`+e`) and negative (`-e`) point charges with left and right mouse clicks.
- Real-time Coulomb electric field vector grid with intensity heatmap coloring.
- Interactive cursor electric field probe (`M`) and pairwise electrostatic force vectors (`F`).
- Scientific notation component readouts (`Space`), brightness adjustment (`+` / `-`), undo/redo (`Ctrl+Z` / `Ctrl+Y`), and reset (`R`).

## Build & Run
```bash
make        # Build build/electrostatic
make run    # Build and launch simulation
make test   # Run standalone physics & formatting unit tests
```
