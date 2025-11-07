#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

typedef struct node {
    int data;
    struct node* next;
}* Node;

Node head = NULL, temp = NULL;

Node getnode(int bill) {
    Node newnode = (Node)malloc(sizeof(struct node));
    newnode->next = NULL;
    newnode->data = bill;
    return newnode;
}

void createlink() {
    char resp;
    int bill;
    do {
        printf("Enter bill amount: ");
        scanf("%d", &bill);

        Node newnode = getnode(bill);

        if (head == NULL) {
            head = newnode;
        } else {
            temp = head;
            while (temp->next != NULL) {
                temp = temp->next;
            }
            temp->next = newnode;
        }

        printf("Do you want to continue (y/n): ");
        scanf(" %c", &resp);

    } while (resp == 'y' || resp == 'Y');
}

void display() {
    temp = head;
    if (temp == NULL) {
        printf("No bills recorded.\n");
        return;
    }

    while (temp != NULL) {
        printf("Bill: %d\n", temp->data);
        temp = temp->next;
    }
}

void total() {
    int sum = 0;
    temp = head;

    if (temp == NULL) {
        printf("No bills recorded.\n");
        return;
    }

    while (temp != NULL) {
        sum = sum + temp->data;
        temp = temp->next;
    }

    printf("Total sale: %d\n", sum);
}

void sale() {
    int min = INT_MAX, max = INT_MIN;
    temp = head;

    if (temp == NULL) {
        printf("No bills recorded.\n");
        return;
    }

    while (temp != NULL) {
        if (temp->data > max) {
            max = temp->data;
        }
        if (temp->data < min) {
            min = temp->data;
        }
        temp = temp->next;
    }

    printf("Max bill: %d\n", max);
    printf("Min bill: %d\n", min);
}

int main() {
    int ch;
    do {
        printf("\n1. Add Bill amount\n");
        printf("2. Display Bills\n");
        printf("3. Total sale of day\n");
        printf("4. Maximum and minimum sale of day\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &ch);

        switch (ch) {
            case 1:
                createlink();
                break;
            case 2:
                display();
                break;
            case 3:
                total();
                break;
            case 4:
                sale();
                break;
            case 5:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice! Try again.\n");
        }

    } while (ch != 5);
    return 0;
}
