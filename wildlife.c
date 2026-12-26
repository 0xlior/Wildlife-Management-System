#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "wildlife.h"

struct User users[MAX];
struct Animal animals[MAX];
struct Submission subs[MAX];
int userTotal = 0, animalTotal = 0, subTotal = 0;

/* ---------- input and screen helpers ---------- */

/* throw away whatever is left on the line the user typed */
void clearLine(void) {
    int c;
    do {
        c = getchar();
    } while (c != '\n' && c != EOF);
}

void title(char text[]) {
    printf("\n===== %s =====\n", text);
}

void readText(char label[], char text[]) {
    printf("%s: ", label);
    if (scanf(" %29[^\n]", text) != 1) exit(0);      /* input ended */
    clearLine();
}

/* ask again until the number is between min and max */
int readInt(char label[], int min, int max) {
    int n, result;
    while (1) {
        printf("%s: ", label);
        result = scanf("%d", &n);
        if (result == EOF) exit(0);                  /* input ended */
        clearLine();
        if (result == 1 && n >= min && n <= max) return n;
        printf("Please enter a number from %d to %d.\n", min, max);
    }
}

int readCount(char label[]) {
    return readInt(label, 0, 1000000);
}

int askYesNo(char question[]) {
    printf("%s\n", question);
    return readInt("1 Yes, 0 No", 0, 1);
}

/* ---------- saving and loading ---------- */

void saveAll(void) {
    FILE *fp = fopen("data.txt", "w");
    int i;
    if (fp == NULL) return;
    fprintf(fp, "%d %d %d\n", userTotal, animalTotal, subTotal);
    for (i = 0; i < userTotal; i++)
        fprintf(fp, "%s\n%s\n", users[i].name, users[i].pass);
    for (i = 0; i < animalTotal; i++)
        fprintf(fp, "%s\n%s\n%d %d\n", animals[i].name, animals[i].status,
                animals[i].oldCount, animals[i].newCount);
    for (i = 0; i < subTotal; i++)
        fprintf(fp, "%s\n%s\n%s\n%s\n%d %d\n", subs[i].owner, subs[i].state,
                subs[i].animal.name, subs[i].animal.status,
                subs[i].animal.oldCount, subs[i].animal.newCount);
    fclose(fp);
}

void loadAll(void) {
    FILE *fp = fopen("data.txt", "r");
    int i;
    if (fp == NULL) return;
    if (fscanf(fp, "%d %d %d", &userTotal, &animalTotal, &subTotal) == 3 &&
        userTotal >= 0 && userTotal <= MAX &&
        animalTotal >= 0 && animalTotal <= MAX &&
        subTotal >= 0 && subTotal <= MAX) {
        for (i = 0; i < userTotal; i++)
            fscanf(fp, " %29[^\n] %29[^\n]", users[i].name, users[i].pass);
        for (i = 0; i < animalTotal; i++)
            fscanf(fp, " %29[^\n] %29[^\n] %d %d", animals[i].name, animals[i].status,
                   &animals[i].oldCount, &animals[i].newCount);
        for (i = 0; i < subTotal; i++)
            fscanf(fp, " %29[^\n] %29[^\n] %29[^\n] %29[^\n] %d %d", subs[i].owner,
                   subs[i].state, subs[i].animal.name, subs[i].animal.status,
                   &subs[i].animal.oldCount, &subs[i].animal.newCount);
    } else {
        userTotal = animalTotal = subTotal = 0;      /* damaged file: start empty */
    }
    fclose(fp);
}

/* ---------- users ---------- */

/* returns the position of the user, or -1 */
int findUser(char name[]) {
    int i;
    for (i = 0; i < userTotal; i++)
        if (strcmp(users[i].name, name) == 0) return i;
    return -1;
}

void addUser(void) {
    struct User u;
    if (userTotal == MAX) { printf("The user list is full.\n"); return; }
    readText("Username", u.name);
    readText("Password", u.pass);
    if (findUser(u.name) != -1 || strcmp(u.name, "admin") == 0) {
        printf("That username is taken. Try another one.\n");
        return;
    }
    users[userTotal++] = u;
    saveAll();
    printf("Account created! You can log in now.\n");
}

void showUsers(void) {
    int i;
    if (userTotal == 0) { printf("No users yet.\n"); return; }
    for (i = 0; i < userTotal; i++)
        printf("%d. %s\n", i + 1, users[i].name);
}

void removeUser(void) {
    char name[30];
    int i;
    if (userTotal == 0) { printf("No users yet.\n"); return; }
    showUsers();
    readText("Username to remove", name);
    i = findUser(name);
    if (i == -1) { printf("User not found.\n"); return; }
    if (askYesNo("Remove this user?") == 0) { printf("Cancelled.\n"); return; }
    users[i] = users[--userTotal];      /* last one fills the gap */
    saveAll();
    printf("User removed!\n");
}

/* ---------- animals ---------- */

struct Animal inputAnimal(void) {
    struct Animal a;
    readText("Animal name", a.name);
    readText("Status (example: Endangered)", a.status);
    a.oldCount = readCount("Previous count");
    a.newCount = readCount("Current count");
    return a;
}

void printTrend(struct Animal a) {
    if (a.newCount > a.oldCount) printf("increasing");
    else if (a.newCount < a.oldCount) printf("declining");
    else printf("stable");
}

void showAnimals(void) {
    int i;
    if (animalTotal == 0) { printf("No animals yet.\n"); return; }
    printf("\n%-4s %-22s %-16s %s\n", "ID", "Name", "Status", "Count");
    for (i = 0; i < animalTotal; i++) {
        printf("%-4d %-22s %-16s %d -> %d (", i + 1, animals[i].name,
               animals[i].status, animals[i].oldCount, animals[i].newCount);
        printTrend(animals[i]);
        printf(")\n");
    }
}

void addAnimal(struct Animal a) {
    if (animalTotal == MAX) { printf("The animal list is full.\n"); return; }
    animals[animalTotal++] = a;
    saveAll();
    printf("Animal added! ID = %d\n", animalTotal);
}

void updateAnimal(void) {
    int i;
    if (animalTotal == 0) { printf("No animals yet.\n"); return; }
    showAnimals();
    i = readInt("Animal ID (0 to cancel)", 0, animalTotal) - 1;
    if (i < 0) { printf("Cancelled.\n"); return; }
    animals[i].oldCount = animals[i].newCount;
    animals[i].newCount = readCount("New count");
    saveAll();
    printf("Updated! %s: %d -> %d\n", animals[i].name,
           animals[i].oldCount, animals[i].newCount);
}

void deleteAnimal(void) {
    int i;
    if (animalTotal == 0) { printf("No animals yet.\n"); return; }
    showAnimals();
    i = readInt("Animal ID (0 to cancel)", 0, animalTotal) - 1;
    if (i < 0) { printf("Cancelled.\n"); return; }
    printf("You chose: %s\n", animals[i].name);
    if (askYesNo("Delete this animal? (the IDs after it will shift)") == 0) {
        printf("Cancelled.\n");
        return;
    }
    for (; i < animalTotal - 1; i++) animals[i] = animals[i + 1];
    animalTotal--;
    saveAll();
    printf("Deleted!\n");
}

/* ---------- submissions ---------- */

int countPending(void) {
    int i, count = 0;
    for (i = 0; i < subTotal; i++)
        if (strcmp(subs[i].state, "Pending") == 0) count++;
    return count;
}

void submitAnimal(char owner[]) {
    struct Submission s;
    if (subTotal == MAX) { printf("The submission list is full.\n"); return; }
    strcpy(s.owner, owner);
    strcpy(s.state, "Pending");
    s.animal = inputAnimal();
    subs[subTotal++] = s;
    saveAll();
    printf("Sent to the admin for approval.\n");
}

void showMySubmissions(char owner[]) {
    int i, count = 0;
    for (i = 0; i < subTotal; i++) {
        if (strcmp(subs[i].owner, owner) == 0) {
            count++;
            printf("%d. %s (%d -> %d) - %s\n", count, subs[i].animal.name,
                   subs[i].animal.oldCount, subs[i].animal.newCount, subs[i].state);
        }
    }
    if (count == 0) printf("You have not submitted any animals yet.\n");
}

void review(void) {
    int i, choice, shown = 0, pending = countPending();
    if (pending == 0) { printf("No pending submissions.\n"); return; }
    for (i = 0; i < subTotal; i++) {
        if (strcmp(subs[i].state, "Pending") != 0) continue;
        shown++;
        printf("\nSubmission %d of %d, from %s\n", shown, pending, subs[i].owner);
        printf("%s | %s | %d -> %d\n", subs[i].animal.name, subs[i].animal.status,
               subs[i].animal.oldCount, subs[i].animal.newCount);
        choice = readInt("1 Approve, 2 Reject, 3 Skip, 0 Back to menu", 0, 3);
        if (choice == 0) return;
        if (choice == 1) {
            if (animalTotal == MAX) {
                printf("The animal list is full, cannot approve.\n");
            } else {
                strcpy(subs[i].state, "Approved");
                addAnimal(subs[i].animal);
            }
        } else if (choice == 2) {
            strcpy(subs[i].state, "Rejected");
            saveAll();
            printf("Rejected.\n");
        }
    }
    printf("\nReview finished.\n");
}

/* ---------- menus ---------- */

void adminMenu(void) {
    int c;
    do {
        title("ADMIN MENU");
        printf("Pending submissions: %d\n", countPending());
        printf("1. Add animal\n2. View animals\n3. Update animal\n4. Delete animal\n");
        printf("5. Review submissions\n6. Add user\n7. Remove user\n8. View users\n");
        printf("0. Logout\n");
        c = readInt("Choice", 0, 8);
        switch (c) {
            case 1: addAnimal(inputAnimal()); break;
            case 2: showAnimals(); break;
            case 3: updateAnimal(); break;
            case 4: deleteAnimal(); break;
            case 5: review(); break;
            case 6: addUser(); break;
            case 7: removeUser(); break;
            case 8: showUsers(); break;
        }
    } while (c != 0);
    printf("Logged out.\n");
}

void userMenu(char name[]) {
    int c;
    do {
        printf("\n===== USER MENU (%s) =====\n", name);
        printf("1. Submit animal for approval\n2. View animals\n");
        printf("3. My submissions\n0. Logout\n");
        c = readInt("Choice", 0, 3);
        switch (c) {
            case 1: submitAnimal(name); break;
            case 2: showAnimals(); break;
            case 3: showMySubmissions(name); break;
        }
    } while (c != 0);
    printf("Logged out.\n");
}

void login(int admin) {
    char name[30], pass[30];
    int i;
    readText("Username", name);
    readText("Password", pass);
    i = findUser(name);
    if (admin && strcmp(name, "admin") == 0 && strcmp(pass, "1234") == 0) {
        printf("\nWelcome, admin!\n");
        adminMenu();
    } else if (!admin && i != -1 && strcmp(users[i].pass, pass) == 0) {
        printf("\nWelcome, %s!\n", name);
        userMenu(name);
    } else {
        printf("Wrong username or password.\n");
    }
}

void mainMenu(void) {
    int c;
    do {
        title("SUNDARBANS WILDLIFE SYSTEM");
        printf("1. Admin login\n2. User login\n3. Register\n0. Exit\n");
        c = readInt("Choice", 0, 3);
        if (c == 1) login(1);
        else if (c == 2) login(0);
        else if (c == 3) addUser();
    } while (c != 0);
    printf("Goodbye!\n");
}
