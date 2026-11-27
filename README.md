# Aria-Reborn

> *An adventure to build the strongest chess engine I can.*

Aria-Reborn is an ongoing project to develop a custom chess engine from scratch in C++, exploring board representations, move generation algorithms, search techniques, and modern evaluation architectures (such as NNUE).

---

## 📌 Current Progress

### 1. Board Representation (`source/board/`)
- Exploring array-based representations (`std::array<char, 64>` and 8x8 matrices) mapping squares to piece identifiers (`P/N/B/R/Q/K` for White, `p/n/b/r/q/k` for Black, and `.` for empty squares).
- Building the foundation for piece tracking and square occupancy checks.

### 2. Move Generation (`source/Move Generation/`)
- Core `Move` structure encoding source (`from`) and target (`to`) square coordinates.
- Piece-specific move validation logic:
  - **Pawns**: Single-square push, initial double-step, and diagonal capture mechanics.
  - **Knights**: L-shape leap verification and capture/empty target validation.
  - **Sliding Pieces**: Bishop and slider movement logic in progress.

### 3. UCI Protocol (`source/UCI/`)
- Initial skeleton for standard Universal Chess Interface (UCI) communication to allow interaction with external chess GUIs and tournament managers.

### 4. Research & References (`knowledge sources/`)
- Curated collection of academic literature and theses studying chess engine architecture, search optimization, and evaluation:
  - *Oliver Graf* — Chess evaluation & reinforcement learning methods
  - *Aga Rubin* — Search algorithms and engine design
  - *Igor Podsechin* — Position evaluation and tree search

---

## 📂 Repository Structure

```
Aria-Reborn/
├── knowledge sources/     # Reference papers and theses
├── source/
│   ├── board/             # Board representation experiments
│   ├── Move Generation/   # Move generation and validation logic
│   └── UCI/               # UCI protocol implementation
├── NNUE Exp/              # Experiments with Neural Network evaluation
├── Research/              # Notes and design explorations
├── tests/                 # Unit tests & perft validation
└── README.md
```

---

## 🗺️ Roadmap & Next Steps

- [ ] Complete pseudo-legal move generation for all pieces (Rooks, Queens, Kings).
- [ ] Implement legal move filtering (check validation, pin detection, en passant, castling).
- [ ] Add **Perft** (Performance Test) suite to verify move generator correctness and speed.
- [ ] Expand the **UCI** protocol handler (`uci`, `isready`, `position`, `go`).
- [ ] Implement Minimax / Alpha-Beta search with Quiescence search and iterative deepening.
- [ ] Explore transition to **Bitboards** for high-performance move generation.
- [ ] Design and train an **NNUE** evaluation network.
