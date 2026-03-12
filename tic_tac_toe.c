#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define PLAYER_SYMBOL 'X'
#define COMPUTER_SYMBOL 'O'

typedef struct {
    int player;
    int computer;
    int draw;
} Score;

int difficulty;
Score score = {0, 0, 0};

void input_difficulty(void);
void clear_screen(void);
void print_board(char board[BOARD_SIZE][BOARD_SIZE]);
int check_win(char board[BOARD_SIZE][BOARD_SIZE], char player);
int check_draw(char board[BOARD_SIZE][BOARD_SIZE]);
void play_game(void);
void player_move(char board[BOARD_SIZE][BOARD_SIZE]);
void computer_move(char board[BOARD_SIZE][BOARD_SIZE]);
int is_valid_move(char board[BOARD_SIZE][BOARD_SIZE], int row, int col);

int main(void) {
    srand((unsigned int)time(NULL));
    int choice;
    input_difficulty();
    do {
        play_game();
        printf("\nPlay again? (1 for yes, 0 for no): ");
        while (scanf("%d", &choice) != 1 || (choice != 0 && choice != 1)) {
            printf("Invalid input. Enter 1 or 0: ");
            while (getchar() != '\n');
        }
    } while (choice == 1);
    printf("\nBye Bye, thanks for playing.\n");
    return 0;
}

void play_game(void) {
    char board[BOARD_SIZE][BOARD_SIZE] = {
        {' ', ' ', ' '},
        {' ', ' ', ' '},
        {' ', ' ', ' '}
    };
    char current_player = rand() % 2 == 0 ? PLAYER_SYMBOL : COMPUTER_SYMBOL;

    printf("\n%s starts!\n", current_player == PLAYER_SYMBOL ? "Player (X)" : "Computer (O)");
    print_board(board);

    while (1) {
        if (current_player == PLAYER_SYMBOL) {
            player_move(board);
            print_board(board);
            if (check_win(board, PLAYER_SYMBOL)) {
                score.player++;
                printf("Congratulations! You have won!\n");
                break;
            }
            current_player = COMPUTER_SYMBOL;
        } else {
            computer_move(board);
            print_board(board);
            if (check_win(board, COMPUTER_SYMBOL)) {
                score.computer++;
                printf("I won! But you played well...\n");
                break;
            }
            current_player = PLAYER_SYMBOL;
        }

        if (check_draw(board)) {
            score.draw++;
            printf("\nIt's a draw!\n");
            break;
        }
    }
}

int is_valid_move(char board[BOARD_SIZE][BOARD_SIZE], int row, int col) {
    return row >= 0 && row < BOARD_SIZE && col >= 0 && col < BOARD_SIZE && board[row][col] == ' ';
}

void player_move(char board[BOARD_SIZE][BOARD_SIZE]) {
    int empty_count = 0, last_row = -1, last_col = -1;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == ' ') {
                empty_count++;
                last_row = i;
                last_col = j;
            }
        }
    }

    if (empty_count == 1) {
        board[last_row][last_col] = PLAYER_SYMBOL;
        return;
    }

    int row, col;
    do {
        printf("\nPlayer %c's turn.", PLAYER_SYMBOL);
        printf("\nEnter row and column (1-3) for %c (row col): ", PLAYER_SYMBOL);
        while (scanf("%d %d", &row, &col) != 2) {
            printf("Invalid input. Enter two numbers (row col): ");
            while (getchar() != '\n');
        }
        row--; col--;
        if (!is_valid_move(board, row, col)) {
            printf("Invalid move. Try again.\n");
        }
    } while (!is_valid_move(board, row, col));
    board[row][col] = PLAYER_SYMBOL;
}

void computer_move(char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == ' ') {
                board[i][j] = COMPUTER_SYMBOL;
                if (check_win(board, COMPUTER_SYMBOL)) return;
                board[i][j] = ' ';
            }
        }
    }
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == ' ') {
                board[i][j] = PLAYER_SYMBOL;
                if (check_win(board, PLAYER_SYMBOL)) {
                    board[i][j] = COMPUTER_SYMBOL;
                    return;
                }
                board[i][j] = ' ';
            }
        }
    }
    if (difficulty == 2) {
        if (board[1][1] == ' ') {
            board[1][1] = COMPUTER_SYMBOL;
            return;
        }
        int corners[4][2] = {{0,0},{0,2},{2,0},{2,2}};
        for (int i = 0; i < 4; i++) {
            int r = corners[i][0], c = corners[i][1];
            if (board[r][c] == ' ') {
                board[r][c] = COMPUTER_SYMBOL;
                return;
            }
        }
    }
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == ' ') {
                board[i][j] = COMPUTER_SYMBOL;
                return;
            }
        }
    }
}

int check_win(char board[BOARD_SIZE][BOARD_SIZE], char player) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player) return 1;
        if (board[0][i] == player && board[1][i] == player && board[2][i] == player) return 1;
    }
    if ((board[0][0] == player && board[1][1] == player && board[2][2] == player) ||
        (board[2][0] == player && board[1][1] == player && board[0][2] == player)) return 1;
    return 0;
}

int check_draw(char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++)
        for (int j = 0; j < BOARD_SIZE; j++)
            if (board[i][j] == ' ') return 0;
    return 1;
}

void print_board(char board[BOARD_SIZE][BOARD_SIZE]) {
    clear_screen();
    printf("Score - Player (%c): %d, Computer (%c): %d, Draws: %d\n",
           PLAYER_SYMBOL, score.player, COMPUTER_SYMBOL, score.computer, score.draw);
    printf("\nTic-Tac-Toe\n\n");
    printf("    1   2   3\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("  -------------\n");
        printf("%d |", i + 1);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf(" %c |", board[i][j]);
        }
        printf("\n");
    }
    printf("  -------------\n\n");
}

void input_difficulty(void) {
    while (1) {
        printf("\nSelect difficulty level:");
        printf("\n1. Human (Standard)");
        printf("\n2. God (Impossible to win)");
        printf("\nEnter your choice: ");
        if (scanf("%d", &difficulty) != 1) {
            printf("\nInvalid input. Enter 1 or 2.\n");
            while (getchar() != '\n');
            continue;
        }
        if (difficulty != 1 && difficulty != 2) {
            printf("\nIncorrect choice, enter (1/2)!!\n");
        } else {
            break;
        }
    }
}

void clear_screen(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}
