#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "patient.dat"

// Structure to store patient details
struct Patient {
    int id;
    char name[50];
    int age;
    char gender[10];
    char disease[50];
    char doctor[50];
    float billAmount;
    struct Patient *next;
};

// Function prototypes
void addPatient();
void viewPatients();
void searchPatient();
void deletePatient();
void generateBill();
void saveToFile(struct Patient *head);
struct Patient* loadFromFile();

// Global head pointer for linked list
struct Patient *head = NULL;

// Utility to pause
void pauseScreen() {
    printf("\nPress Enter to continue...");
    getchar();
}

// Add a new patient
void addPatient() {
    struct Patient *newP = (struct Patient*)malloc(sizeof(struct Patient));
    printf("\n--- Add New Patient ---\n");
    printf("Enter Patient ID: ");
    scanf("%d", &newP->id);
    getchar();
    printf("Enter Name: ");
    fgets(newP->name, sizeof(newP->name), stdin);
    newP->name[strcspn(newP->name, "\n")] = 0;
    printf("Enter Age: ");
    scanf("%d", &newP->age);
    getchar();
    printf("Enter Gender: ");
    fgets(newP->gender, sizeof(newP->gender), stdin);
    newP->gender[strcspn(newP->gender, "\n")] = 0;
    printf("Enter Disease: ");
    fgets(newP->disease, sizeof(newP->disease), stdin);
    newP->disease[strcspn(newP->disease, "\n")] = 0;
    printf("Enter Doctor Assigned: ");
    fgets(newP->doctor, sizeof(newP->doctor), stdin);
    newP->doctor[strcspn(newP->doctor, "\n")] = 0;
    newP->billAmount = 0.0;
    newP->next = head;
    head = newP;

    saveToFile(head);
    printf("\n✅ Patient added successfully!\n");
    pauseScreen();
}

// View all patients
void viewPatients() {
    struct Patient *temp = head;
    if (!temp) {
        printf("\nNo patients found.\n");
    } else {
        printf("\n--- Patient List ---\n");
        printf("%-5s %-20s %-5s %-10s %-15s %-15s %-10s\n", "ID", "Name", "Age", "Gender", "Disease", "Doctor", "Bill");
        printf("--------------------------------------------------------------------------------------------\n");
        while (temp) {
            printf("%-5d %-20s %-5d %-10s %-15s %-15s ₹%-10.2f\n", temp->id, temp->name, temp->age, temp->gender, temp->disease, temp->doctor, temp->billAmount);
            temp = temp->next;
        }
    }
    pauseScreen();
}

// Search for a patient by ID
void searchPatient() {
    int id;
    printf("\nEnter Patient ID to search: ");
    scanf("%d", &id);
    struct Patient *temp = head;

    while (temp) {
        if (temp->id == id) {
            printf("\n--- Patient Details ---\n");
            printf("ID: %d\nName: %s\nAge: %d\nGender: %s\nDisease: %s\nDoctor: %s\nBill: ₹%.2f\n",
                   temp->id, temp->name, temp->age, temp->gender, temp->disease, temp->doctor, temp->billAmount);
            pauseScreen();
            return;
        }
        temp = temp->next;
    }
    printf("\n❌ Patient not found.\n");
    pauseScreen();
}

// Delete a patient by ID
void deletePatient() {
    int id;
    printf("\nEnter Patient ID to delete: ");
    scanf("%d", &id);

    struct Patient *temp = head, *prev = NULL;

    while (temp) {
        if (temp->id == id) {
            if (prev) prev->next = temp->next;
            else head = temp->next;
            free(temp);
            saveToFile(head);
            printf("\n✅ Patient record deleted.\n");
            pauseScreen();
            return;
        }
        prev = temp;
        temp = temp->next;
    }

    printf("\n❌ Patient not found.\n");
    pauseScreen();
}

// Generate bill for a patient
void generateBill() {
    int id;
    float amount;
    printf("\nEnter Patient ID for billing: ");
    scanf("%d", &id);

    struct Patient *temp = head;
    while (temp) {
        if (temp->id == id) {
            printf("Enter bill amount: ₹");
            scanf("%f", &amount);
            temp->billAmount = amount;
            saveToFile(head);
            printf("\n✅ Bill updated successfully!\n");
            pauseScreen();
            return;
        }
        temp = temp->next;
    }
    printf("\n❌ Patient not found.\n");
    pauseScreen();
}

// Save linked list to file
void saveToFile(struct Patient *head) {
    FILE *fp = fopen(FILE_NAME, "wb");
    if (!fp) {
        printf("\nError saving data.\n");
        return;
    }
    struct Patient *temp = head;
    while (temp) {
        fwrite(temp, sizeof(struct Patient) - sizeof(struct Patient*), 1, fp);
        temp = temp->next;
    }
    fclose(fp);
}

// Load from file to linked list
struct Patient* loadFromFile() {
    FILE *fp = fopen(FILE_NAME, "rb");
    if (!fp) return NULL;

    struct Patient *head = NULL, *newNode, *last = NULL;
    struct Patient temp;

    while (fread(&temp, sizeof(struct Patient) - sizeof(struct Patient*), 1, fp)) {
        newNode = (struct Patient*)malloc(sizeof(struct Patient));
        *newNode = temp;
        newNode->next = NULL;
        if (head == NULL) head = newNode;
        else last->next = newNode;
        last = newNode;
    }
    fclose(fp);
    return head;
}

// Main menu
int main() {
    head = loadFromFile();
    int choice;
    do {
        printf("\n===== 🏥 HOSPITAL MANAGEMENT SYSTEM =====\n");
        printf("1. Add Patient\n");
        printf("2. View All Patients\n");
        printf("3. Search Patient\n");
        printf("4. Delete Patient\n");
        printf("5. Generate Bill\n");
        printf("0. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1: addPatient(); break;
            case 2: viewPatients(); break;
            case 3: searchPatient(); break;
            case 4: deletePatient(); break;
            case 5: generateBill(); break;
            case 0: printf("\n💾 Exiting... Data saved successfully!\n"); break;
            default: printf("\n❌ Invalid choice! Try again.\n");
        }
    } while (choice != 0);

    return 0;
}
