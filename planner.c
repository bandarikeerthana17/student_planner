#include <stdio.h>
#include <string.h>
#include <time.h>

struct StudentTask {
    int id;
    char type[20];
    char name[50];
    char date[15];
    char time[10];
    int done;
};

struct StudentTask tasks[100];
int totalTasks = 0;
int id = 1;

// Function to get today's date
void getDate(char today[]) {
    time_t now = time(NULL);
    struct tm *current = localtime(&now);

    strftime(today, 15, "%Y-%m-%d", current);
}

// Add a new class, task or exam
void addTask() {
    int choice;

    if (totalTasks >= 100) {
        printf("\nPlanner is full!\n");
        return;
    }

    printf("\nWhat do you want to add?\n");
    printf("1. Class\n");
    printf("2. Task\n");
    printf("3. Exam\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    if (choice == 1)
        strcpy(tasks[totalTasks].type, "Class");
    else if (choice == 2)
        strcpy(tasks[totalTasks].type, "Task");
    else if (choice == 3)
        strcpy(tasks[totalTasks].type, "Exam");
    else {
        printf("\nInvalid choice!\n");
        return;
    }

    tasks[totalTasks].id = id++;

    printf("Enter name: ");
    scanf(" %49[^\n]", tasks[totalTasks].name);

    printf("Enter date (YYYY-MM-DD): ");
    scanf("%14s", tasks[totalTasks].date);

    printf("Enter time (HH:MM): ");
    scanf("%9s", tasks[totalTasks].time);

    tasks[totalTasks].done = 0;
    totalTasks++;

    printf("\nAdded successfully!\n");
}

// Show today's classes and tasks in time order
void todaySchedule() {
    char today[15];
    int found = 0;

    getDate(today);

    // Sort events according to date and time
    for (int i = 0; i < totalTasks; i++) {
        for (int j = i + 1; j < totalTasks; j++) {

            if (strcmp(tasks[i].date, tasks[j].date) > 0 ||
               (strcmp(tasks[i].date, tasks[j].date) == 0 &&
                strcmp(tasks[i].time, tasks[j].time) > 0)) {

                struct StudentTask temp = tasks[i];
                tasks[i] = tasks[j];
                tasks[j] = temp;
            }
        }
    }

    printf("\n----- TODAY'S SCHEDULE -----\n");

    for (int i = 0; i < totalTasks; i++) {

        if (strcmp(tasks[i].date, today) == 0) {

            printf("\nID: %d", tasks[i].id);
            printf("\nType: %s", tasks[i].type);
            printf("\nName: %s", tasks[i].name);
            printf("\nTime: %s", tasks[i].time);

            printf("\nStatus: %s\n",
                   tasks[i].done ? "Completed" : "Pending");

            found = 1;
        }
    }

    if (found == 0)
        printf("Nothing planned for today!\n");
}

// Mark a task as completed
void completeTask() {
    int taskId, found = 0;

    printf("\nEnter the Task ID: ");
    scanf("%d", &taskId);

    for (int i = 0; i < totalTasks; i++) {

        if (tasks[i].id == taskId &&
            strcmp(tasks[i].type, "Task") == 0) {

            tasks[i].done = 1;
            printf("\nGreat! Task completed successfully.\n");

            found = 1;
            break;
        }
    }

    if (found == 0)
        printf("\nTask not found!\n");
}

// Show tasks and exams due this week
void weeklyTasks() {
    char startDate[15], endDate[15];
    time_t now = time(NULL);
    struct tm week = *localtime(&now);

    int day = (week.tm_wday + 6) % 7;

    week.tm_mday -= day;
    week.tm_hour = 12;
    mktime(&week);

    strftime(startDate, 15, "%Y-%m-%d", &week);

    week.tm_mday += 6;
    mktime(&week);

    strftime(endDate, 15, "%Y-%m-%d", &week);

    int found = 0;

    printf("\n----- THIS WEEK'S TASKS -----\n");

    for (int i = 0; i < totalTasks; i++) {

        if (strcmp(tasks[i].date, startDate) >= 0 &&
            strcmp(tasks[i].date, endDate) <= 0 &&
            (strcmp(tasks[i].type, "Task") == 0 ||
             strcmp(tasks[i].type, "Exam") == 0)) {

            printf("\n%s - %s", tasks[i].name, tasks[i].date);

            if (tasks[i].done)
                printf(" (Completed)");

            found = 1;
        }
    }

    if (found == 0)
        printf("\nNo upcoming deadlines this week!\n");
}

// Check if a day has too many pending tasks
void checkBusyDays() {
    int count, found = 0;

    printf("\n----- BUSY DAY CHECK -----\n");

    for (int i = 0; i < totalTasks; i++) {

        if (strcmp(tasks[i].type, "Task") != 0 ||
            tasks[i].done == 1)
            continue;

        count = 0;

        for (int j = 0; j < totalTasks; j++) {

            if (strcmp(tasks[j].type, "Task") == 0 &&
                strcmp(tasks[i].date, tasks[j].date) == 0 &&
                tasks[j].done == 0) {
                count++;
            }
        }

        int alreadyChecked = 0;

        for (int j = 0; j < i; j++) {
            if (strcmp(tasks[i].date, tasks[j].date) == 0 &&
                strcmp(tasks[j].type, "Task") == 0) {
                alreadyChecked = 1;
                break;
            }
        }

        if (count > 3 && alreadyChecked == 0) {
            printf("\nWarning! You have %d pending tasks on %s.",
                   count, tasks[i].date);
            found = 1;
        }
    }

    if (found == 0)
        printf("Your schedule looks good!\n");
}

// Main program
int main() {
    int choice;

    printf("================================\n");
    printf("       WELCOME TO STUDENT PLANNER\n");
    printf("================================\n");

    do {
        printf("\n\n1. Add Class, Task or Exam");
        printf("\n2. View Today's Schedule");
        printf("\n3. Mark Task as Completed");
        printf("\n4. View Weekly Deadlines");
        printf("\n5. Check Busy Days");
        printf("\n6. Exit");

        printf("\n\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {

            case 1:
                addTask();
                break;

            case 2:
                todaySchedule();
                break;

            case 3:
                completeTask();
                break;

            case 4:
                weeklyTasks();
                break;

            case 5:
                checkBusyDays();
                break;

            case 6:
                printf("\nThank you for using Student Planner!\n");
                break;

            default:
                printf("\nPlease enter a valid choice.\n");
        }

    } while (choice != 6);

    return 0;
}