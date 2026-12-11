#include <stdio.h>
#include <string.h>

#define MAX_BEDS 10
#define MAX_PATIENTS 50
#define NAME_LEN 50

/* Stack: stores IDs of beds that are currently available. */
int bedStack[MAX_BEDS];
int top = -1;

/* Queue: stores patients waiting for a bed (FIFO). */
typedef struct {
    int id;
    char name[NAME_LEN];
    int age;
    char condition[NAME_LEN];
} Patient;

Patient waitingQueue[MAX_PATIENTS];
int front = 0, rear = -1, waitingCount = 0;

typedef struct {
    int occupied;
    Patient patient;
} Bed;

Bed beds[MAX_BEDS];
int nextPatientId = 1;

void pushBed(int bedId) {
    if (top < MAX_BEDS - 1) {
        bedStack[++top] = bedId;
    }
}

int popBed(void) {
    if (top == -1) return -1;
    return bedStack[top--];
}

int isQueueFull(void) {
    return waitingCount == MAX_PATIENTS;
}

int isQueueEmpty(void) {
    return waitingCount == 0;
}

int enqueuePatient(Patient p) {
    if (isQueueFull()) return 0;
    rear = (rear + 1) % MAX_PATIENTS;
    waitingQueue[rear] = p;
    waitingCount++;
    return 1;
}

Patient dequeuePatient(void) {
    Patient p = waitingQueue[front];
    front = (front + 1) % MAX_PATIENTS;
    waitingCount--;
    if (waitingCount == 0) {
        front = 0;
        rear = -1;
    }
    return p;
}

void displayPatient(Patient p) {
    printf("Patient ID: %d | Name: %s | Age: %d | Condition: %s\n",
           p.id, p.name, p.age, p.condition);
}

void admitPatient(void) {
    Patient p;
    int bedId;

    if (isQueueFull()) {
        printf("\nWaiting queue is full. Cannot register another patient.\n");
        return;
    }

    p.id = nextPatientId++;
    printf("\nEnter patient name: ");
    scanf(" %49[^\n]", p.name);
    printf("Enter age: ");
    if (scanf("%d", &p.age) != 1 || p.age < 0) {
        printf("Invalid age.\n");
        while (getchar() != '\n') {}
        return;
    }
    printf("Enter condition/reason for admission: ");
    scanf(" %49[^\n]", p.condition);

    bedId = popBed();
    if (bedId != -1) {
        beds[bedId].occupied = 1;
        beds[bedId].patient = p;
        printf("\nAdmission successful. ");
        displayPatient(p);
        printf("Allocated Bed Number: %d\n", bedId + 1);
    } else if (enqueuePatient(p)) {
        printf("\nNo bed is currently available. Patient added to waiting queue.\n");
        displayPatient(p);
    } else {
        printf("Could not add patient to the waiting queue.\n");
    }
}

void dischargePatient(void) {
    int bedNumber;
    int bedId;
    Patient next;

    printf("\nEnter bed number to discharge (1-%d): ", MAX_BEDS);
    if (scanf("%d", &bedNumber) != 1) {
        printf("Invalid input.\n");
        while (getchar() != '\n') {}
        return;
    }

    bedId = bedNumber - 1;
    if (bedId < 0 || bedId >= MAX_BEDS || !beds[bedId].occupied) {
        printf("That bed is invalid or already empty.\n");
        return;
    }

    printf("\nDischarged patient:\n");
    displayPatient(beds[bedId].patient);
    beds[bedId].occupied = 0;

    /* Give the released bed to the oldest waiting patient, if any. */
    if (!isQueueEmpty()) {
        next = dequeuePatient();
        beds[bedId].occupied = 1;
        beds[bedId].patient = next;
        printf("\nThe released bed has been allocated to the next patient in the queue:\n");
        displayPatient(next);
        printf("Allocated Bed Number: %d\n", bedId + 1);
    } else {
        pushBed(bedId);
        printf("Bed %d is now available.\n", bedNumber);
    }
}

void displayBeds(void) {
    int i;
    printf("\n========== BED STATUS ==========\n");
    for (i = 0; i < MAX_BEDS; i++) {
        if (beds[i].occupied) {
            printf("Bed %d: OCCUPIED | ", i + 1);
            displayPatient(beds[i].patient);
        } else {
            printf("Bed %d: AVAILABLE\n", i + 1);
        }
    }
    printf("Available beds: %d\n", top + 1);
}

void displayWaitingQueue(void) {
    int i, index;
    printf("\n======= WAITING QUEUE (FIFO) =======\n");
    if (isQueueEmpty()) {
        printf("No patients are waiting.\n");
        return;
    }

    for (i = 0; i < waitingCount; i++) {
        index = (front + i) % MAX_PATIENTS;
        displayPatient(waitingQueue[index]);
    }
}

int main(void) {
    int choice, i;

    for (i = 0; i < MAX_BEDS; i++) {
        beds[i].occupied = 0;
        pushBed(i);
    }

    do {
        printf("\n====================================\n");
        printf("     HOSPITAL BED ALLOCATION SYSTEM\n");
        printf("====================================\n");
        printf("1. Admit patient\n");
        printf("2. Discharge patient\n");
        printf("3. Display bed status\n");
        printf("4. Display waiting queue\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Please enter a number from 1 to 5.\n");
            while (getchar() != '\n') {}
            continue;
        }

        switch (choice) {
            case 1: admitPatient(); break;
            case 2: dischargePatient(); break;
            case 3: displayBeds(); break;
            case 4: displayWaitingQueue(); break;
            case 5: printf("\nThank you for using the system.\n"); break;
            default: printf("\nInvalid choice. Please try again.\n");
        }
    } while (choice != 5);

    return 0;
}
