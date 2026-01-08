#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

/* ANSI color codes for better terminal UI */
#define R "\033[0m"      // Reset color
#define Y "\033[1;34m"   // Blue (User)
#define G "\033[1;32m"   // Green (Bot)

/* Enum to classify keywords into categories */
enum Cat { REF, DEL, PAY, ACC, GEN };

/* Structure to store keyword data */
struct Key {
    char w[30];     // keyword
    char r[200];    // response
    char a[200];    // action / tip
    enum Cat c;     // category
};

/* Dynamic database of keywords */
struct Key *db = NULL;
int dbn = 0;   // number of keywords

/* Converts a string to lowercase (for case-insensitive matching) */
void lower(char *s) {
    for (int i = 0; s[i]; i++)
        s[i] = tolower(s[i]);
}

/* 
   Matches user input with keyword allowing up to 2 errors
   Uses character mismatch count + length difference
*/
int match(const char *s, const char *t) {
    int i = 0, e = 0;

    while (s[i] && t[i]) {
        if (s[i] != t[i]) e++;
        i++;
    }

    /* Add difference in length as errors */
    e += abs((int)strlen(s) - (int)strlen(t));

    return e <= 2;
}

/* Returns category name as string */
const char* cname(enum Cat c) {
    switch (c) {
        case REF: return "Refund";
        case DEL: return "Delivery";
        case PAY: return "Payment";
        case ACC: return "Account";
        default:  return "General";
    }
}

/* Generates current time string for timestamps */
void timeStr(char *buf) {
    time_t t = time(NULL);
    struct tm *tm = localtime(&t);
    strftime(buf, 40, "[%H:%M:%S]", tm);
}

/* Loads keywords from file into memory */
void loadDB() {
    FILE *f = fopen("keywords.txt", "r");
    if (!f) return;

    fscanf(f, "%d\n", &dbn);
    db = malloc(dbn * sizeof(struct Key));

    for (int i = 0; i < dbn; i++) {
        fscanf(f, "%[^|]|%[^|]|%[^|]|%d\n",
               db[i].w, db[i].r, db[i].a, (int*)&db[i].c);
    }
    fclose(f);
}

/* Saves keyword database back to file */
void saveDB() {
    FILE *f = fopen("keywords.txt", "w");
    if (!f) return;

    fprintf(f, "%d\n", dbn);
    for (int i = 0; i < dbn; i++)
        fprintf(f, "%s|%s|%s|%d\n",
                db[i].w, db[i].r, db[i].a, db[i].c);

    fclose(f);
}

/* Allows admin to add a new keyword */
void addKey() {
    db = realloc(db, (dbn + 1) * sizeof(struct Key));

    printf("Keyword: ");
    scanf(" %[^\n]", db[dbn].w);

    printf("Response: ");
    scanf(" %[^\n]", db[dbn].r);

    printf("Action: ");
    scanf(" %[^\n]", db[dbn].a);

    printf("Category (0=REF 1=DEL 2=PAY 3=ACC 4=GEN): ");
    scanf("%d", (int*)&db[dbn].c);

    dbn++;
    saveDB();
    printf("Added.\n");
}

/* Deletes a keyword using its ID */
void delKey() {
    int id;
    printf("ID: ");
    scanf("%d", &id);

    if (id < 0 || id >= dbn) return;

    /* Shift elements left */
    for (int i = id; i < dbn - 1; i++)
        db[i] = db[i + 1];

    dbn--;
    db = realloc(db, dbn * sizeof(struct Key));
    saveDB();
    printf("Deleted.\n");
}

/* Lists all stored keywords */
void listKeys() {
    for (int i = 0; i < dbn; i++)
        printf("[%d] %s (%s)\n", i, db[i].w, cname(db[i].c));
}

/* Customer chatbot interaction */
void chat() {
    char in[200], tin[200], ts[40];

    FILE *h = fopen("chat_history.txt", "a");
    timeStr(ts);
    fprintf(h, "\n--- Chat Start %s ---\n", ts);

    printf("\n--- Chat Started ---\n");
    printf("%sBot:%s Hi there! How can I assist you today?\n", G, R);

    while (1) {
        timeStr(ts);
        printf("\n%sYou:%s ", Y, R);
        scanf(" %[^\n]", in);

        fprintf(h, "%s You: %s\n", ts, in);

        /* Exit condition */
        if (!strcmp(in, "exit")) {
            printf("%sBot:%s Thank you for chatting with me! Have a great day!\n", G, R);
            fprintf(h, "%s Bot: Thank you for chatting!\n", ts);
            break;
        }

        strcpy(tin, in);
        lower(tin);

        int ok = 0;

        /* Match input against stored keywords */
        for (int i = 0; i < dbn; i++) {
            char kw[30];
            strcpy(kw, db[i].w);
            lower(kw);

            if (strstr(tin, kw) || match(tin, kw)) {
                printf("%sBot:%s %s\n", G, R, db[i].r);
                printf("Tip: %s\n", db[i].a);

                fprintf(h, "%s Bot: %s (%s)\n",
                        ts, db[i].r, cname(db[i].c));
                ok = 1;
                break;
            }
        }

        /* Handle unrecognized queries */
        if (!ok) {
            printf("%sBot:%s Unknown query.\n", G, R);
            fprintf(h, "%s Bot: ???\n", ts);

            FILE *u = fopen("unrec.txt", "a");
            fprintf(u, "%s\n", in);
            fclose(u);
        }
    }
    fclose(h);
}

/* Admin control panel */
void admin() {
    char pw[20];
    int ch;

    printf("Password: ");
    scanf("%s", pw);
    while (getchar() != '\n');

    /* Simple password authentication */
    if (strcmp(pw, "admin123") != 0) {
        printf("Wrong.\n");
        return;
    }

    while (1) {
        printf("\n--- ADMIN ---\n");
        printf("1 View History\n");
        printf("2 Clear History\n");
        printf("3 List Keywords\n");
        printf("4 Add Keyword\n");
        printf("5 Delete Keyword\n");
        printf("6 View Unrecognized\n");
        printf("7 Exit\n> ");

        if (scanf("%d", &ch) != 1) {
            printf("Invalid input!\n");
            while (getchar() != '\n');
            continue;
        }
        while (getchar() != '\n');

        switch (ch) {
            case 1: {
                FILE *f = fopen("chat_history.txt", "r");
                if (!f) { printf("None.\n"); break; }
                char line[300];
                while (fgets(line, sizeof(line), f)) printf("%s", line);
                fclose(f);
                break;
            }
            case 2:
                fopen("chat_history.txt", "w");
                printf("Cleared.\n");
                break;
            case 3: listKeys(); break;
            case 4: addKey(); break;
            case 5: listKeys(); delKey(); break;
            case 6: {
                FILE *f = fopen("unrec.txt", "r");
                if (!f) { printf("None.\n"); break; }
                char line[200];
                while (fgets(line, sizeof(line), f)) printf("%s", line);
                fclose(f);
                break;
            }
            case 7: return;
        }
    }
}

/* Main driver function */
int main() {
    printf("WELCOME TO THE FINAL C PROJECT\n");
    printf("====================================\n");
    printf("THE PROJECT IS MADE BY:\n");
    printf("NAME: RADHIKA MEHROTRA\n");
    printf("SAP ID: 590025153\n");
    printf("SUBMITTED TO: PROF. PANKAJ BADONI\n");
    printf("====================================\n");

    int ch;
    loadDB();

    while (1) {
        printf("\n--- MENU ---\n");
        printf("1 Chat\n");
        printf("2 Admin\n");
        printf("3 Exit\n> ");

        if (scanf("%d", &ch) != 1) {
            printf("Invalid input!\n");
            while (getchar() != '\n');
            continue;
        }
        while (getchar() != '\n');

        if (ch == 1) chat();
        else if (ch == 2) admin();
        else if (ch == 3) exit(0);
    }
}
