# Go Engine 9x9 – Semester Project

This repository contains the implementation of a custom game engine for the board game Go (9x9 format), written in C++. The engine was developed iteratively, with each phase introducing new algorithms and optimizations (Minimax, Alpha-Beta Pruning, MCTS) to maximize tactical strength in real-time.

## Repository Structure & Versions

**Important Note:** This repository serves as a timeline of the engine's evolution.
* **Branches:** The project is divided into several branches based on the core architecture being tested.
* **Commit History:** Almost every commit represents a distinct, fully functional version of the engine. To review the progression from naive algorithms to advanced heuristic searches, please explore the commit history or switch between branches.

## Compilation

A `Makefile` is included to streamline the build process on systems with `g++`.

To compile the most performant version of the engine, simply run:
```bash
make
```

## Integration with Sabaki

The engine communicates via the standard **GTP (Go Text Protocol)**, making it fully compatible with modern graphical interfaces like **Sabaki**.

**Setup Instructions:**
1. Open Sabaki and navigate to: **File** -> **Engines** -> **Manage Engines...**
2. Click **Add** and fill in the details:
   * **Name:** My Go AI (or any preferred name)
   * **Path:** Select the compiled binary file (e.g., `engine.exe`).
3. Start a new game via **File** -> **New** and assign the engine to either the Black or White player.
