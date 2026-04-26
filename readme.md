# Deterministic Turing Machine Simulator

## Operational Summary
A lightweight, fault-tolerant C++ simulator that models deterministic Turing Machine logic. The system ingests external state-transition rules, dynamically manages a tape memory structure, and processes input strings through strict state-evaluation logic until reaching a terminal state. 

## Tech Stack
* **Language:** C++11 (Standard Template Library)
* **Core Concepts:** Object-Oriented Programming (OOP), Dynamic Memory Management, File I/O Parsing, Deterministic State Machines.

## System Architecture

The architecture is explicitly decoupled into two primary operational classes to ensure data integrity and execution stability:

1. **`file_parser` (Data Ingestion & Normalization):**
   * Acts as a preliminary ETL layer for the machine's instruction set.
   * Safely opens and reads external `.txt` instruction files.
   * Strips out operational noise (blank lines, comments denoted by `/`, and spaces) to prevent ingestion errors.
   * Packages validated 5-tuple transition instructions (State, Symbol, New State, New Symbol, Direction) into a multi-dimensional vector for the execution engine.

2. **`tum_tape` (Execution Engine & State Management):**
   * Manages a dynamic `std::vector<char>` to represent the infinite tape, ensuring memory-safe boundaries without manual pointer allocation or memory leaks.
   * Executes continuous state evaluation based on the loaded instruction set.
   * **Fail-Safe Mechanism:** Includes a hard-coded iteration ceiling to detect infinite loops or missing transition logic, forcing a graceful rejection rather than a system hang.

## Execution Parameters

### Compilation
Compile the source code using standard `g++` or any C++11 compliant compiler:
```bash
g++ brianAriasTM.cpp -o turing_simulator