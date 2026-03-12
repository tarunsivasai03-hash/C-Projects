#include <stdio.h>
#include <string.h>
#ifdef _WIN32
#include <conio.h>
#else
#include <unistd.h>
#include <termios.h>
#endif

#define MAX_USERS 10
#define CREDENTIAL_LENGTH 30

typedef struct {
    char username[CREDENTIAL_LENGTH];
    char password[CREDENTIAL_LENGTH];
} User;

User users[MAX_USERS];
int user_count = 0;

void register_user();
int login_user();
void fix_fgets_input(char*);
void input_credentials(char* username, char* password);
int username_exists(const char* username);

int main() {
    int option;
    int user_index;
    while (1) {
        printf("\nWelcome to User Management");
        printf("\n1. Register");
        printf("\n2. Login");
        printf("\n3. Exit");
        printf("\nSelect an option: ");
        if (scanf("%d", &option) != 1) {
            while (getchar() != '\n');
            printf("\nInvalid input. Please enter a number.\n");
            continue;
        }
        while (getchar() != '\n');

        switch (option) {
        case 1:
            register_user();
            break;
        case 2:
            user_index = login_user();
            if (user_index >= 0) {
                printf("\nLogin successful! Welcome, %s!\n", users[user_index].username);
            } else {
                printf("\nLogin failed! Incorrect username or password.\n");
            }
            break;
        case 3:
            printf("\nExiting Program.\n");
            return 0;
        default:
            printf("\nInvalid option. Please try again.\n");
            break;
        }
    }
    return 0;
}

int username_exists(const char* username) {
    for (int i = 0; i < user_count; i++) {
        if (strcmp(username, users[i].username) == 0) {
            return 1;
        }
    }
    return 0;
}

void register_user() {
    if (user_count == MAX_USERS) {
        printf("\nMaximum %d users are supported! No more registrations allowed!\n", MAX_USERS);
        return;
    }

    char username[CREDENTIAL_LENGTH];
    char password[CREDENTIAL_LENGTH];

    printf("\nRegister a new user");
    while (1) {
        printf("\nEnter username: ");
        fgets(username, CREDENTIAL_LENGTH, stdin);
        fix_fgets_input(username);

        if (username_exists(username)) {
            printf("Username already exists. Please choose another.\n");
        } else if (strlen(username) == 0) {
            printf("Username cannot be empty. Please try again.\n");
        } else {
            break;
        }
    }

    printf("Enter password (masking enabled): ");
    input_credentials(NULL, password);

    strncpy(users[user_count].username, username, CREDENTIAL_LENGTH);
    strncpy(users[user_count].password, password, CREDENTIAL_LENGTH);
    user_count++;
    printf("\nRegistration successful!\n");
}

int login_user() {
    char username[CREDENTIAL_LENGTH];
    char password[CREDENTIAL_LENGTH];

    printf("\nEnter username: ");
    fgets(username, CREDENTIAL_LENGTH, stdin);
    fix_fgets_input(username);

    printf("Enter password (masking enabled): ");
    input_credentials(NULL, password);

    for (int i = 0; i < user_count; i++) {
        if (strcmp(username, users[i].username) == 0 &&
            strcmp(password, users[i].password) == 0) {
            return i;
        }
    }
    return -1;
}

void input_credentials(char* username, char* password) {
    if (username != NULL) {
        printf("\nEnter username: ");
        fgets(username, CREDENTIAL_LENGTH, stdin);
        fix_fgets_input(username);
    }
#ifdef _WIN32
    int i = 0;
    char ch;
    while ((ch = _getch()) != '\r' && ch != '\n') {
        if (ch == '\b' || ch == 127) {
            if (i > 0) {
                i--;
                printf("\b \b");
            }
        } else if (i < CREDENTIAL_LENGTH - 1 && ch >= 32 && ch <= 126) {
            password[i++] = ch;
            printf("*");
        }
    }
    password[i] = '\0';
    printf("\n");
#else
    struct termios old_props, new_props;
    tcgetattr(STDIN_FILENO, &old_props);
    new_props = old_props;
    new_props.c_lflag &= ~(ECHO | ICANON);
    tcsetattr(STDIN_FILENO, TCSANOW, &new_props);

    char ch;
    int i = 0;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        if (ch == '\b' || ch == 127) {
            if (i > 0) {
                i--;
                printf("\b \b");
            }
        } else if (i < CREDENTIAL_LENGTH - 1 && ch >= 32 && ch <= 126) {
            password[i++] = ch;
            printf("*");
        }
    }
    password[i] = '\0';
    tcsetattr(STDIN_FILENO, TCSANOW, &old_props);
    printf("\n");
#endif
}

void fix_fgets_input(char* string) {
    int index = strcspn(string, "\n");
    string[index] = '\0';
}
