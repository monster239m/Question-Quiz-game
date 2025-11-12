#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PLAYERS 100
#define MAX_NAME_LEN 50
#define MAX_RECENT 7
#define DATA_FILE "players.txt"

// Structure to hold player data
struct Player {
    char name[MAX_NAME_LEN];
    int score;
};

struct Question {
    const char *prompt;
    const char *options[4];
    char correct; /* 'a'..'d'  for*/
};

static void trimTrailingNewline(char *s) {
    size_t n = strlen(s);
    if (n > 0 && (s[n - 1] == '\n' || s[n - 1] == '\r')) s[n - 1] = '\0';
}

static char readOptionValidated(void) {
    char buf[64];
    for (;;) {
        if (!fgets(buf, sizeof(buf), stdin)) return ' ';
        for (size_t i = 0; buf[i]; i++) buf[i] = (char)tolower((unsigned char)buf[i]);
        if (buf[0] >= 'a' && buf[0] <= 'd') return buf[0];
        printf("Please enter a valid option (a/b/c/d): ");
    }
}

// Function to ask quiz questions and return score
int playQuiz() {
    struct Question questions[] = {
        {
            "Q1: What is the capital of India?",
            { "a) Mumbai", "b) Delhi", "c) Kolkata", "d) Chennai" },
            'b'
        },
        {
            "Q2: What is 10 * 2?",
            { "a) 20", "b) 12", "c) 22", "d) 18" },
            'a'
        },
        {
            "Q3: Which is the largest planet?",
            { "a) Earth", "b) Venus", "c) Jupiter", "d) Mars" },
            'c'
        },
          {
            "Q4: How to code in 0 second ?",
            { "a) AI", "b) Human", "c) AI and Human", "d) none of the above" },
            'd'
        },
        {
            "Q5: How you find good college compare to this ? ",
            { "a) Check college rankings and reviews online", "b) Visit campuses personally and talk to students", "c) Compare placement rates and course offerings", "d) Consult teachers, mentors, or alumni for advice" },
             'b'
        }
    };
    int numQuestions = (int)(sizeof(questions) / sizeof(questions[0]));
    int score = 0;

    printf("\n--- Quiz Begins ---\n");
    for (int i = 0; i < numQuestions; i++) {
        printf("%s\n", questions[i].prompt);
        for (int j = 0; j < 4; j++) {
            printf("%s\n", questions[i].options[j]);
        }
        printf("Your answer: ");
        char ans = readOptionValidated();
        if (ans == questions[i].correct) score++;
    }
    return score;
}

// Function to save player data to file
void savePlayerData(struct Player p) {
    FILE *file = fopen(DATA_FILE, "a");
    if (file == NULL) {
        printf("Error saving data.\n");
        return;
    }
    // Use tab to preserve spaces in names
    fprintf(file, "%s\t%d\n", p.name, p.score);
    fclose(file);
}

// Function to load all player data from file
int loadPlayerData(struct Player players[]) {
    FILE *file = fopen(DATA_FILE, "r");
    int count = 0;

    if (file == NULL) {
        // Silently return 0 if no file
        return 0;
    }

    char line[256];
    while (count < MAX_PLAYERS && fgets(line, sizeof(line), file)) {
        trimTrailingNewline(line);
        char *tab = strrchr(line, '\t');
        if (!tab) continue; // skip malformed line
        *tab = '\0';
        const char *name = line;
        const char *scoreStr = tab + 1;
        int score = 0;
        if (sscanf(scoreStr, "%d", &score) != 1) continue;
        strncpy(players[count].name, name, MAX_NAME_LEN - 1);
        players[count].name[MAX_NAME_LEN - 1] = '\0';
        players[count].score = score;
        count++;
    }

    fclose(file);
    return count;
}

// Function to sort players by score (descending)
void sortPlayersByScoreDesc(struct Player players[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (players[j].score > players[i].score) {
                struct Player temp = players[i];
                players[i] = players[j];
                players[j] = temp;
            }
        }
    }
}

// Function to show top players by score
void showTopResults() {
    struct Player players[MAX_PLAYERS];
    int count = loadPlayerData(players);

    if (count == 0) {
        printf("\nNo previous data found.\n");
        return;
    }

    sortPlayersByScoreDesc(players, count);

    int limit = count < MAX_RECENT ? count : MAX_RECENT;
    printf("\n--- Top %d Player Rankings ---\n", limit);
    for (int i = 0; i < limit; i++) {
        printf("%d. %s - %d points\n", i + 1, players[i].name, players[i].score);
    }
}

// Optional: show last N by recency (most recent entries from file)
void showLastNByRecency() {
    struct Player players[MAX_PLAYERS];
    int count = loadPlayerData(players);

    if (count == 0) {
        printf("\nNo previous data found.\n");
        return;
    }

    int start = count > MAX_RECENT ? count - MAX_RECENT : 0;
    printf("\n--- Last %d Players (Most Recent First) ---\n", count - start);
    for (int i = count - 1; i >= start; i--) {
        printf("%s - %d points\n", players[i].name, players[i].score);
    }
}

int main() {
    struct Player currentPlayer;
    char nameBuf[128];

    printf("Enter your name: ");
    if (!fgets(nameBuf, sizeof(nameBuf), stdin)) {
        printf("Error reading name.\n");
        return 1;
    }
    trimTrailingNewline(nameBuf);
    if (nameBuf[0] == '\0') {
        printf("Name cannot be empty.\n");
        return 1;
    }
    strncpy(currentPlayer.name, nameBuf, MAX_NAME_LEN - 1);
    currentPlayer.name[MAX_NAME_LEN - 1] = '\0';

    printf("Welcome, %s!\n", currentPlayer.name);
    currentPlayer.score = playQuiz();

    printf("\nYour Score: %d out of 5\n", currentPlayer.score);
    savePlayerData(currentPlayer);

    printf("\nView results: (1) Top %d by score, (2) Last %d by recency, (other) Skip: ", MAX_RECENT, MAX_RECENT);
    char choiceBuf[32];
    if (fgets(choiceBuf, sizeof(choiceBuf), stdin)) {
        if (choiceBuf[0] == '1') {
            showTopResults();
        } else if (choiceBuf[0] == '2') {
            showLastNByRecency();
        }
    }

    printf("\nThank you for playing!\n");
    return 0;
}
