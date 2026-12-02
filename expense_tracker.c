
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int id;
    char name[50];
    char category[30];
    float amount;
    char date[20];
    struct Node *next;
};

struct Node *head = NULL;

// Add Expense
void addExpense() {
    struct Node *newNode, *temp;

    newNode = (struct Node*)malloc(sizeof(struct Node));

    printf("Enter Expense ID: ");
    scanf("%d", &newNode->id);

    printf("Enter Expense Name: ");
    scanf(" %[^\n]", newNode->name);

    printf("Enter Category: ");
    scanf(" %[^\n]", newNode->category);

    printf("Enter Amount: ");
    scanf("%f", &newNode->amount);

    printf("Enter Date (DD-MM-YYYY): ");
    scanf("%19s", newNode->date);

    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
    } else {
        temp = head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }

    printf("\nExpense Added Successfully!\n");
}

// Display Expenses
void displayExpenses() {
    struct Node *temp = head;

    if (head == NULL) {
        printf("\nNo Expenses Found!\n");
        return;
    }

    printf("\n--- ALL EXPENSES ---\n");

    while (temp != NULL) {
        printf("\nID: %d", temp->id);
        printf("\nName: %s", temp->name);
        printf("\nCategory: %s", temp->category);
        printf("\nAmount: Rs. %.2f", temp->amount);
        printf("\nDate: %s\n", temp->date);

        temp = temp->next;
    }
}

// Search Expense
void searchExpense() {
    int id;
    struct Node *temp = head;

    printf("Enter Expense ID to Search: ");
    scanf("%d", &id);

    while (temp != NULL) {
        if (temp->id == id) {
            printf("\nExpense Found!");
            printf("\nName: %s", temp->name);
            printf("\nCategory: %s", temp->category);
            printf("\nAmount: Rs. %.2f", temp->amount);
            printf("\nDate: %s\n", temp->date);
            return;
        }
        temp = temp->next;
    }

    printf("\nExpense Not Found!\n");
}

// Delete Expense
void deleteExpense() {
    int id;
    struct Node *temp = head, *prev = NULL;

    printf("Enter Expense ID to Delete: ");
    scanf("%d", &id);

    while (temp != NULL && temp->id != id) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("\nExpense Not Found!\n");
        return;
    }

    if (prev == NULL) {
        head = temp->next;
    } else {
        prev->next = temp->next;
    }

    free(temp);
    printf("\nExpense Deleted Successfully!\n");
}

// Update Expense
void updateExpense() {
    int id;
    struct Node *temp = head;

    printf("Enter Expense ID to Update: ");
    scanf("%d", &id);

    while (temp != NULL) {
        if (temp->id == id) {
            printf("Enter New Amount: ");
            scanf("%f", &temp->amount);

            printf("\nExpense Updated Successfully!\n");
            return;
        }
        temp = temp->next;
    }

    printf("\nExpense Not Found!\n");
}

// Calculate Total Expense
void totalExpense() {
    struct Node *temp = head;
    float total = 0;

    while (temp != NULL) {
        total += temp->amount;
        temp = temp->next;
    }

    printf("\nTotal Expense = Rs. %.2f\n", total);
}

// Main Function
int main() {
    int choice;

    do {
        printf("\n\n===== DAILY EXPENSE TRACKER =====\n");
        printf("1. Add Expense\n");
        printf("2. Display Expenses\n");
        printf("3. Search Expense\n");
        printf("4. Delete Expense\n");
        printf("5. Update Expense\n");
        printf("6. Calculate Total Expense\n");
        printf("7. Exit\n");

        printf("\nEnter Your Choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addExpense();
                break;

            case 2:
                displayExpenses();
                break;

            case 3:
                searchExpense();
                break;

            case 4:
                deleteExpense();
                break;

            case 5:
                updateExpense();
                break;

            case 6:
                totalExpense();
                break;

            case 7:
                printf("\nThank You!\n");
                break;

            default:
                printf("\nInvalid Choice! Try Again.\n");
        }

    } while (choice != 7);

    // Free remaining nodes
    while (head != NULL) {
        struct Node *temp = head;
        head = head->next;
        free(temp);
    }

    return 0;
}
