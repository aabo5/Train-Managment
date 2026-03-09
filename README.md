# 🚂 Train Loading Management System

A terminal-based **Train Loading Management System** written in C. This program simulates the loading and unloading of materials onto train wagons using **doubly linked lists** for both wagon and material management.

> Built as a systems programming project demonstrating dynamic memory management, linked list data structures, and file I/O in C.

---

## ✨ Features

| Feature | Description |
|---|---|
| **Dynamic Wagon Management** | Wagons are automatically created when needed and removed when empty |
| **Material Loading** | Load materials to the first available wagon or a specific wagon |
| **Material Unloading** | Unload materials from any wagon or a specific one |
| **Weight Tracking** | Each wagon enforces a maximum weight capacity (1000 kg) |
| **File Persistence** | Save and load train status to/from a text file |
| **Train Status Display** | View the full state of the train and all loaded materials |

---

## 📁 Project Structure

```
Train-Management-System/
├── include/               # Header files
│   ├── train.h            #   Train struct & operations
│   ├── wagon.h            #   Wagon struct & operations
│   ├── material.h         #   Material type definition
│   ├── file_ops.h         #   File I/O operations
│   └── utils.h            #   Utility functions
├── src/                   # Source files
│   ├── main.c             #   Entry point & menu loop
│   ├── train.c            #   Train management logic
│   ├── wagon.c            #   Wagon operations
│   ├── material.c         #   Material display
│   ├── file_ops.c         #   Save/load to file
│   └── utils.c            #   Helper utilities
├── data/                  # Sample data
│   └── train_status.txt   #   Example train state file
├── docs/                  # Documentation
│   └── Documentation.pdf  #   Full project documentation
├── Makefile               # Build configuration
├── LICENSE                # MIT License
└── README.md
```

---

## 🛠️ Build & Run

### Prerequisites

- **GCC** (MinGW on Windows, or any standard GCC installation)
- **Make** (GNU Make)

### Compile

```bash
make
```

### Run

```bash
make run
```

### Clean build files

```bash
make clean
```

---

## 🎮 Usage

When you run the program, you'll see an interactive menu:

```
=== Train Loading Management System ===
1.  Load train status from file
2.  Load material, starting from the first suitable wagon
3.  Load material to specific wagon
4.  Unload material, starting from the first suitable wagon
5.  Unload material from specific wagon
6.  Display train status
7.  Display materials status
8.  Empty train
9.  Save train status to file
10. Exit
Select an option:
```

### Material Types

| Material | Weight |
|---|---|
| Large Box | 200 kg |
| Medium Box | 150 kg |
| Small Box | 100 kg |

Each material type has a stock of **50 units**. Each wagon has a maximum capacity of **1000 kg**.

---

## 📄 Data File Format

The train state is saved in a simple text format (`data/train_status.txt`):

```
TRAIN:T123:2              → Train ID : Wagon Count
MATERIALS:3               → Number of material types
M:Large Box:200.00:50:0   → Name : Weight : Quantity : Loaded
WAGON:1:1000.00:1000.00   → ID : Max Weight : Current Weight
L:Small Box               → Loaded material in wagon
```

---

## 🏗️ Architecture

```
┌─────────────────────────────────────────────────┐
│                    main.c                       │
│              (Menu & Program Flow)              │
├─────────┬──────────┬──────────┬────────┬────────┤
│ train.c │ wagon.c  │material.c│file_ops│ utils  │
│ (Train  │ (Wagon   │(Material │  .c    │  .c    │
│  Mgmt)  │  Mgmt)   │ Display) │(File   │(Helper)│
│         │          │          │  I/O)  │        │
└─────────┴──────────┴──────────┴────────┴────────┘

Data Structures:
  Train ──→ Wagon ⇄ Wagon ⇄ Wagon ⇄ ...     (doubly linked list)
                │
                ▼
           LoadedMaterial ⇄ LoadedMaterial     (doubly linked list)
```

---

## 📝 License

This project is licensed under the [MIT License](LICENSE).
