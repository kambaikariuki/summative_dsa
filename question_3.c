#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_USERS 100
#define ID_LENGTH 20

/* ----------------- Graph Structure ----------------- */

typedef struct {
    char userIDs[MAX_USERS][ID_LENGTH];
    int adjMatrix[MAX_USERS][MAX_USERS];
    int userCount;
} Graph;

/* ----------------- Utility ----------------- */

void initGraph(Graph* g) {
    g->userCount = 0;
    for (int i = 0; i < MAX_USERS; i++)
        for (int j = 0; j < MAX_USERS; j++)
            g->adjMatrix[i][j] = 0;
}

int findUserIndex(Graph* g, char* id) {
    for (int i = 0; i < g->userCount; i++)
        if (strcmp(g->userIDs[i], id) == 0)
            return i;
    return -1;
}

void addUser(Graph* g, char* id) {
    if (g->userCount >= MAX_USERS) {
        printf("Maximum user limit reached.\n");
        return;
    }

    if (findUserIndex(g, id) != -1) {
        printf("User already exists.\n");
        return;
    }

    strcpy(g->userIDs[g->userCount], id);
    g->userCount++;
    printf("User %s added.\n", id);
    sleep(1);
}

void removeUser(Graph* g, char* id) {
    int index = findUserIndex(g, id);

    if (index == -1) {
        printf("User not found.\n");
        return;
    }

    // Shift users up
    for (int i = index; i < g->userCount - 1; i++) {
        strcpy(g->userIDs[i], g->userIDs[i + 1]);
        for (int j = 0; j < g->userCount; j++)
            g->adjMatrix[i][j] = g->adjMatrix[i + 1][j];
    }

    for (int j = index; j < g->userCount - 1; j++) {
        for (int i = 0; i < g->userCount; i++)
            g->adjMatrix[i][j] = g->adjMatrix[i][j + 1];
    }

    g->userCount--;
    printf("User %s removed.\n", id);
}

void addInteraction(Graph* g, char* from, char* to) {
    int i = findUserIndex(g, from);
    int j = findUserIndex(g, to);

    if (i == -1 || j == -1) {
        printf("Invalid user ID(s).\n");
        return;
    }

    g->adjMatrix[i][j] = 1;
    printf("Interaction added: %s -> %s\n", from, to);
    sleep(1);
}

void removeInteraction(Graph* g, char* from, char* to) {
    int i = findUserIndex(g, from);
    int j = findUserIndex(g, to);

    if (i == -1 || j == -1) {
        printf("Invalid user ID(s).\n");
        return;
    }

    g->adjMatrix[i][j] = 0;
    printf("Interaction removed: %s -> %s\n", from, to);
}

void queryUser(Graph* g, char* id) {
    int index = findUserIndex(g, id);

    if (index == -1) {
        printf("User %s not found.\n", id);
        return;
    }

    printf("\nOutgoing interactions (Users %s interacts with):\n", id);
    int found = 0;
    for (int j = 0; j < g->userCount; j++) {
        if (g->adjMatrix[index][j] == 1) {
            printf("  %s\n", g->userIDs[j]);
            found = 1;
        }
    }
    if (!found) printf("  None\n");

    printf("\nIncoming interactions (Users interacting with %s):\n", id);
    found = 0;
    for (int i = 0; i < g->userCount; i++) {
        if (g->adjMatrix[i][index] == 1) {
            printf("  %s\n", g->userIDs[i]);
            found = 1;
        }
    }
    if (!found) printf("  None\n");
}

void printAdjacencyMatrix(Graph* g) {
    printf("\nAdjacency Matrix:\n    ");
    for (int i = 0; i < g->userCount; i++)
        printf("%s ", g->userIDs[i]);

    printf("\n");

    for (int i = 0; i < g->userCount; i++) {
        printf("%s ", g->userIDs[i]);
        for (int j = 0; j < g->userCount; j++) {
            printf("  %d  ", g->adjMatrix[i][j]);
        }
        printf("\n");
    }
}

/* ----------------- Preload Given Data ----------------- */

void preloadData(Graph* g) {
    addUser(g, "U101");
    addUser(g, "U102");
    addUser(g, "U103");
    addUser(g, "U104");
    addUser(g, "U105");
    addUser(g, "U106");
    addUser(g, "U107");
    addUser(g, "U108");

    addInteraction(g, "U101", "U102");
    addInteraction(g, "U101", "U103");
    addInteraction(g, "U102", "U104");
    addInteraction(g, "U103", "U105");
    addInteraction(g, "U104", "U105");
    addInteraction(g, "U104", "U106");
    addInteraction(g, "U105", "U107");
    addInteraction(g, "U106", "U108");
}

/* ----------------- Main ----------------- */

int main() {

    Graph g;
    initGraph(&g);
    preloadData(&g);

    int choice;
    char id1[ID_LENGTH], id2[ID_LENGTH];

    while (1) {
        printf("\n--- Social Interaction Graph ---\n");
        printf("1. Query User\n");
        printf("2. Add User\n");
        printf("3. Remove User\n");
        printf("4. Add Interaction\n");
        printf("5. Remove Interaction\n");
        printf("6. Show Adjacency Matrix\n");
        printf("7. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter User ID: ");
                scanf("%s", id1);
                queryUser(&g, id1);
                break;

            case 2:
                printf("Enter new User ID: ");
                scanf("%s", id1);
                addUser(&g, id1);
                break;

            case 3:
                printf("Enter User ID to remove: ");
                scanf("%s", id1);
                removeUser(&g, id1);
                break;

            case 4:
                printf("From User: ");
                scanf("%s", id1);
                printf("To User: ");
                scanf("%s", id2);
                addInteraction(&g, id1, id2);
                break;

            case 5:
                printf("From User: ");
                scanf("%s", id1);
                printf("To User: ");
                scanf("%s", id2);
                removeInteraction(&g, id1, id2);
                break;

            case 6:
                printAdjacencyMatrix(&g);
                break;

            case 7:
                printf("Exiting...\n");
                return 0;

            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}
