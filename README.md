# Cambodia Administrative Structure - General Tree Implementation

A comprehensive implementation of Cambodia's administrative hierarchy using a general tree data structure in C. This project models the country's four-level administrative system and provides efficient operations for navigation, search, and management.

## Table of Contents
- [Overview](#overview)
- [Administrative Structure](#administrative-structure)
- [Features](#features)
- [Installation](#installation)
- [Usage](#usage)
- [Operations](#operations)
- [Performance](#performance)
- [Examples](#examples)
- [Contributing](#contributing)

## Overview

This project implements Cambodia's administrative structure as a general tree, providing realistic operations for government administration, citizen services, and geographic information systems. The implementation supports both English and transliterated Khmer administrative names with official ID codes.

### Key Components
- **General Tree Structure**: Array-based children with parent pointers
- **Administrative Levels**: Country → Province → District → Commune → Village
- **Dual Identification**: Human-readable names + official administrative codes
- **Interactive Menu**: Command-line interface for all operations

## Administrative Structure

```
Cambodia (Root)
├── Phnom Penh (Capital)
│   ├── Chamkar Mon (Khan)
│   │   ├── Sangkat Toul Svay Prey I
│   │   │   ├── Phum Toul Svay Prey
│   │   │   └── Phum Boeng Keng Kong
│   │   └── Sangkat Tonle Bassac
│   ├── Daun Penh (Khan)
│   │   ├── Sangkat Phsar Kandal I
│   │   │   └── Phum Phsar Kandal
│   │   └── Sangkat Chey Chumneas
│   └── Prampir Meakkakra (Khan)
├── Siem Reap Province
│   ├── Siem Reap City (District)
│   │   ├── Sala Komraeuk (Commune)
│   │   │   ├── Phum Sala Komraeuk
│   │   │   └── Phum Wat Bo
│   │   └── Svay Dangkum (Commune)
│   └── Angkor Chum (District)
└── Battambang Province
```

## Features

### Core Operations
1. **List Children** - View all direct subordinate units
2. **Count Descendants** - Total units under any administrative level
3. **Find Parent** - Identify governing authority
4. **Path to Root** - Complete administrative hierarchy path
5. **Level Listing** - All units at specific administrative level
6. **Search by Name/ID** - Find units using names or official codes
7. **Reparent Subtree** - Administrative restructuring support

### Design Features
- **Memory Safe**: Proper allocation/deallocation with bounds checking
- **Unicode Ready**: Supports Khmer script (with proper encoding)
- **Scalable**: Handles up to 50 children per node
- **Error Handling**: Graceful failure modes with clear messages

## Installation

### Prerequisites
- GCC compiler or compatible C compiler
- Standard C library

### Compilation
```bash
gcc GeneralTree.c -o GeneralTree
```

### Alternative (if using build tasks)
```bash
# Using configured build task
Ctrl+Shift+P → "Tasks: Run Build Task"
```

## Usage

### Running the Program
```bash
./GeneralTree
```

### Interactive Menu
The program provides a menu-driven interface:

```
=== Cambodia Administrative Tree Operations ===
1. List children of administrative unit
2. Count descendants of administrative unit
3. Find parent of administrative unit
4. Show path to root
5. List all units at specific level
6. Search by name
7. Search by ID
8. Reparent subtree (move unit)
9. Display entire tree structure
0. Exit
```

## Operations

### 1. List Children
**Purpose**: View all direct subordinate administrative units
```c
// Example: List all Khan under Phnom Penh
Input: "Phnom Penh"
Output: Chamkar Mon, Daun Penh, Prampir Meakkakra
```

### 2. Count Descendants
**Purpose**: Calculate total administrative units under any level
```c
// Example: Count all units under Siem Reap Province
Input: "Siem Reap Province"
Output: 6 descendants (2 districts + 2 communes + 2 villages)
```

### 3. Find Parent
**Purpose**: Identify the governing authority
```c
// Example: Find parent of a Sangkat
Input: "Sangkat Toul Svay Prey I"
Output: Parent is "Chamkar Mon"
```

### 4. Path to Root
**Purpose**: Show complete administrative hierarchy
```c
// Example: Administrative path for a village
Input: "Phum Phsar Kandal"
Output: Phum Phsar Kandal → Sangkat Phsar Kandal I → Daun Penh → Phnom Penh → Cambodia
```

### 5. Level Listing
**Purpose**: List all units at specific administrative level
```c
// Example: All communes/sangkats (Level 3)
Input: Level 3
Output: All Sangkats and Communes across Cambodia
```

### 6. Search Operations
**Purpose**: Find administrative units by name or official ID
```c
// Search by name
Input: "Sangkat Toul Svay Prey I"
Output: Found with ID "PP0101"

// Search by ID
Input: "SR0101"
Output: Found "Sala Komraeuk"
```

### 7. Reparent Subtree
**Purpose**: Administrative restructuring (move units between parents)
```c
// Example: Move a Sangkat to different Khan
Move: "Sangkat Toul Svay Prey I"
To: "Daun Penh"
Result: Administrative reorganization completed
```

## Performance

### Time Complexity
- **O(1)**: Parent access, child count, level checking
- **O(k)**: List children, reparent (k = number of children)
- **O(h)**: Path to root (h = tree height, max 5)
- **O(n)**: Search, count descendants, level listing (n = total nodes)

### Space Complexity
- **Per node**: ~150 bytes (fixed-size structure)
- **Total**: O(n) linear in number of administrative units
- **Scalability**: Supports Cambodia's ~1,600+ administrative units

### Cache Performance
- Array-based children for efficient iteration
- Fixed-size strings eliminate pointer dereferencing
- Parent pointers provide direct upward navigation

## Examples

### Sample Administrative Codes
```
KH          - Cambodia (Country)
PP          - Phnom Penh (Capital)
PP01        - Chamkar Mon Khan
PP0101      - Sangkat Toul Svay Prey I
PP010101    - Phum Toul Svay Prey

SR          - Siem Reap Province  
SR01        - Siem Reap City District
SR0101      - Sala Komraeuk Commune
SR010101    - Phum Sala Komraeuk
```

### Common Use Cases

#### Government Administration
```bash
# Find all districts in a province
Operation: List Children → "Siem Reap Province"

# Calculate administrative workload
Operation: Count Descendants → "Phnom Penh"

# Verify chain of command
Operation: Path to Root → "Phum Wat Bo"
```

#### Citizen Services
```bash
# Locate administrative office
Operation: Search by Name → "Sangkat Phsar Kandal I"

# Find governing authority
Operation: Find Parent → "Phum Toul Svay Prey"
```

#### Emergency Response
```bash
# List all affected communes
Operation: Level Listing → Level 3

# Calculate total affected villages
Operation: Count Descendants → "Siem Reap City"
```

## Project Structure

```
GeneralTree.c
├── Data Structures
│   ├── AdminNode (main structure)
│   └── Administrative level constants
├── Core Operations
│   ├── Tree management (create, add, free)
│   ├── Navigation operations
│   └── Search operations
├── Administrative Operations
│   ├── List children
│   ├── Count descendants
│   ├── Find parent
│   ├── Path to root
│   ├── Level listing
│   ├── Reparent subtree
│   └── Search by name/ID
└── User Interface
    ├── Interactive menu
    ├── Input handling
    └── Display functions
```

## Contributing

### Development Guidelines
1. **Maintain hierarchy**: Respect Cambodia's administrative structure
2. **Preserve performance**: Keep operations within documented complexity
3. **Memory safety**: Use proper bounds checking and cleanup
4. **Unicode support**: Handle Khmer script appropriately

### Adding New Features
- Administrative unit validation
- Geographic coordinate integration
- Population data support
- Multi-language name support

## License

This project is intended for educational purposes, demonstrating general tree data structures through real-world administrative modeling.

## Acknowledgments

- Cambodia's Ministry of Interior for administrative structure reference
- Algorithm 3 coursework requirements
- General tree data structure principles

---

**Author**: Algorithm 3 Student  
**Course**: Data Structures and Algorithms  
**Focus**: General Tree Implementation with Real-World Applications
