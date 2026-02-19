#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>
#include <unistd.h>
#include <sys/select.h>

#define MAX_EVENTS 20
#define SAVE_FILE "events.dat"

typedef struct Event {
    int id;
    float power;
    float voltage;
    float frequency;
    char fault[50];
    struct Event* next;
    struct Event* prev;
} Event;

Event* head = NULL;
Event* tail = NULL;
Event* cursor = NULL;

int size = 0;
int event_counter = 1;
bool live_mode = true;

/* ----------------- Non-blocking input ----------------- */

int kbhit() {
    struct timeval tv = {0L, 0L};
    fd_set fds;
    FD_ZERO(&fds);
    FD_SET(0, &fds);
    return select(1, &fds, NULL, NULL, &tv);
}

/* ----------------- Event Management ----------------- */

Event* createEvent(int id, float power, float voltage, float frequency, const char* fault) {
    Event* newEvent = malloc(sizeof(Event));
    if (!newEvent) {
        printf("Memory allocation failed\n");
        exit(1);
    }

    newEvent->id = id;
    newEvent->power = power;
    newEvent->voltage = voltage;
    newEvent->frequency = frequency;
    strcpy(newEvent->fault, fault);
    newEvent->next = NULL;
    newEvent->prev = NULL;

    return newEvent;
}

void removeOldestEvent() {
    if (!head) return;

    Event* temp = head;
    head = head->next;

    if (head)
        head->prev = NULL;
    else
        tail = NULL;

    if (cursor == temp)
        cursor = head;

    free(temp);
    size--;
}

void appendEvent(Event* newEvent) {
    if (size == MAX_EVENTS)
        removeOldestEvent();

    if (!head) {
        head = tail = newEvent;
    } else {
        tail->next = newEvent;
        newEvent->prev = tail;
        tail = newEvent;
    }

    size++;
}

/* ----------------- Display ----------------- */

void displayEvent(Event* e) {
    if (!e) return;

    printf("--------------------------------------------------\n");
    printf("Event ID      : %d\n", e->id);
    printf("Power         : %.2f Watts\n", e->power);
    printf("Voltage       : %.2f Volts\n", e->voltage);
    printf("Frequency     : %.2f Hz\n", e->frequency);
    printf("Fault Status  : %s\n", e->fault);
    printf("--------------------------------------------------\n");
}

/* ----------------- Persistence ----------------- */

void saveSessionState() {
    FILE* fp = fopen(SAVE_FILE, "w");
    if (!fp) return;

    int cursor_id = cursor ? cursor->id : -1;

    fprintf(fp, "COUNTER %d\n", event_counter);
    fprintf(fp, "CURSOR %d\n", cursor_id);

    Event* temp = head;
    while (temp) {
        fprintf(fp, "%d %.2f %.2f %.2f %s\n",
                temp->id,
                temp->power,
                temp->voltage,
                temp->frequency,
                temp->fault);
        temp = temp->next;
    }

    fclose(fp);
}

void loadSessionState() {
    FILE* fp = fopen(SAVE_FILE, "r");
    if (!fp) return;

    int saved_cursor_id;

    fscanf(fp, "COUNTER %d\n", &event_counter);
    fscanf(fp, "CURSOR %d\n", &saved_cursor_id);

    int id;
    float p, v, f;
    char fault[50];

    while (fscanf(fp, "%d %f %f %f %s\n", &id, &p, &v, &f, fault) == 5) {
        appendEvent(createEvent(id, p, v, f, fault));
    }

    cursor = head;
    while (cursor && cursor->id != saved_cursor_id)
        cursor = cursor->next;

    if (!cursor)
        cursor = head;

    fclose(fp);
}

/* ----------------- Auto Event Generator ----------------- */

void generateAutoEvent() {

    float power = rand() % 500 + 100;        // 100–600 Watts
    float voltage = rand() % 20 + 220;       // 220–240 Volts
    float frequency = 49.0 + (rand() % 20) / 10.0;  // 49.0–51.0 Hz

    char fault[50] = "None";

    if (voltage < 222 || voltage > 238)
        strcpy(fault, "Voltage Instability");

    Event* e = createEvent(event_counter++, power, voltage, frequency, fault);
    appendEvent(e);

    if (live_mode) {
        cursor = tail;
        displayEvent(cursor);
    }
}

/* ----------------- Navigation ----------------- */

void moveNext() {
    if (cursor && cursor->next) {
        cursor = cursor->next;
        displayEvent(cursor);
    } else {
        printf("Already at newest event.\n");
    }
}

void movePrevious() {
    if (cursor && cursor->prev) {
        cursor = cursor->prev;
        displayEvent(cursor);
    } else {
        printf("Already at oldest event.\n");
    }
}

/* ----------------- Clear ----------------- */

void clearEvents() {
    Event* temp = head;
    while (temp) {
        Event* next = temp->next;
        free(temp);
        temp = next;
    }
    head = tail = cursor = NULL;
    size = 0;
}

/* ----------------- Main ----------------- */

int main() {

    srand(time(NULL));

    printf("Smart Energy Meter Gateway Booting...\n");

    loadSessionState();

    if (head && !cursor)
        cursor = head;

    printf("System Running (Auto Event Stream Enabled)\n");
    printf("Commands: n (next), p (previous), r (live on), h (live off), c (clear), x (exit)\n");

    while (1) {

        sleep(2);  // Auto event every 2 seconds
        generateAutoEvent();

        if (kbhit()) {
            char command;
            scanf(" %c", &command);

            if (command == 'n')
                moveNext();

            else if (command == 'p')
                movePrevious();

            else if (command == 'r') {
                live_mode = true;
                printf("Live mode ENABLED\n");
            }

            else if (command == 'h') {
                live_mode = false;
                printf("Live mode DISABLED\n");
            }

            else if (command == 'c') {
              clearEvents();

              event_counter = 1;   // Reset ID counter

              remove(SAVE_FILE);   // Delete persistence file

              printf("All events cleared. System reset.\n");
            }

            else if (command == 'x') {
                saveSessionState();
                clearEvents();
                printf("Session saved. System shutting down.\n");
                break;
            }
        }
    }

    return 0;
}
