#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    char song[50];
    struct Node* next;
} Node;

Node* head = NULL;


Node* create_node(char songname[]) {
    Node* newnode = (Node*)malloc(sizeof(Node));
    strcpy(newnode->song, songname);
    newnode->next = NULL;
    return newnode;
}


void insert_song(char songname[]) {
    Node* newnode = create_node(songname);
    if (head == NULL) {
        head = newnode;
        head->next = head;
    } else {
        Node* temp = head;
        while (temp->next != head) {
            temp = temp->next;
        }
        temp->next = newnode;
        newnode->next = head;
    }
    printf("Song '%s' added.\n", songname);
}


void display_songs() {
    if (head == NULL) {
        printf("Playlist is empty.\n");
        return;
    }
    Node* temp = head;
    int i = 1;
    printf("\n---  Playlist ---\n");
    do {
        printf("%d. %s\n", i++, temp->song);
        temp = temp->next;
    } while (temp != head);
}


void count_songs() {
    if (head == NULL) {
        printf(" Total songs: 0\n");
        return;
    }
    int count = 0;
    Node* temp = head;
    do {
        count++;
        temp = temp->next;
    } while (temp != head);
    printf(" Total songs: %d\n", count);
}


void search_song(char songname[]) {
    if (head == NULL) {
        printf("Playlist is empty.\n");
        return;
    }
    Node* temp = head;
    do {
        if (strcmp(temp->song, songname) == 0) {
            printf(" Song '%s' found.\n", songname);
            return;
        }
        temp = temp->next;
    } while (temp != head);
    printf(" Song '%s' not found.\n", songname);
}

void delete_song(char songname[]) {
    if (head == NULL) {
        printf(" Playlist is empty.\n");
        return;
    }

    Node* curr = head;
    Node* prev = NULL;


    do {
        if (strcmp(curr->song, songname) == 0)
            break;
        prev = curr;
        curr = curr->next;
    } while (curr != head);


    if (strcmp(curr->song, songname) != 0) {
        printf(" Song '%s' not found.\n", songname);
        return;
    }


    if (curr == head && curr->next == head) {
        free(head);
        head = NULL;
    }

    else if (curr == head) {
        Node* last = head;
        while (last->next != head)
            last = last->next;
        head = head->next;
        last->next = head;
        free(curr);
    }

    else {
        prev->next = curr->next;
        free(curr);
    }

    printf("Song '%s' deleted.\n", songname);
}


void play_song(char songname[]) {
    if (head == NULL) {
        printf("❌ Playlist is empty.\n");
        return;
    }

    Node* temp = head;
    do {
        if (strcmp(temp->song, songname) == 0) {
            printf("Now playing: %s n", songname);
            return;
        }
        temp = temp->next;
    } while (temp != head);

    printf(" Song '%s' not found in playlist.\n", songname);
}

int main() {
    int ch;
    char songname[50];
    char resp;

    do {
        printf("\n==== MENU ====\n");
        printf("1. Insert a song\n");
        printf("2. Display all songs\n");
        printf("3. Count songs\n");
        printf("4. Search a song\n");
        printf("5. Delete a song\n");
        printf("6. Play a song\n");
        printf("7. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &ch);
        getchar();

        switch (ch) {
            case 1:
                printf("Enter song name to insert: ");
                fgets(songname, sizeof(songname), stdin);
                songname[strcspn(songname, "\n")] = '\0';
                insert_song(songname);
                break;

            case 2:
                display_songs();
                break;

            case 3:
                count_songs();
                break;

            case 4:
                printf("Enter song name to search: ");
                fgets(songname, sizeof(songname), stdin);
                songname[strcspn(songname, "\n")] = '\0';
                search_song(songname);
                break;

            case 5:
                printf("Enter song name to delete: ");
                fgets(songname, sizeof(songname), stdin);
                songname[strcspn(songname, "\n")] = '\0';
                delete_song(songname);
                break;

            case 6:
                printf("Enter song name to play: ");
                fgets(songname, sizeof(songname), stdin);
                songname[strcspn(songname, "\n")] = '\0';
                play_song(songname);
                break;

            case 7:
                printf("Exiting program.\n");
                return 0;

            default:
                printf(" Invalid choice. Try again.\n");
        }

        printf("\nDo you want to continue? (y/n): ");
        scanf(" %c", &resp);
        getchar();

    } while (resp == 'y' || resp == 'Y');

    return 0;
}

