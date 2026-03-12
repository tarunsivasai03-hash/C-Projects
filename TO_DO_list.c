#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define CYAN    "\033[36m"
#define BOLD    "\033[1m"

#define MAX_LEN 100
#define FILE_NAME "todo.txt"

typedef struct Task
{
    char description[MAX_LEN];
    bool completed;
    struct Task *next;
} Task;

Task *head = NULL;

Task *create_task(const char *desc, bool completed)
{
    Task *new_task = (Task *)malloc(sizeof(Task));
    strcpy(new_task->description, desc);
    new_task->completed = completed;
    new_task->next = NULL;
    return new_task;
}

void load_tasks()
{
    FILE *file = fopen(FILE_NAME, "r");
    if (!file)
        return;

    char desc[MAX_LEN];
    int completed;
    while (fscanf(file, "%99[^\n] %d\n", desc, &completed) == 2)
    {
        Task *new_task = create_task(desc, completed);
        new_task->next = head;
        head = new_task;
    }
    fclose(file);
}

void save_tasks()
{
    FILE *file = fopen(FILE_NAME, "w");
    if (!file)
        return;

    Task *curr = head;
    while (curr)
    {
        fprintf(file, "%s %d\n", curr->description, curr->completed);
        curr = curr->next;
    }
    fclose(file);
}

void clear_screen()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void add_task()
{
    char desc[MAX_LEN];
    printf("\n" CYAN "Enter task description: " RESET);
    getchar();
    fgets(desc, MAX_LEN, stdin);
    desc[strcspn(desc, "\n")] = 0;
    if (strlen(desc) == 0)
    {
        printf(RED "Task description cannot be empty!\n" RESET);
        return;
    }
    Task *new_task = create_task(desc, false);
    new_task->next = head;
    head = new_task;
    printf(GREEN "Task added successfully.\n" RESET);
}

void view_tasks()
{
    printf("\n" BOLD YELLOW "Your To-Do List:\n" RESET);
    printf(BLUE "--------------------------------------------------\n" RESET);
    Task *curr = head;
    int index = 1;
    while (curr)
    {
        printf("%2d. [%c] ", index, curr->completed ? 'X' : ' ');
        if (curr->completed)
            printf(GREEN "%s\n" RESET, curr->description);
        else
            printf("%s\n", curr->description);
        curr = curr->next;
        index++;
    }
    if (index == 1)
        printf(RED "No tasks available.\n" RESET);
    printf(BLUE "--------------------------------------------------\n" RESET);
}

void mark_complete()
{
    int index;
    view_tasks();
    printf(CYAN "Enter task number to mark as complete: " RESET);
    if (scanf("%d", &index) != 1)
    {
        printf(RED "Invalid input.\n" RESET);
        while (getchar() != '\n')
            ;
        return;
    }

    Task *curr = head;
    int i = 1;
    while (curr && i < index)
    {
        curr = curr->next;
        i++;
    }
    if (curr)
    {
        if (curr->completed)
        {
            printf(YELLOW "Task is already marked as complete.\n" RESET);
        }
        else
        {
            curr->completed = true;
            printf(GREEN "Task marked as complete.\n" RESET);
        }
    }
    else
    {
        printf(RED "Invalid task number.\n" RESET);
    }
}

void delete_task()
{
    int index;
    view_tasks();
    printf(CYAN "Enter task number to delete: " RESET);
    if (scanf("%d", &index) != 1)
    {
        printf(RED "Invalid input.\n" RESET);
        while (getchar() != '\n')
            ;
        return;
    }

    Task *curr = head, *prev = NULL;
    int i = 1;
    while (curr && i < index)
    {
        prev = curr;
        curr = curr->next;
        i++;
    }
    if (curr)
    {
        if (prev)
            prev->next = curr->next;
        else
            head = curr->next;
        free(curr);
        printf(GREEN "Task deleted.\n" RESET);
    }
    else
    {
        printf(RED "Invalid task number.\n" RESET);
    }
}

void menu()
{
    int choice;
    while (1)
    {
        clear_screen();
        printf(BOLD CYAN "========================================\n" RESET);
        printf(BOLD YELLOW "           TO-DO LIST MANAGER         \n" RESET);
        printf(BOLD CYAN "========================================\n" RESET);
        printf(GREEN "1.  Add Task\n" RESET);
        printf(YELLOW "2.  View Tasks\n" RESET);
        printf(BLUE "3.  Mark Task Complete\n" RESET);
        printf(RED "4.  Delete Task\n" RESET);
        printf(CYAN "5.  Save & Exit\n" RESET);
        printf(BOLD "----------------------------------------\n" RESET);
        printf("Choose an option (1-5): ");
        if (scanf("%d", &choice) != 1)
        {
            printf(RED "Invalid input.\n" RESET);
            while (getchar() != '\n')
                ;
            continue;
        }

        switch (choice)
        {
        case 1:
            add_task();
            break;
        case 2:
            view_tasks();
            break;
        case 3:
            mark_complete();
            break;
        case 4:
            delete_task();
            break;
        case 5:
            save_tasks();
            printf(GREEN "Goodbye!\n" RESET);
            exit(0);
        default:
            printf(RED "Invalid choice. Please select 1-5.\n" RESET);
        }
        printf("\nPress Enter to continue...");
        getchar();
        getchar();
    }
}

int main()
{
    load_tasks();
    menu();
    return 0;
}
