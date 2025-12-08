#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_HISTORY 50
#define URL_LEN 100

typedef struct {
    char urls[MAX_HISTORY][URL_LEN];
    int top;
} Stack;

Stack history;

// Check if stack full
int isFull() {
    return history.top == MAX_HISTORY - 1;
}

// Check if stack empty
int isEmpty() {
    return history.top == -1;
}

// Push URL onto stack
void visitPage() {
    if (isFull()) {
        printf("History is full. Cannot visit new pages.\n");
        return;
    }
    char url[URL_LEN];
    printf("Enter URL to visit: ");
    fgets(url, URL_LEN, stdin);
    url[strcspn(url, "\n")] = '\0';

    history.top++;
    strcpy(history.urls[history.top], url);
    printf("Visited: %s\n", url);
}

// Pop (go back)
void goBack() {
    if (isEmpty()) {
        printf("History empty. No previous pages.\n");
        return;
    }
    printf("Going back from: %s\n", history.urls[history.top]);
    history.top--;

    if (!isEmpty())
        printf("Current page: %s\n", history.urls[history.top]);
    else
        printf("No pages left in history.\n");
}

// Peek current page
void peekCurrent() {
    if (isEmpty()) {
        printf("No pages visited yet.\n");
        return;
    }
    printf("Current page: %s\n", history.urls[history.top]);
}

// View full history
void viewHistory() {
    if (isEmpty()) {
        printf("History is empty.\n");
        return;
    }
    printf("\n--- Browser History (Latest to Oldest) ---\n");
    int i;
    for (i = history.top; i >= 0; --i) {
        printf("%d. %s\n", history.top - i + 1, history.urls[i]);
    }
    printf("------------------------------------------\n");
}

// Clear history
void clearHistory() {
    history.top = -1;
    printf("Browser history cleared.\n");
}

void menu() {
    printf("\n=== BROWSER HISTORY (STACK SIMULATION) ===\n");
    printf("1. Visit a Page\n");
    printf("2. Go Back\n");
    printf("3. View History\n");
    printf("4. Show Current Page\n");
    printf("5. Clear History\n");
    printf("6. Exit\n");
    printf("Enter choice: ");
}

int main() {
    history.top = -1;
    int choice;

    while (1) {
        menu();
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');  // clean buffer
            printf("Invalid choice.\n");
            continue;
        }
        while (getchar() != '\n'); // flush newline

        switch (choice) {
            case 1: visitPage(); break;
            case 2: goBack(); break;
            case 3: viewHistory(); break;
            case 4: peekCurrent(); break;
            case 5: clearHistory(); break;
            case 6: printf("Exiting...\n"); return 0;
            default: printf("Invalid option.\n");
        }
    }
    return 0;
}
