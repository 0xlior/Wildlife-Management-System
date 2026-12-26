#ifndef WILDLIFE_H_INCLUDED
#define WILDLIFE_H_INCLUDED

#define MAX 100

struct User { char name[30], pass[30]; };
struct Animal { char name[30], status[30]; int oldCount, newCount; };
struct Submission { char owner[30], state[30]; struct Animal animal; };

/* input and screen helpers */
void clearLine(void);
void title(char text[]);
void readText(char label[], char text[]);
int readInt(char label[], int min, int max);
int readCount(char label[]);
int askYesNo(char question[]);

/* saving and loading */
void saveAll(void);
void loadAll(void);

/* users */
int findUser(char name[]);
void addUser(void);
void showUsers(void);
void removeUser(void);

/* animals */
struct Animal inputAnimal(void);
void printTrend(struct Animal a);
void showAnimals(void);
void addAnimal(struct Animal a);
void updateAnimal(void);
void deleteAnimal(void);

/* submissions */
int countPending(void);
void submitAnimal(char owner[]);
void showMySubmissions(char owner[]);
void review(void);

/* menus */
void adminMenu(void);
void userMenu(char name[]);
void login(int admin);
void mainMenu(void);

#endif // WILDLIFE_H_INCLUDED
