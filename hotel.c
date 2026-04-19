#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 10  // Hash table size

typedef struct Booking {
    int bookingID;
    char customerName[50];
    char roomOrTable[20];
    char date[20];
    struct Booking *left, *right;
    struct Booking *next; // for hash collisions
} Booking;

Booking* hashTable[SIZE];
Booking* root = NULL; // BST for sorted display

// Hash function
int hash(int bookingID) {
    return bookingID % SIZE;
}

// Create new booking node
Booking* createNode(int id, char *name, char *rt, char *date) {
    Booking *newNode = (Booking*)malloc(sizeof(Booking));
    newNode->bookingID = id;
    strcpy(newNode->customerName, name);
    strcpy(newNode->roomOrTable, rt);
    strcpy(newNode->date, date);
    newNode->left = newNode->right = newNode->next = NULL;
    return newNode;
}

// Insert into BST
Booking* insertBST(Booking *node, Booking *newNode) {
    if(node == NULL) return newNode;
    if(newNode->bookingID < node->bookingID)
        node->left = insertBST(node->left, newNode);
    else if(newNode->bookingID > node->bookingID)
        node->right = insertBST(node->right, newNode);
    return node;
}

// Add booking
void addBooking(int id, char *name, char *rt, char *date) {
    Booking *newNode = createNode(id, name, rt, date);
    int index = hash(id);
    newNode->next = hashTable[index];
    hashTable[index] = newNode;
    root = insertBST(root, createNode(id, name, rt, date));
    printf("Booking added for %s (ID: %d).\n", name, id);
}

// Cancel booking
void cancelBooking(int id) {
    int index = hash(id);
    Booking *temp = hashTable[index], *prev = NULL;
    while(temp != NULL && temp->bookingID != id) {
        prev = temp;
        temp = temp->next;
    }
    if(temp == NULL) {
        printf("Booking not found!\n");
        return;
    }
    if(prev == NULL) hashTable[index] = temp->next;
    else prev->next = temp->next;
    free(temp);
    printf("Booking %d cancelled.\n", id);

    // Update file after cancellation
    FILE *fp = fopen("hotel_booking.txt", "r");
    FILE *tempFile = fopen("temp.txt", "w");
    char buffer[200];
    while(fgets(buffer, sizeof(buffer), fp)) {
        char check[20];
        sscanf(buffer, "%[^,]", check);
        if(atoi(check) != id) {
            fputs(buffer, tempFile);
        }
    }
    fclose(fp);
    fclose(tempFile);
    remove("hotel_booking.txt");
    rename("temp.txt", "hotel_booking.txt");
}

// Display bookings (sorted by ID using BST)
void inorder(Booking *node) {
    if(node != NULL) {
        inorder(node->left);
        printf("ID: %d | Customer: %s | Room/Table: %s | Date: %s\n",
               node->bookingID, node->customerName, node->roomOrTable, node->date);
        inorder(node->right);
    }
}

// Save records to file (lifelong storage)
void saveToFile() {
    FILE *fp = fopen("hotel_booking.txt", "w");
    if(fp == NULL) {
        printf("Error opening file!\n");
        return;
    }
    for(int i=0; i<SIZE; i++) {
        Booking *temp = hashTable[i];
        while(temp != NULL) {
            fprintf(fp, "%d,%s,%s,%s\n", temp->bookingID, temp->customerName,
                    temp->roomOrTable, temp->date);
            temp = temp->next;
        }
    }
    fclose(fp);
    printf("Booking records saved (lifelong).\n");
}

// Load records from file
void loadFromFile() {
    FILE *fp = fopen("hotel_booking.txt", "r");
    if(fp == NULL) return;

    int id; char name[50], rt[20], date[20];
    while(fscanf(fp, "%d,%49[^,],%19[^,],%19[^\n]\n", &id, name, rt, date) == 4) {
        addBooking(id, name, rt, date);
    }
    fclose(fp);
}

int main() {
    int choice, id;
    char name[50], rt[20], date[20];

    loadFromFile(); // load existing records

    while(1) {
        printf("\n--- Hotel/Restaurant Booking Menu ---\n");
        printf("1. Add Booking\n2. Cancel Booking\n3. Display Bookings\n4. Save Records\n5. Exit\n");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("Enter Booking ID: ");
                scanf("%d", &id);
                printf("Enter Customer Name: ");
                scanf("%s", name);
                printf("Enter Room/Table: ");
                scanf("%s", rt);
                printf("Enter Date (DD/MM/YYYY): ");
                scanf("%s", date);
                addBooking(id, name, rt, date);
                break;
            case 2:
                printf("Enter Booking ID to cancel: ");
                scanf("%d", &id);
                cancelBooking(id);
                break;
            case 3:
                inorder(root);
                break;
            case 4:
                saveToFile();
                break;
            case 5:
                saveToFile(); // auto-save before exit
                exit(0);
            default:
                printf("Invalid choice!\n");
        }
    }
    return 0;
}
