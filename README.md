# First-Order Logic Inference Engine

A C++ implementation of a resolution-based theorem prover for First-Order Logic (FOL) with full clausification pipeline and set-of-support strategy.

## Overview

This project implements a complete inference engine capable of proving theorems in First-Order Logic using resolution refutation. It includes a full clausification pipeline that converts arbitrary FOL formulas into Conjunctive Normal Form (CNF) and applies resolution with the set-of-support strategy for efficient proof search.

## Features

- **Complete FOL Syntax Support**
  - Predicates with n-ary arguments
  - Variables and constants
  - Functions (Skolem functions)
  - Logical connectives: negation (¬), conjunction (∧), disjunction (∨), implication (→)
  - Quantifiers: universal (∀) and existential (∃)

- **Clausification Pipeline**
  - Implication elimination
  - Negation normalization (De Morgan's laws)
  - Variable standardization
  - Skolemization (existential quantifier elimination)
  - Universal quantifier removal
  - CNF conversion via distribution

- **Resolution Prover**
  - Unification algorithm with occur check
  - Binary resolution
  - Set-of-support strategy to focus search
  - Refutation-based theorem proving

- **Interactive Interface**
  - Add facts and rules manually
  - Query the knowledge base
  - Pre-loaded classic examples (Socrates, family relations, animals)
  - West's criminal problem implementation

## Architecture

### Core Components

- **`logica.h`**: Defines the FOL syntax tree structure
  - Term hierarchy (Variables, Constants, Functions)
  - Formula hierarchy (Predicates, Negation, Conjunction, Disjunction, Implication, Quantifiers)
  - Literals and Clauses

- **`clausificacion.h/cpp`**: Implements the clausification algorithm
  - Step-by-step conversion from FOL to CNF
  - Handles all logical transformations
  - Generates clause sets ready for resolution

- **`motor_inferencia.h/cpp`**: Resolution-based inference engine
  - Unification with substitution management
  - Clause resolution
  - Set-of-support strategy implementation
  - Refutation proof procedure

- **`main.cpp`**: Interactive command-line interface

## Building and Running

### Prerequisites
- C++11 or higher
- Standard C++ compiler (g++, clang++, MSVC)

### Compilation
```bash
g++ -std=c++11 main.cpp motor_inferencia.cpp clausificacion.cpp -o inference_engine
```

### Execution
```bash
./inference_engine
```

## Usage Examples

### Example 1: Socrates is Mortal

**Knowledge Base:**
```
Humano(socrates)
∀x (Humano(x) → Mortal(x))
```

**Query:**
```
Mortal(socrates)
```

**Result:** TRUE

### Example 2: West's Criminal Problem

**Knowledge Base:**
```
1. ∀x,y,z (Americano(x) ∧ Arma(y) ∧ Vende(x,y,z) ∧ Hostil(z) → Criminal(x))
2. ∀x (Misil(x) ∧ Tiene(Nono,x) → Vende(West,x,Nono))
3. ∀x (Enemigo(x,America) → Hostil(x))
4. ∀x (Misil(x) → Arma(x))
5. Tiene(Nono, M1)
6. Misil(M1)
7. Americano(West)
8. Enemigo(Nono, America)
```

**Query:**
```
Criminal(West)
```

**Result:** TRUE

The system proves that West is a criminal through a series of resolution steps.

## How It Works

### Clausification Process

1. **Eliminate Implications**: Convert `A → B` to `¬A ∨ B`
2. **Move Negations Inward**: Apply De Morgan's laws and quantifier negation rules
3. **Standardize Variables**: Rename bound variables to avoid conflicts
4. **Skolemize**: Replace existential quantifiers with Skolem functions/constants
5. **Remove Universal Quantifiers**: Drop ∀ (all variables become implicitly universal)
6. **Distribute OR over AND**: Convert to CNF using distributive law

### Resolution Algorithm

1. Negate the query and add to knowledge base
2. Apply set-of-support strategy:
   - Keep query-derived clauses in "support set"
   - Resolve support clauses with base clauses
   - Resolve support clauses with each other
3. Generate resolvents through unification
4. If empty clause `[]` is derived → Query is TRUE
5. If no new clauses can be generated → Query is FALSE

### Set-of-Support Strategy

The engine uses a focused search strategy that prioritizes:
- Recently generated clauses
- Clauses derived from the query negation
- Resolution between support and base clauses

This significantly reduces the search space compared to naive resolution.

## Menu Options

```
1. Add simple fact
2. Add rule (implication)
3. View knowledge base
4. Perform query
5. Load examples
6. Load West case
7. Clear knowledge base
0. Exit
```

## Implementation Details

- **Memory Management**: Uses C++ smart pointers (`shared_ptr`) for automatic memory management
- **Unification**: Implements Robinson's unification algorithm with occur check
- **Substitution**: Tracks variable bindings during unification
- **Clause Deduplication**: Prevents redundant clauses in the knowledge base

## Limitations

- Maximum iteration limit (default: 1000) to prevent infinite loops
- No optimization for large knowledge bases
- Basic clause selection (could be enhanced with heuristics)
- Text-based interface only

## Future Enhancements

- Add equality reasoning
- Implement subsumption checking
- Add proof tree visualization
- Support for answer extraction with bindings
- Performance optimizations (indexing, better clause selection)
- GUI interface

## References

- Russell, S. & Norvig, P. "Artificial Intelligence: A Modern Approach"
- Robinson, J.A. "A Machine-Oriented Logic Based on the Resolution Principle" (1965)
- Chang, C.L. & Lee, R.C. "Symbolic Logic and Mechanical Theorem Proving" (1973)

## License

This project is provided for educational purposes.
