#include <stdio.h>
#include <string.h>

#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"

void remove_newline(char* str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n')
        str[len - 1] = '\0';
}

int main() {
    char name1[30], name2[30];
    char temp1[30], temp2[30];
    int i, j, count = 0;

    printf("\t\tDon't use space and capital letters\n\n");
    printf("Enter the first name: ");
    scanf("%s", name1);
    printf("Enter the second name: ");
    scanf("%s", name2);

    strcpy(temp1, name1);
    strcpy(temp2, name2);

    for (i = 0; i < strlen(temp1); i++) {
        for (j = 0; j < strlen(temp2); j++) {
            if (temp1[i] == temp2[j]) {
                temp1[i] = '*'; 
                temp2[j] = '*';
                break;
            }
        }
    }

    for (i = 0; i < strlen(temp1); i++) {
        if (temp1[i] != '*') count++;
    }
    for (i = 0; i < strlen(temp2); i++) {
        if (temp2[i] != '*') count++;
    }

    char flames[] = "FLAMES";
    int len = 6;
    int index = 0;

    while (len > 1) {
        index = (count % len) - 1;

        if (index >= 0) {
            for (i = index; i < len - 1; i++) {
                flames[i] = flames[i + 1];
            }
        } else {
            index = len - 1;
        }

        len--;
        flames[len] = '\0'; 
    }

    char result;
    result = flames[0];

    printf("\nThis person is: ");
    switch (result) {
        case 'F': printf(GREEN "Friend\n" RESET); break;
        case 'L': printf(RED "Lover\n" RESET); break;
        case 'A': printf(YELLOW "Affectionate\n" RESET); break;
        case 'M': printf(MAGENTA "Marriage\n" RESET); break;
        case 'E': printf(CYAN "Enemies\n" RESET); break;
        case 'S': printf(BLUE "Sibling\n" RESET); break;
        default: printf("Unknown\n");
    }

    return 0;
}
