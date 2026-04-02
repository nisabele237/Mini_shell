#ifndef FONCTION
#define FONCTION
#include <stdio.h>
#include<stdlib.h>
#include<time.h>
#include<string.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
//Caractere d'echappement
#define Gras "\033[1m"
#define Italic "\033[3m"
#define Blinklw "\033[5m"
#define  Blinkfs "\033[6m" //boucle pour le scintillement
#define Grey "\033[02m"
#define white "\033[01m"
#define rouge "\033[31m"
#define green "\033[32m"
#define jaune "\033[33m"
#define purple "\033[35m"
#define bleu "\033[34m"
#define end "\033[0m"
#define whitebg "\033[47m" //les backgrounds ne s'appliquent pas sur les tabulations
#define blackbg "\033[40m"

typedef struct {
    int pid;
    int ppid;
    char command[256];
    int state;
}process;
typedef struct {
   char* nom;
   char* valeur;
}var_env;

struct cellule{
    process pro;
    struct cellule *suivant;
};
typedef struct cellule cellule;
typedef struct cellule *listProcess;
extern listProcess processusList ;
void afficherProcessus(listProcess l);
int count(char* commande,char c);
void changeProcessState(int pid, int state);
listProcess insert_tete(listProcess l,process e);
listProcess removeProcess(listProcess liste );
void changeState(int signalNumber);
listProcess pipe_manage(char* commande, int n);
int pipe_count(char* commande,char c);
void changeStateArriere(int signalNumber);
char** decoupage_mot(char*commande,char* c);
void commande_externe1(char* commande);
void commande_externe2(char* commande,char* env);
char** decoupage_mot2(char*commande, char* c);
#endif