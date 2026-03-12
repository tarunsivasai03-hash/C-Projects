#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

#define TIME_BUF_SIZE 50
#define DATE_BUF_SIZE 100

// ANSI color codes
#define COLOR_GREEN   "\033[1;32m"
#define COLOR_CYAN    "\033[1;36m"
#define COLOR_RESET   "\033[0m"

void fill_time(char*, int);
void fill_date(char*);
int input_format();
void clear_screen();
void sleep_one_second();

int main() {
    char time[TIME_BUF_SIZE], date[DATE_BUF_SIZE];
    int format = input_format();

    while (1) {
        fill_time(time, format);
        fill_date(date);
        clear_screen();
        printf(COLOR_GREEN "Current Time: %s\n" COLOR_RESET, time);
        printf(COLOR_CYAN "Date: %s\n" COLOR_RESET, date);
        sleep_one_second();
    }
    return 0;
}

void clear_screen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void sleep_one_second() {
#ifdef _WIN32
    Sleep(1000);
#else
    sleep(1);
#endif
}

int input_format() {
    int format = 2;
    printf("\nChoose the time format: ");
    printf("\n1. 24 Hour format");
    printf("\n2. 12 Hour format (default)");
    printf("\nMake a choice (1/2): ");
    if (scanf("%d", &format) != 1 || (format != 1 && format != 2)) {
        printf("Invalid input. Using 12 Hour format by default.\n");
        format = 2;
        while (getchar() != '\n');
    }
    return format;
}

void fill_date(char* buffer) {
    time_t raw_time = time(NULL);
    struct tm *current_time = localtime(&raw_time);
    strftime(buffer, DATE_BUF_SIZE, "%A %B %d %Y", current_time);
}

void fill_time(char* buffer, int format) {
    time_t raw_time = time(NULL);
    struct tm *current_time = localtime(&raw_time);
    if (format == 1) {
        strftime(buffer, TIME_BUF_SIZE, "%H:%M:%S", current_time);
    } else {
        strftime(buffer, TIME_BUF_SIZE, "%I:%M:%S %p", current_time);
    }
}