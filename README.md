# Sports Equipment Inspection System

CS212 - Data Structures, Final Project (Project Idea 140), Team 140

The equipment officer of a sports club or a university gym uses this console program to keep track of the equipment, send equipment for inspection, save the condition found and undo a wrong inspection.

| Structure | Role in the program |
|---|---|
| Binary Search Tree | Equipment lookup by ID |
| Circular Queue | Equipment awaiting inspection |
| Singly Linked List | Equipment condition records |
| Stack | Recent inspection results (undo) |

Sorting and searching: Insertion Sort sorts the condition records by condition, then Binary Search finds a condition and shows every record that has it.

## Team members

| Name | University ID | Section | Part |
|---|---|---|---|
| Mazen Taher Mohamed Ibrahim Elsayed Aboelnasr | 200081711 | E1 | Queue (`inspectqueue.h`) |
| RAJAA S. A. ABUSHAABAN | 200087078 | E1 | Linked list (`conditions.h`) |
| Mariam Mohamed Yassin Rabaa | 200087962 | E2 | Stack (`results.h`) |
| Sarah Sayed Mohamed Abdel-Naby Abdel Fattah Taha | 200086624 | E2 | Sorting and searching (`sortsearch.h`), documentation |
| Esraa Saber Abdelbary Ali | 200083263 | E1 | BST (`equipment.h`) |
| Abdelrahman Mohamed Hamdy Mohamed | 200065724 | E2 | Testing |

## Files

| File | Contents |
|---|---|
| `Source_Code/equipment.h` | BST: insert, search, delete, inorder / preorder / postorder |
| `Source_Code/conditions.h` | Linked list: insert at end, delete, search, display |
| `Source_Code/inspectqueue.h` | Circular queue: enqueue, dequeue, front, size, isEmpty, isFull |
| `Source_Code/results.h` | Stack: push, pop, peek, size, isEmpty, isFull |
| `Source_Code/sortsearch.h` | Insertion Sort and Binary Search by condition |
| `Source_Code/main.cpp` | Menu, input checks and the rules that connect the structures |
| `Tests/` | Test input files, saved outputs and `test_cases.md` |
| `Report/` | Project report |
| `Screenshots/` | Program screenshots and code images |

## How to compile and run

Visual Studio: open `SportsEquipmentInspection.sln`, choose `x64` and `Debug` or `Release`, then Build and run. The program is created in `out\x64\Debug\` or `out\x64\Release\`.

Any other C++ compiler: `g++ -std=c++17 Source_Code/main.cpp -o SportsEquipmentInspection`

## Menu

| Option | Feature | Structure |
|---|---|---|
| 1 | Add equipment | BST |
| 2 | Search equipment by ID | BST |
| 3 | Update equipment name/type | BST |
| 4 | Delete equipment | BST (checks queue, list, stack) |
| 5 | Show all equipment (sorted by ID) | BST |
| 6 | Show inorder / preorder / postorder | BST |
| 7 | Send equipment for inspection | Queue + BST |
| 8 | Inspect next equipment | Queue, List, Stack, BST |
| 9 | Show next in line | Queue |
| 10 | Show inspection queue | Queue |
| 11 | Show all condition records | Linked List |
| 12 | Show records of one equipment | Linked List |
| 13 | Delete a condition record | Linked List (checks stack) |
| 14 | Show recent results | Stack |
| 15 | Show latest result | Stack |
| 16 | Undo last inspection | Stack, List, Queue, BST |
| 17 | Sort records by condition | Insertion Sort |
| 18 | Search records by condition | Binary Search |
| 19 | Summary | All |
| 0 | Exit | |

## Rules between the structures

1. Only equipment that exists in the BST can be sent for inspection.
2. The same equipment cannot be in the queue twice, and a full queue refuses new equipment.
3. Equipment waiting in the queue cannot be deleted.
4. Equipment that has a result in the stack, or still has condition records, cannot be deleted.
5. A record whose result is still in the stack cannot be deleted directly. It is removed only by undo.
6. Undo is refused when the queue is full or the equipment is already waiting in the queue.
7. Because of rules 4 and 5, an old undo can never change new equipment that reuses a deleted ID.
8. When the last record of an inspected equipment item is deleted, its status goes back to Available.

## Input rules

- A number must be the whole line (for example `17abc`, `17.5`, `1 2` and very long numbers are refused). Spaces after the number are fine.
- IDs must be positive.
- Names, types and inspector names are one word with letters only (max 20). They are saved in one form, for example `fOOTBALL` becomes `Football`.
- The condition must be Good, Fair or Damaged (any letter case).
- At the end of input (EOF) the program exits safely.

## Running the tests

Build the Debug version, then run each test from the project folder, for example:

```
out\x64\Debug\SportsEquipmentInspection.exe < Tests\test1_bst_input.txt
```

The real output of each test is saved next to its input as `testN_<topic>_output.txt`. `Tests/test_cases.md` lists every case.

## Limitations

- Fixed sizes: the queue holds 5 items, the stack 5 results and the list 10 records.
- When the stack is full, the oldest result is dropped and can no longer be undone.
- Names, types and inspector names are one word only.
- Only three conditions: Good, Fair and Damaged.
- The BST is not balanced, so IDs added in sorted order make it slow (like a list).
- Data is not saved to a file. Everything is lost when the program closes.
