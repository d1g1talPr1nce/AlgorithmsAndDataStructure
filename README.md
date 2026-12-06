<div align="center">

```
 ┌───────────────────────────────────────────────┐
 │                                               │
 │      ⟁   A L G O R I T H M S   &             │
 │          D A T A   S T R U C T U R E S        │
 │                                               │
 └───────────────────────────────────────────────┘
```

<br>

![Language](https://img.shields.io/badge/language-C-00599C?style=for-the-badge&logo=c&logoColor=white)
![Standard](https://img.shields.io/badge/standard-C11-0d1117?style=for-the-badge)
![Status](https://img.shields.io/badge/status-in%20progress-6e40c9?style=for-the-badge)
![Dependencies](https://img.shields.io/badge/dependencies-none-2ea043?style=for-the-badge)

</div>

---

## ◈ About

This repository is a collection of fundamental data structures and algorithms
implemented **from scratch in C**: no third-party libraries and no abstractions
that would hide what is really going on.

It started as a set of university coursework assignments, but its real purpose
goes deeper: to understand **how data lives in memory**, how it is created,
how it moves, and how it disappears.

> Every `malloc` is a promise. Every `free` is that promise kept.

---

## ◈ Structure Map

| Symbol | Structure | Directory | Principle | Status |
|:---:|---|---|---|:---:|
| ⟳ | **Finite State Automaton** | [`FSA/`](./FSA) | Classifies input by moving through a finite set of states | ✦ |
| ▦ | **Vector** (dynamic array) | [`Vektor/`](./Vektor) | Contiguous block of memory with geometric capacity growth | ✦ |
| ⛓ | **Linked List** | `LinkedList/` | Nodes connected by pointers, memory scattered across the heap | ✦ |
| ▲ | **Heap** | `Heap/` | Complete binary tree stored in an array, governed by the heap invariant | ✦ |
| ⑂ | **Binary Tree** | `BinaryTree/` | Recursive hierarchy of nodes with ordered keys | ✦ |
| ⌗ | **Hash Function** | `HashFunction/` | Maps an infinite set of keys into a finite space | ✦ |

<sub>✦ implemented &nbsp;·&nbsp; ◌ in progress</sub>

---

## ◈ Asymptotic Complexity

| Structure | Access | Search | Insert | Delete |
|---|:---:|:---:|:---:|:---:|
| Vector | $\mathcal{O}(1)$ | $\mathcal{O}(n)$ | $\mathcal{O}(1)^{*}$ | $\mathcal{O}(n)$ |
| Linked List | $\mathcal{O}(n)$ | $\mathcal{O}(n)$ | $\mathcal{O}(1)$ | $\mathcal{O}(1)^{\dagger}$ |
| Heap | $\mathcal{O}(1)^{\ddagger}$ | $\mathcal{O}(n)$ | $\mathcal{O}(\log n)$ | $\mathcal{O}(\log n)$ |
| Binary Search Tree | — | $\mathcal{O}(\log n)$ / $\mathcal{O}(n)$ | $\mathcal{O}(\log n)$ / $\mathcal{O}(n)$ | $\mathcal{O}(\log n)$ / $\mathcal{O}(n)$ |
| Hash Table | — | $\mathcal{O}(1)$ / $\mathcal{O}(n)$ | $\mathcal{O}(1)$ / $\mathcal{O}(n)$ | $\mathcal{O}(1)$ / $\mathcal{O}(n)$ |
| FSA | — | $\mathcal{O}(n)$ in input length | — | — |

<sub>
* amortized &nbsp;·&nbsp;
† given a pointer to the node &nbsp;·&nbsp;
‡ min / max only &nbsp;·&nbsp;
A / B = average / worst case
</sub>

---

## ◈ Topology

```mermaid
graph TD
    P[("Memory")] --> S["Contiguous memory"]
    P --> N["Non-contiguous memory"]
    P --> A["Abstract model"]

    S --> V["▦ Vector"]
    S --> H["▲ Heap"]

    N --> L["⛓ Linked List"]
    N --> B["⑂ Binary Tree"]

    A --> F["⟳ State Automaton"]
    A --> X["⌗ Hash Function"]

    V -. "underlying array" .-> H
    X -. "key distribution" .-> V
```

---

## ◈ Repository Layout

```
Algorithms-DataStructures/
│
├── FSA/            ⟳  finite state automaton
├── Vektor/         ▦  dynamic array
├── LinkedList/     ⛓  linked list
├── Heap/           ▲  binary heap
├── BinaryTree/     ⑂  binary tree
├── HashFunction/   ⌗  hash function
│
└── README.md
```

---

## ◈ Build & Run

```bash
# clone
git clone https://github.com/d1g1talPr1nce/Algortimy-DatoveStruktury.git
cd Algortimy-DatoveStruktury/Vektor

# compile with strict warnings
gcc -std=c11 -Wall -Wextra -pedantic -g *.c -o vector

# run
./vector
```

### ⌬ Memory Checks

```bash
# detect leaks and invalid memory access
valgrind --leak-check=full --show-leak-kinds=all ./vector

# alternative: compiler sanitizers
gcc -std=c11 -g -fsanitize=address,undefined *.c -o vector
```

---

## ◈ Principles

```
 ◆  No external libraries          – C standard library only
 ◆  Every allocation has an owner  – and the owner is responsible for freeing it
 ◆  No undefined behavior          – verified with sanitizers and Valgrind
 ◆  Edge cases first               – empty structure, single element, overflow
 ◆  Understanding before speed     – make it correct, then make it fast
```

---

<div align="center">

```
· · ·  ⟁  · · ·
```

<sub>Crafted by <b>d1g1talPr1nce</b> &nbsp;·&nbsp; University &nbsp;·&nbsp; 2026</sub>

<sub><i>A structure is a frozen algorithm. An algorithm is a structure in motion.</i></sub>

</div>
