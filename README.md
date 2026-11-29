<div align="center">

# No Pair, No Gain

**Console-Based Memory Match Game in C**

*FOCP-I Mini Project | B.Tech CSE (Section F) | Team WINCHESTERS*

</div>

---

## Overview

**No Pair, No Gain** is a terminal-based Memory Match game written in standard C where players flip hidden (`*`) grid tiles to uncover and match pairs of numbers in as few moves as possible.

## Key Features

- **Interactive Start Menu:** Switch between Easy mode, Hard mode, Best Scores, or Exit.
- **Two Difficulty Levels:**
  - **Easy (`3x3`):** 4 matching pairs (`1` to `4`) and 1 unpaired tile (`9`).
  - **Hard (`4x4`):** 8 matching pairs (`1` to `8`).
- **Randomized Board Generation:** Uses `srand(time(NULL))` and `rand()` so every game produces a new grid layout.
- **Input Validation:** Verifies row/column coordinates and prevents selecting tiles that are already open.
- **Session Best-Score Tracking:** Records pairs matched, total moves taken, and lowest moves across replays.

## Screenshots

<div align="center">

<img src="screenshots/mainMenu.png" alt="Start Menu Screen" width="420">
<img src="screenshots/matchFound.png" alt="Gameplay Turn Screen" width="420">
<br>
<img src="screenshots/highScore.png" alt="Best Scores Screen" width="420">

</div>

## Project Structure

```text
Project_Memory_Match/
├── docs/
│   └── FOCP_I_Memory_Match_Documentation-v4.docx
├── screenshots/
│   ├── highScore.png
│   ├── mainMenu.png
│   └── matchFound.png
├── src/
│   └── main.c
├── .gitignore
└── README.md
```

## Compile and Run

From the repository root (`Project_Memory_Match`):

```bash
gcc -Wall src/main.c -o src/game
./src/game.exe
```

<details>
<summary><strong>Linux / macOS Note</strong></summary>
<br>
<code>src/main.c</code> uses <code>system("cls")</code> for clearing the Windows terminal. Replace <code>system("cls")</code> with <code>system("clear")</code> before compiling on Linux or macOS.
</details>

## Team Members

<table>
  <thead>
    <tr>
      <th>S.No</th>
      <th>Name</th>
      <th>Roll No.</th>
      <th>Role / Contribution</th>
    </tr>
  </thead>
  <tbody>
    <tr>
      <td>1</td>
      <td><a href="https://github.com/manannjoshi">Manan Joshi</a></td>
      <td><code>26CSU227</code></td>
      <td>Shuffling logic, match checking, and GitHub repository</td>
    </tr>
    <tr>
      <td>2</td>
      <td><a href="https://github.com/ayaank2301-dev">Ayaan Khan</a></td>
      <td><code>26CSU405</code></td>
      <td>Board printing function, input validation, and turn reset</td>
    </tr>
    <tr>
      <td>3</td>
      <td><a href="https://github.com/ranjanraunak882-coder">Raunak Ranjan</a></td>
      <td><code>26CSU242</code></td>
      <td>Move/pair tracking, screen clearing flow, testing, and report</td>
    </tr>
  </tbody>
</table>
