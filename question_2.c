#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 100
#define APPROVED_FILE "approved_commands.txt"
#define REVIEW_FILE "review.log"
#define MAX_COMMANDS 40
#define EDIT_DISTANCE_THRESHOLD 3

/* ----------------- BST Node ----------------- */

typedef struct Node {
    char command[MAX_COMMAND_LENGTH];
    struct Node* left;
    struct Node* right;
} Node;

/* ----------------- Utility ----------------- */

Node* createNode(char* command) {
    Node* newNode = malloc(sizeof(Node));
    if (!newNode) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    strcpy(newNode->command, command);
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

Node* insert(Node* root, char* command) {
    if (root == NULL)
        return createNode(command);

    if (strcmp(command, root->command) < 0)
        root->left = insert(root->left, command);
    else if (strcmp(command, root->command) > 0)
        root->right = insert(root->right, command);

    return root;
}

Node* search(Node* root, char* command) {
    if (!root)
        return NULL;

    int cmp = strcmp(command, root->command);

    if (cmp == 0)
        return root;
    else if (cmp < 0)
        return search(root->left, command);
    else
        return search(root->right, command);
}

/* ----------------- Edit Distance ----------------- */

int min(int a, int b, int c) {
    int m = a < b ? a : b;
    return m < c ? m : c;
}

int editDistance(char* s1, char* s2) {
    int len1 = strlen(s1);
    int len2 = strlen(s2);

    int dp[len1 + 1][len2 + 1];

    for (int i = 0; i <= len1; i++)
        for (int j = 0; j <= len2; j++) {
            if (i == 0)
                dp[i][j] = j;
            else if (j == 0)
                dp[i][j] = i;
            else if (s1[i - 1] == s2[j - 1])
                dp[i][j] = dp[i - 1][j - 1];
            else
                dp[i][j] = 1 + min(
                    dp[i - 1][j],     // delete
                    dp[i][j - 1],     // insert
                    dp[i - 1][j - 1]  // replace
                );
        }

    return dp[len1][len2];
}

/* ----------------- Suggest Closest ----------------- */

void findClosest(Node* root, char* input, char* bestMatch, int* minDist) {
    if (!root) return;

    int dist = editDistance(input, root->command);

    if (dist < *minDist) {
        *minDist = dist;
        strcpy(bestMatch, root->command);
    }

    findClosest(root->left, input, bestMatch, minDist);
    findClosest(root->right, input, bestMatch, minDist);
}

/* ----------------- Logging ----------------- */

void logUnrecognized(char* command) {
    FILE* fp = fopen(REVIEW_FILE, "a");
    if (!fp) return;

    fprintf(fp, "Unrecognized Command: %s\n", command);
    fclose(fp);
}

/* ----------------- Free BST ----------------- */

void freeTree(Node* root) {
    if (!root) return;
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

/* ----------------- Load Commands ----------------- */

Node* loadCommands() {
    FILE* fp = fopen(APPROVED_FILE, "r");
    if (!fp) {
        printf("Approved command file not found.\n");
        exit(1);
    }

    Node* root = NULL;
    char command[MAX_COMMAND_LENGTH];
    int count = 0;

    while (fgets(command, sizeof(command), fp) && count < MAX_COMMANDS) {
        command[strcspn(command, "\n")] = '\0';  // remove newline
        root = insert(root, command);
        count++;
    }

    fclose(fp);
    return root;
}

/* ----------------- Main ----------------- */

int main() {

    Node* root = loadCommands();
    char input[MAX_COMMAND_LENGTH];

    printf("Industrial Control Terminal Ready\n");

    while (1) {

        printf("\nEnter Command (type EXIT to quit): ");
        scanf("%s", input);

        if (strcmp(input, "EXIT") == 0)
            break;

        Node* result = search(root, input);

        if (result) {
            printf("Command '%s' executed successfully.\n", input);
        } else {

            char suggestion[MAX_COMMAND_LENGTH] = "";
            int minDist = 1000;

            findClosest(root, input, suggestion, &minDist);

            if (minDist <= EDIT_DISTANCE_THRESHOLD) {
                printf("Did you mean: %s ?\n", suggestion);
            } else {
                printf("Command rejected. Logged for review.\n");
                logUnrecognized(input);
            }
        }
    }

    freeTree(root);

    printf("System shutting down.\n");
    return 0;
}
