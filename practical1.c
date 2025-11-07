#include <stdio.h>
#define max 20

char stack1[max], stack2[max];
int top1 = -1, top2 = -1;

// Function declarations
int push(char ch);
int undo();
int redo();
void display();

int redo() {
    if (top2 == -1) {
        printf("Nothing to redo\n");
        return -1;
    } else {
        stack1[++top1] = stack2[top2--];
        printf("Redo successful\n");
        return 0;
    }
}

int undo() {
    if (top1 == -1) {
        printf("Nothing to undo\n");
        return -1;
    } else {
        stack2[++top2] = stack1[top1--];
        printf("Undo successful\n");
        return 0;
    }
}

int push(char ch) {
    if (top1 == max - 1) {
        printf("Stack Overflow\n");
        return -1;
    }
    stack1[++top1] = ch;
    return 0;
}

void display() {
    if (top1 == -1) {
        printf("Nothing to display\n");
        return;
    }
    for (int i = 0; i <= top1; i++) {
        printf("%c", stack1[i]);
    }
}

int main() {
    int choice;
    char ch;
    while (1) {
        printf("1. Type\n2. Undo\n3. Redo\n4. Display\n5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                printf("Enter character to type: ");
                scanf(" %c", &ch);
                push(ch);
                break;

            case 2:
                undo();
                break;

            case 3:
                redo();
                break;

            case 4:
                display();
                printf("\n");
                break;

            case 5:
                printf("Exiting...\n");
                return 0;

            default:
                printf("Invalid choice\n");
        }
    }
    return 0;
}



