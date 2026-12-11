# Hospital Bed Allocation System

## Project Overview
The **Hospital Bed Allocation System** is a menu-driven C program that demonstrates how **Stack** and **Queue** data structures can be used to manage hospital beds and patients.

- A **Stack (LIFO)** stores the IDs of beds that are available.
- A **Queue (FIFO)** stores patients who are waiting when all beds are occupied.

This is an educational console project. It is not intended for real hospital or emergency-care decisions.

## Objectives
1. Allocate an available bed when a patient is admitted.
2. Maintain a first-come, first-served waiting list.
3. Release a bed when a patient is discharged.
4. Allocate a newly released bed to the next waiting patient.
5. Display occupied beds, available beds, and waiting patients.

## Data Structures Used

### 1. Stack
The array `bedStack` and variable `top` implement a stack of available bed IDs.

- **Push:** Add a bed ID when a bed becomes free and no patient is waiting.
- **Pop:** Remove an available bed ID when a new patient is admitted.
- **LIFO:** The most recently returned available bed is allocated first.

### 2. Queue
The array `waitingQueue` with `front`, `rear`, and `waitingCount` implements a circular queue.

- **Enqueue:** Add a patient to the end when no bed is available.
- **Dequeue:** Remove the patient at the front when a bed becomes available.
- **FIFO:** The patient who has waited the longest is served first.

## Main Features
1. Admit a patient.
2. Discharge a patient using the occupied bed number.
3. Display the status of all beds.
4. Display the waiting queue.
5. Exit the program.

## Project Files
```text
Hospital_Bed_Allocation_System/
├── hospital_bed_allocation.c
└── README.md
```

## Requirements
- C compiler (GCC, MinGW, or another standard C compiler)
- Windows, Linux, or macOS terminal

## How to Compile and Run

### Windows (GCC / MinGW)
Open PowerShell or Command Prompt in the project folder:

```powershell
gcc hospital_bed_allocation.c -o hospital_bed_allocation.exe
.\hospital_bed_allocation.exe
```

If PowerShell blocks execution of the generated EXE on your computer, use a permitted college/lab environment or ask the device administrator for help. Do not weaken device security policies.

### Linux / macOS
```bash
gcc hospital_bed_allocation.c -o hospital_bed_allocation
./hospital_bed_allocation
```

## Sample Menu
```text
====================================
     HOSPITAL BED ALLOCATION SYSTEM
====================================
1. Admit patient
2. Discharge patient
3. Display bed status
4. Display waiting queue
5. Exit
Enter your choice:
```

## Program Logic
1. At startup, all 10 beds are marked available and their IDs are pushed onto the stack.
2. When a patient is admitted, the program pops a bed ID from the stack and allocates that bed.
3. If the stack is empty, the patient is added to the waiting queue.
4. When a patient is discharged, the selected bed is released.
5. If the waiting queue is not empty, its front patient receives the released bed.
6. Otherwise, the released bed ID is pushed back onto the available-bed stack.

## Complexity
| Operation | Time Complexity |
|---|---:|
| Push an available bed | O(1) |
| Pop an available bed | O(1) |
| Enqueue a waiting patient | O(1) |
| Dequeue a waiting patient | O(1) |
| Display all beds | O(B) |
| Display waiting queue | O(W) |

`B` is the number of beds and `W` is the number of waiting patients.

## Limitations
- The program uses fixed-size arrays: 10 beds and up to 50 waiting patients.
- Data is stored in memory and is lost when the program closes.
- The queue is first-come, first-served and does not consider medical urgency.
- This is a learning project, not a production hospital management system.

## Author
Student project — Data Structures (Stack and Queue).
