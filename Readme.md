# BIBD Re-keying Simulator (Thesis Chapter 3)

[cite_start]This C++ project is an implementation of the concepts described in Chapter 3 of the thesis, "Study on Application of Combinatorial Design in Wireless Sensor Networks"[cite: 1].

[cite_start]Chapter 3, "Re-keying using Balanced Incomplete Block Design", provides a theoretical analysis to calculate the number of re-keying messages (Ω) required after ejecting nodes from a network structured as a Balanced Incomplete Block Design (BIBD).

## Project Goal

This program demonstrates the chapter's findings by:
1.  [cite_start]**Simulating** a sensor network based on a BIBD structure (mapping elements to keys and blocks to nodes ).
2.  **Algorithmically Finding** the minimal re-keying set (a Set Cover problem) when nodes are ejected.
3.  [cite_start]**Theoretically Calculating** the expected size of this set using the formulas derived in Chapter 3 (e.g., Theorem 3.6 [cite: 1562][cite_start], Corollary 3.16 [cite: 1665]).

The simulation's output will show that the size of the algorithmically found set matches the size predicted by the theoretical formulas, thus validating the chapter's conclusions.

## How to Build and Run

```bash
make install
./bin/rekey_sim
