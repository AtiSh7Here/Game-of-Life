# Engineering Laboratory Equipment Manager

## Project overview
A beginner-level, menu-driven C++ program for maintaining a small inventory of engineering laboratory equipment. It supports listing, adding, searching, issuing, returning, and marking equipment for repair.

## Learning concepts demonstrated
- Variables, data types, operators, and conditional statements
- `switch` and `do-while`
- User-defined functions
- Arrays and arrays of structures
- Strings and input validation
- Passing an array to functions and passing `count` by reference

This sample deliberately avoids classes and object-oriented programming. Records are stored in memory and reset when the program exits. File persistence is a possible extension after file handling has been taught.

## Requirements
A C++ compiler that supports standard C++ (for example, g++).

## Compile
```bash
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp -o equipment_manager
```

## Run
Linux/macOS:
```bash
./equipment_manager
```
Windows (MinGW):
```powershell
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp -o equipment_manager.exe
.\equipment_manager.exe
```

## Menu features
1. Display all equipment
2. Add a new equipment record
3. Search by equipment ID
4. Issue equipment
5. Return equipment
6. Mark equipment for repair
0. Exit

## Sample data
The program starts with three fictional sample records:
- 101 — Digital Multimeter
- 102 — Oscilloscope Probe
- 103 — Breadboard

## Known limitations
- Records are held in memory and are not saved after exit.
- The program tracks total and available quantities but does not record individual borrowers or due dates.
- It uses a fixed maximum capacity of 100 records.
- Marking an item for repair is a simple status flag; it does not maintain a repair history.

## Repository contents
- `main.cpp`: source code
- `REPORT.pdf`: sample IEEE-style project paper
- `docs/flowchart.txt`: text description of the program flow
- `tests/test-cases.md`: sample test plan and expected outcomes
- `VLOG_SCRIPT.md`: suggested demonstration outline and narration
