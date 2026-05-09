#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#define MAX 100
// ---------------- STRICT INTEGER VALIDATION ----------------
int getInt() {
    char input[100];
    int x;
    char extra;
    while (1) {
        fgets(input, sizeof(input), stdin);
        if (sscanf(input, "%d %c", &x, &extra) == 1) {
            return x;
        }
        printf("Invalid input! Enter a valid integer: ");
    }
}
// ---------------- STRING VALIDATION ----------------
void getString(char str[]) {
    char temp[100];
    while (1) {
        fgets(temp, sizeof(temp), stdin);
        temp[strcspn(temp, "\n")] = '\0';
        int valid = 1;
        if (strlen(temp) == 0)
            valid = 0;
        for (int i = 0; temp[i]; i++) {
            if (!isalpha(temp[i])) {
                valid = 0;
                break;
            }
        }
        if (valid) {
            strcpy(str, temp);
            return;
        }
        printf("Invalid input! Enter only alphabets: ");
    }
}
// ---------------- STACK ----------------
struct Stack {
    int top;
    int arr[MAX];
};
void push(struct Stack *s, int x) {
    if (s->top == MAX - 1) {
        printf("Stack Overflow!\n");
        return;
    }
    s->arr[++s->top] = x;
}
int pop(struct Stack *s) {
    if (s->top == -1) {
        printf("Stack Underflow!\n");
        return -1;
    }
    return s->arr[s->top--];
}
// ---------------- QUEUE ----------------
struct Queue {
    int front, rear;
    char players[10][50];
};
void enqueue(struct Queue *q, char name[]) {
    if (q->rear == 9) {
        printf("Queue Full!\n");
        return;
    }
    if (q->rear == -1)
        q->front = 0;
    strcpy(q->players[++q->rear], name);
}
// ---------------- LEADERBOARDS ----------------
struct Player {
    char name[50];
    int score;
};
struct Player numberLB[MAX], expressionLB[MAX], battleLB[MAX];
int numSize = 0;
int expSize = 0;
int batSize = 0;
void addScore(struct Player lb[], int *size, char name[], int score) {
    if (*size >= MAX) {
        printf("Leaderboard Full!\n");
        return;
    }
    strcpy(lb[*size].name, name);
    lb[*size].score = score;
    (*size)++;
}
void showLeaderboard(struct Player lb[], int size, char title[]) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = i + 1; j < size; j++) {
            if (lb[j].score > lb[i].score) {
                struct Player temp = lb[i];
                lb[i] = lb[j];
                lb[j] = temp;
            }
        }
    }
    printf("\n%s Leaderboard:\n", title);
    if (size == 0) {
        printf("No scores yet!\n");
        return;
    }
    for (int i = 0; i < size; i++) {
        printf("%s - %d\n", lb[i].name, lb[i].score);
    }
}
// ---------------- NUMBER GUESS GAME ----------------
void numberGuess() {
    struct Queue q;
    q.front = q.rear = -1;
    int n;
    do {
        printf("\nEnter number of players (1-10): ");
        n = getInt();
        if (n < 1 || n > 10)
            printf("Invalid! Enter between 1 and 10.\n");
    } while (n < 1 || n > 10);
    char name[50];
    for (int i = 0; i < n; i++) {
        printf("Enter player name: ");
        getString(name);
        enqueue(&q, name);
    }
    printf("\n===== NUMBER GUESS GAME =====\n");
    for (int i = q.front; i <= q.rear; i++) {
        int num = rand() % 100 + 1;
        struct Stack s;
        s.top = -1;
        int guess;
        int attempts = 0;
        printf("\n%s's turn:\n", q.players[i]);
        do {
            printf("Enter guess (1-100): ");
            guess = getInt();
            if (guess < 1 || guess > 100) {
                printf("Enter between 1 and 100 only!\n");
                continue;
            }
            push(&s, guess);
            attempts++;
            if (guess > num)
                printf("Too high!\n");
            else if (guess < num)
                printf("Too low!\n");
        } while (guess != num);
        printf("Correct! %s guessed in %d attempts\n",
               q.players[i],
               attempts);
        printf("Guess History: ");
        while (s.top != -1) {
            printf("%d ", pop(&s));
        }
        printf("\n");
        int score = 100 - attempts * 2;
        if (score < 0)
            score = 0;
        addScore(numberLB,
                 &numSize,
                 q.players[i],
                 score);
    }
}
// ---------------- EXPRESSION EVALUATION ----------------
int evaluate(char exp[]) {
    struct Stack s;
    s.top = -1;
    int i = 0;
    while (exp[i]) {
        if (exp[i] == ' ') {
            i++;
            continue;
        }
        if (isdigit(exp[i])) {
            int num = 0;
            while (isdigit(exp[i])) {
                num = num * 10 + (exp[i] - '0');
                i++;
            }
            push(&s, num);
        }
        else {
            if (s.top < 1) {
                printf("Invalid Expression!\n");
                return 0;
            }
            int b = pop(&s);
            int a = pop(&s);
            switch (exp[i]) {
                case '+':
                    push(&s, a + b);
                    break;
                case '-':
                    push(&s, a - b);
                    break;
                case '*':
                    push(&s, a * b);
                    break;
                case '/':
                    if (b == 0) {
                        printf("Division by zero!\n");
                        return 0;
                    }
                    push(&s, a / b);
                    break;
                default:
                    printf("Invalid operator!\n");
                    return 0;
            }
            i++;
        }
    }
    return pop(&s);
}
// ---------------- EXPRESSION GAME ----------------
void expressionGame() {
    struct Queue q;
    q.front = q.rear = -1;
    int n;
    do {
        printf("\nEnter number of players (1-10): ");
        n = getInt();
        if (n < 1 || n > 10)
            printf("Invalid! Enter between 1 and 10.\n");
    } while (n < 1 || n > 10);
    char name[50];
    for (int i = 0; i < n; i++) {
        printf("Enter player name: ");
        getString(name);
        enqueue(&q, name);
    }
    char *expressions[] = {
        "12 3 +",
        "15 7 -",
        "10 5 *",
        "20 4 /",
        "5 1 2 + 4 * + 3 -",
        "9 3 1 - * 8 +",
        "6 2 / 3 4 * +",
        "8 2 5 * + 1 3 2 * + -"
    };
    int totalExp = 8;
    printf("\n===== EXPRESSION GAME =====\n");
    for (int i = q.front; i <= q.rear; i++) {
        int index = rand() % totalExp;
        char exp[100];
        strcpy(exp, expressions[index]);
        int correctAnswer = evaluate(exp);
        int answer;
        int attempts = 0;
        printf("\n%s's turn:\n", q.players[i]);
        printf("Solve postfix expression: %s\n", exp);
        do {
            printf("Enter your answer: ");
            answer = getInt();
            attempts++;
            if (answer != correctAnswer)
                printf("Wrong! Try again.\n");
        } while (answer != correctAnswer);
        printf("Correct in %d attempts!\n", attempts);
        int score = 50 - attempts * 5;
        if (score < 0)
            score = 0;
        addScore(expressionLB,
                 &expSize,
                 q.players[i],
                 score);
    }
}
// ---------------- BATTLE GAME ----------------
void battleGame() {
    struct Queue q;
    q.front = q.rear = -1;
    int n;
    do {
        printf("\nEnter number of players (2-5): ");
        n = getInt();
        if (n < 2 || n > 5)
            printf("Invalid! Enter between 2 and 5.\n");
    } while (n < 2 || n > 5);
    char name[50];
    int health[10];
    for (int i = 0; i < n; i++) {
        printf("Enter player name: ");
        getString(name);
        enqueue(&q, name);
        health[i] = 100;
    }
    printf("\n===== BATTLE GAME STARTED =====\n");
    int alive = n;
    while (alive > 1) {
        printf("\n--- Current Health ---\n");
        for (int i = 0; i < n; i++) {
            if (health[i] > 0) {
                printf("%s : %d\n",
                       q.players[i],
                       health[i]);
            }
        }
        for (int i = 0; i < n; i++) {
            if (alive <= 1)
                break;
            if (health[i] <= 0)
                continue;
            printf("\n%s's turn\n", q.players[i]);
            printf("1. Attack\n");
            printf("2. Heal\n");
            printf("Choose action: ");
            int choice = getInt();
            if (choice != 1 && choice != 2) {
                printf("Invalid choice!\n");
                continue;
            }
            // ---------------- HEAL ----------------
            if (choice == 2) {
                if (health[i] == 100) {
                    printf("Health already full!\n");
                    continue;
                }
                int heal = rand() % 11 + 10;
                health[i] += heal;
                if (health[i] > 100)
                    health[i] = 100;
                printf("%s healed for %d\n",
                       q.players[i],
                       heal);
                printf("Current health = %d\n",
                       health[i]);
                continue;
            }
            // ---------------- ATTACK ----------------
            int target;
            int choices[10];
            int count = 0;
            printf("\nSelect Player To Attack:\n");
            for (int j = 0; j < n; j++) {
                if (j != i && health[j] > 0) {
                    printf("%d. %s\n",
                           count + 1,
                           q.players[j]);
                    choices[count] = j;
                    count++;
                }
            }
            printf("0. Random Target\n");
            printf("Enter choice: ");
            target = getInt();
            if (target == 0) {
                do {
                    target = rand() % n;
                } while (target == i || health[target] <= 0);
            }
            else {
                if (target < 1 || target > count) {
                    printf("Invalid target!\n");
                    continue;
                }
                target = choices[target - 1];
            }
            int damage = rand() % 20 + 1;
            if (rand() % 5 == 0) {
                damage *= 2;
                printf("CRITICAL HIT!\n");
            }
            health[target] -= damage;
            if (health[target] < 0)
                health[target] = 0;
            printf("%s attacks %s for %d damage!\n",
                   q.players[i],
                   q.players[target],
                   damage);
            if (health[target] <= 0) {
                printf("%s is eliminated!\n",
                       q.players[target]);

                alive--;
            }
        }
    }
    for (int i = 0; i < n; i++) {
        if (health[i] > 0) {
            printf("\nWinner: %s\n",
                   q.players[i]);
            addScore(battleLB,
                     &batSize,
                     q.players[i],
                     100);
        }
    }
}
// ---------------- MENU ----------------
void menu() {
    int choice;
    do {
        printf("\n========== GAME HUB ==========\n");
        printf("1. Number Guess Game\n");
        printf("2. Expression Game\n");
        printf("3. Battle Game\n");
        printf("4. Show Leaderboards\n");
        printf("0. Exit\n");
        printf("Enter choice: ");
        choice = getInt();
        switch (choice) {
            case 1:
                numberGuess();
                break;
            case 2:
                expressionGame();
                break;
            case 3:
                battleGame();
                break;
            case 4:
                showLeaderboard(numberLB,
                                numSize,
                                "Number Guess");
                showLeaderboard(expressionLB,
                                expSize,
                                "Expression Game");
                showLeaderboard(battleLB,
                                batSize,
                                "Battle Game");
                break;
            case 0:
                printf("Exiting Game Hub...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 0);
}
// ---------------- MAIN ----------------
int main() {
    srand(time(0));
    menu();
    return 0;
}