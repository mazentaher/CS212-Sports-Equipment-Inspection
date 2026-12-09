# Test Cases

Each test is a menu input file. Run it from the project folder, for example:

```
out\x64\Debug\SportsEquipmentInspection.exe < Tests\test1_bst_input.txt > Tests\test1_bst_output.txt
```

Every Actual Result below was checked against the saved `_output.txt` file.

## Test files

| File | Cases | What it covers |
|---|---|---|
| `test1_bst_input.txt` / `test1_bst_output.txt` | 1-10 | BST: empty tree, root only, duplicate ID, traversals, search, update, delete (leaf, one child, two children, root) |
| `test2_queue_input.txt` / `test2_queue_output.txt` | 11-20 | Circular queue: empty queue, one item, duplicate, full queue, front, FIFO inspection, wrap-around |
| `test3_records_input.txt` / `test3_records_output.txt` | 21-29 | Linked list: empty list, one record, full list (10), search, delete first/middle record, record in stack |
| `test4_stack_undo_input.txt` / `test4_stack_undo_output.txt` | 30-37 | Stack: empty stack, one result, peek, latest first, undo, undo refused, full stack drops the oldest |
| `test5_rules_input.txt` / `test5_rules_output.txt` | 38-44 | Rules between the structures and reusing a deleted ID |
| `test6_sort_search_input.txt` / `test6_sort_search_output.txt` | 45-51 | Insertion Sort and Binary Search by condition |
| `test7_validation_input.txt` / `test7_validation_output.txt` | 52-62 | Wrong input: letters, decimals, overflow, two words, empty line, very long line, wrong condition, letter case |
| `test8_eof_add_input.txt` / `test8_eof_add_output.txt` | 63 | End of input while adding equipment |
| `test9_eof_inspect_input.txt` / `test9_eof_inspect_output.txt` | 64 | End of input while inspecting |
| `test10_empty_input.txt` / `test10_empty_output.txt` | 65 | Empty input file |
| `test11_workflow_input.txt` / `test11_workflow_output.txt` | 66-68 | Full workflow: add, send, inspect (FIFO), undo, sort and search |

## All cases

| # | Test | Type | Input | Expected | Actual Result | Pass/Fail |
|---|---|---|---|---|---|---|
| 1 | Empty tree: show, traversals, search, delete | Edge | 5, 6, 2, 4 | Safe message, nothing changes | "No equipment yet." shown 4 times | Pass |
| 2 | Add the first equipment (root only) | Normal | 1, 50, Football, Soccer | Equipment added as Available | "Equipment 50 added. Status: Available" | Pass |
| 3 | Traversals with one element | Edge | 6 | All three traversals show 50 | Inorder: 50, Preorder: 50, Postorder: 50 | Pass |
| 4 | Duplicate ID refused | Edge | 1, 50 (after adding 30, 70, 20, 40, 60, 80) | Refused with a message | "Equipment ID 50 already exists. Duplicate IDs are not allowed." | Pass |
| 5 | Inorder, preorder and postorder | Normal | 6 | In: 20 30 40 50 60 70 80; Pre: 50 30 20 40 70 60 80; Post: 20 40 30 60 80 70 50 | Same as expected | Pass |
| 6 | Show all equipment sorted by ID | Normal | 5 | 7 items in ID order | Equipment 20 ... Equipment 80 in order | Pass |
| 7 | Search an existing ID | Normal | 2, 40 | Details of equipment 40 | "Equipment 40: Net \| Volleyball \| Available" | Pass |
| 8 | Search, update and delete a missing ID | Edge | 2, 99 / 3, 99 / 4, 99 | Not found message | "Equipment 99 not found." each time | Pass |
| 9 | Update name and type | Normal | 3, 30, Racquet, Squash, then 2, 30 | Name and type change, ID stays | "Equipment 30 updated (the ID cannot change)." then "Racquet \| Squash" | Pass |
| 10 | Delete a leaf, a node with one child, a node with two children and the root | Normal | 4, 20 / 4, 30 / 4, 70 / 4, 50, then 6 | All deleted; tree stays a correct BST | In: 40 60 80; Pre: 60 40 80; Post: 40 80 60 | Pass |
| 11 | Empty queue: inspect, front, display | Edge | 8, 9, 10 | Safe messages | "Queue Underflow! No equipment is waiting for inspection." and "No equipment is waiting for inspection." | Pass |
| 12 | Send equipment that is not in the BST | Integration | 7, 10 (before adding it) | Refused | "Equipment 10 not found. Add it first." | Pass |
| 13 | Queue with one item | Edge | 7, 10, then 10 | Position 1, size 1 | "Position: 1" and "Size: 1 / 5" | Pass |
| 14 | Same equipment sent twice | Edge | 7, 10 | Refused | "Equipment 10 is already waiting for inspection." | Pass |
| 15 | Fill the queue | Edge | 7 with 20, 30, 40, 50, then 10 | Queue shows 5 items and full | "Size: 5 / 5  (queue is full)" | Pass |
| 16 | Full queue refuses new equipment | Edge | 7, 60 | Refused, nothing changes | "Queue Overflow! The queue is full (5). Inspect some equipment first."; summary: Waiting 5, queue 5 / 5 (full) | Pass |
| 17 | Show the front | Normal | 9 | Oldest item (10) | "Next to inspect:   Equipment 10: Ball \| Soccer \| Waiting" | Pass |
| 18 | Inspect in FIFO order | Normal | 8, Good, Ali / 8, Damaged, Omar | 10 is inspected first, then 20 | "Record 1 saved: equipment 10 is Good." then "Record 2 saved: equipment 20 is Damaged." | Pass |
| 19 | Circular wrap-around | Edge | 7, 60 / 7, 10, then 10 | 60 goes to slot 0, 10 to slot 1 | "Equipment 60  (slot 0)", "Equipment 10  (slot 1)" | Pass |
| 20 | Inspect until empty | Normal | 8 five times, then 8 | Records 3-7 for 30, 40, 50, 60, 10; then underflow | Records 3-7 saved in FIFO order, then "Queue Underflow!"; all 6 items Inspected | Pass |
| 21 | Empty list: show, search, delete | Edge | 11, 12, 13 | Safe message | "No condition records yet." 3 times | Pass |
| 22 | List with one record | Edge | inspect 11, then 11 | One record, count 1 / 10 | "Record 1 \| Equipment 11 \| Good \| Inspector: Ali", "Count: 1 / 10" | Pass |
| 23 | Delete a record whose result is in the stack | Integration | 13, 1 | Refused | "Cannot delete: record 1 is in recent results. Use undo instead." | Pass |
| 24 | Records are added at the end | Normal | 9 more inspections, then 11 | Records 1-10 in inspection order | Records 1 to 10 in order, "Count: 10 / 10" | Pass |
| 25 | Full record list | Edge | 7, 11, then 8 | Inspection refused, 11 stays in the queue | "Cannot inspect: the record list is full (10). Delete an old record first."; queue still has 11 | Pass |
| 26 | Search records of one equipment | Normal | 12, 11 / 12, 99 | Records 1 and 6; none for 99 | Records 1 and 6 shown; "No records for equipment 99." | Pass |
| 27 | Delete the first record, then the same ID again | Normal | 13, 1 / 13, 1 | Deleted, then not found | "Record 1 deleted." then "Record 1 not found." | Pass |
| 28 | Inspection works again after a delete | Integration | 8, Good, Omar | Record 11 added at the end | "Record 11 saved: equipment 11 is Good." | Pass |
| 29 | Delete a middle record | Normal | 13, 6, then 12, 11 | Record 6 removed, record 11 left | "Record 6 deleted."; only record 11 for equipment 11 | Pass |
| 30 | Empty stack: show, peek, undo | Edge | 14, 15, 16 | Safe messages | "No recent inspection results." twice, "Nothing to undo." | Pass |
| 31 | One result and peek | Edge | inspect 1, then 14, 15 | Size 1; latest is record 1 | "Size: 1 / 5", "Latest result: Equipment 1 \| Record 1 \| Good" | Pass |
| 32 | Results shown latest first | Normal | inspect 2 and 3, then 14 | Record 3, 2, 1 | Record 3, Record 2, Record 1 | Pass |
| 33 | Undo the last inspection | Integration | 16, then 10, 11, 14, 2, 3 | Record 3 removed, 3 back in the queue as Waiting | "Undo done: record 3 removed, equipment 3 is back in the queue (Waiting)."; queue has 3; status Waiting | Pass |
| 34 | Undo refused: equipment already in the queue | Integration | 7, 3, then 16 | Refused, nothing changes | "Cannot undo: equipment 3 is already waiting in the queue." | Pass |
| 35 | Undo refused: queue is full | Integration | fill the queue, then 16, 15 | Refused; latest result unchanged | "Cannot undo: the inspection queue is full. Inspect some equipment first."; latest still Record 5 | Pass |
| 36 | Full stack drops the oldest result | Edge | 5 more inspections | Oldest result dropped with a message | "Results stack is full. The oldest result (Record 1) was dropped."; size 5 / 5 | Pass |
| 37 | Undo until empty | Normal | 16 six times | 5 undos, then nothing to undo | Records 10, 9, 8, 7, 6 removed; then "Nothing to undo."; queue 1 7 6 5 4 | Pass |
| 38 | Send equipment that does not exist | Integration | 7, 99 | Refused | "Equipment 99 not found. Add it first." | Pass |
| 39 | Delete equipment waiting in the queue | Integration | 7, 10, then 4, 10 | Refused | "Cannot delete: equipment 10 is waiting in the inspection queue." | Pass |
| 40 | Delete equipment with a result in the stack | Integration | inspect 10, then 4, 10 | Refused | "Cannot delete: equipment 10 has a result in recent results. Undo it first." | Pass |
| 41 | Delete equipment that still has records | Integration | result of 10 dropped from the stack, then 4, 10 | Refused | "Cannot delete: equipment 10 still has 1 condition record(s)." | Pass |
| 42 | Delete the last record, then the equipment | Integration | 13, 2 / 2, 10 / 4, 10 | Status back to Available, then deleted | "Equipment 10 has no records now. Status: Available", "Equipment 10 deleted." | Pass |
| 43 | Reuse a deleted ID | Integration | 1, 10, Bat, Cricket / 2, 10 / 12, 10 | New equipment 10 with no old records | "Equipment 10: Bat \| Cricket \| Available", "No records for equipment 10." | Pass |
| 44 | Old undo does not touch the new ID | Integration | 16, 16, then 5 | Undo changes only equipment 20; new 10 unchanged | "Undo done: record 7 removed, equipment 20 ...", then "Cannot undo: equipment 20 is already waiting in the queue."; 10 still Available | Pass |
| 45 | Sort and search with no records | Edge | 17, 18 | Safe message | "No condition records yet." twice | Pass |
| 46 | Sort and search with one record | Edge | 17 / 18, Good / 18, Fair | Found in 1 step; Fair not found | "Found: 1"; "No records with condition Fair." | Pass |
| 47 | Insertion Sort by condition | Normal | 17 (5 records) | Damaged, then Good; same order inside a condition | Records 2, 4 (Damaged), then 1, 3, 5 (Good) | Pass |
| 48 | Binary Search shows all matches | Normal | 18, Damaged / 18, Good | 2 Damaged records, 3 Good records | 2 steps, "Found: 2"; 1 step, "Found: 3" | Pass |
| 49 | Binary Search with no match | Edge | 18, Fair | Not found after the steps | 3 steps, then "No records with condition Fair." | Pass |
| 50 | Search with mixed letter case | Edge | 18, fAiR | Read as Fair and found | "Binary search for Fair:", "Found: 1" | Pass |
| 51 | Sorting does not change the list | Normal | 11 | List still in inspection order | Records 1 to 6 in order | Pass |
| 52 | Bad menu input | Edge | abc, 17abc, 17.5, "1 2", empty line, 99999999999 | Message each time, ask again | "Invalid number. Enter a whole number (up to 9 digits):" 6 times | Pass |
| 53 | Choice out of range | Edge | -5, 25 | Invalid choice message | "Invalid choice. Enter a number from 0 to 19." twice | Pass |
| 54 | Spaces around a number | Normal | "   19   " | Read as 19 | Summary shown | Pass |
| 55 | Very long line (10,000 letters) | Edge | 10,000 x's, then 5 | One message; next line read correctly | One "Invalid number" message, then "No equipment yet." | Pass |
| 56 | Bad IDs | Edge | 1, then 0, -3, abc, 7 | Asked again until 7 | "ID must be a positive number:" twice, "Invalid number..." once | Pass |
| 57 | Bad names | Edge | "Foot ball", Ball2, empty, 25 letters, fOOTBALL | Each refused; then saved | "Please enter one word only:", "Use letters only (A-Z):", "Input cannot be empty. Enter one word:", "Too long (max 20 letters):" | Pass |
| 58 | Letter case saved in one form | Edge | fOOTBALL, soccer | Saved as Football, Soccer | "Equipment 7: Football \| Soccer \| Available" | Pass |
| 59 | Wrong condition | Edge | Broken, "Good Fair", dAmAgEd | Refused twice, then saved as Damaged | "Condition must be Good, Fair or Damaged:", "Please enter one word only:", record saved as Damaged | Pass |
| 60 | Bad inspector name | Edge | "Ali Hassan", empty, 10,000 letters, aLI | Refused 3 times, saved as Ali | Three messages, record shows "Inspector: Ali" | Pass |
| 61 | Bad number inside an operation | Edge | 12, "1 2", 7 / 4, 7x, 99999999 | Asked again; works after | "Invalid number..." then records of 7; "Equipment 99999999 not found." | Pass |
| 62 | Exit with spaces after 0 | Normal | "0   " | Program ends | "Goodbye!" | Pass |
| 63 | Input ends while adding | Edge | 1, 77, Ball, (end of input) | Safe exit, nothing added | "Input ended. Exiting program." | Pass |
| 64 | Input ends while inspecting | Edge | add 5, 7, 5, 8, Good, (end of input) | Safe exit, no record saved | "Inspecting equipment 5 (Ball)" then "Input ended. Exiting program." | Pass |
| 65 | Empty input file | Edge | (nothing) | Safe exit | "Input ended. Exiting program." | Pass |
| 66 | Add, send and inspect in FIFO order | Integration | add 101, 102, 103; send all; 8 twice | 101 then 102 inspected; results pushed | Record 1 (101, Good), Record 2 (102, Damaged); stack shows 2 then 1 | Pass |
| 67 | Undo, then inspect again | Integration | 16, 10, 8, 8 | 102 goes behind 103; 103 then 102 inspected | Queue: 103, 102; Record 3 (103, Fair), Record 4 (102, Damaged) | Pass |
| 68 | Sort and search the records | Integration | 17, 18, Damaged, 5, 19 | Damaged, Fair, Good; record 4 found | Records 4, 3, 1; "Found: 1"; all 3 items Inspected | Pass |

## Messages that cannot be reached from the menu

The menu functions check first, so these messages inside the structure functions never appear: the overflow and underflow messages inside `enqueue`, `dequeue`, `peekQueue`, `pop` and `peekStack`, "Record list is full" inside `insertRecord`, and "The latest result is out of date and was removed" in undo (equipment or a record that still has a result in the stack cannot be deleted).
