#include "fonction.h"
  listProcess processusList = NULL;

listProcess creer(){
    return NULL;
}
listProcess insert_tete(listProcess l,process e){
    listProcess t;
    t=(listProcess)malloc(sizeof(cellule));
    t->pro=e;
    t->suivant=l;
    l=t;
    return t;
}


 listProcess removeProcess(listProcess liste ){
   if(liste==NULL){

    return liste;
   }
    listProcess avant=NULL,inter;
    inter=liste;

  while((inter!=NULL) && (inter->pro.state!=1)){
    avant=inter;
    inter=inter->suivant; 
  }
    
  if(inter==NULL){
    //printf("Processus absent\n");
    return liste;
    }
  if(avant==NULL){
    liste= inter->suivant;
  }else{
  avant->suivant=inter->suivant;
  }
  free(inter);
//printf("Suppression effectuee!\n");
   return liste;
}




void afficherProcessus(listProcess l){
   
    if(l==NULL){
        printf("liste des Processus vide\n");
       return ;
    }
    while(l!=NULL){
          printf("pid: %d |ppdi: %d|commande: %s  | state: %d \n",l->pro.pid,l->pro.ppid,l->pro.command,l->pro.state);
            l=l->suivant;
    }

    
  
}

int count(char* commande,char c){
        int i=0;
        int n=0;
        while(commande[i]!='\0'){

            if(commande [i] == c){
                return i;
            }
            i++;
        }
    
}

void changeProcessState(int pid, int state) {

  listProcess tmp = processusList;
  
  while(tmp!=NULL){

    if(tmp->pro.pid == pid){
      tmp->pro.state = state;
      
      break;
    }
   
    tmp = tmp->suivant;
  }

}
void changeStateArriere(int signalNumber) {
    int rc;
    int wstatus;
    while((rc = waitpid(-1, &wstatus, WNOHANG))>0) {
  
        if(rc<0){
            printf("Le wait n'a pas fonctionné.\n");
            exit(1);
        }else if(rc==0){
            printf("Aucun événement chez mes fils.\n");
            if (signalNumber != -1) return;
        }
        if(WIFEXITED(wstatus)){
            //printf("Le fils s'est terminé par lui même, avec comme retour %d (identique à rc dans le fils).\n",WEXITSTATUS(wstatus));
            changeProcessState(rc, 1);
            break;
        }else if(WIFSIGNALED(wstatus)){
            printf("Le fils a été tué par le signal %d.\n",WTERMSIG(wstatus));
            break;
        }else if(WIFSTOPPED(wstatus)){
            //printf("Le fils a été stopé par le signal %d.\n",WSTOPSIG(wstatus));
            //Pas de break, faut retourner attendre, permet d'éviter que le fils reste zombie lorsqu'il se terminera!
        }else if(WIFCONTINUED(wstatus)){
            //printf("Le fils est sorti de sa pause.\n");
            //Pas de break, faut retourner attendre, permet d'éviter que le fils reste zombie lorsqu'il se terminera!
        }else{
            //printf("Le fils a un autre soucis.\n");
        }
    }

    
}
void changeState(int signalNumber) {
    int rc;
    int wstatus;
    while((rc = waitpid(-1, &wstatus, 0))>0) {
  
        if(rc<0){
            printf("Le wait n'a pas fonctionné.\n");
            exit(1);
        }else if(rc==0){
            printf("Aucun événement chez mes fils.\n");
            if (signalNumber != -1) return;
        }
        if(WIFEXITED(wstatus)){
            printf("Le fils s'est terminé par lui même, avec comme retour %d (identique à rc dans le fils).\n",WEXITSTATUS(wstatus));
            
            changeProcessState(rc, 1);
            break;
        }else if(WIFSIGNALED(wstatus)){
            printf("Le fils a été tué par le signal %d.\n",WTERMSIG(wstatus));
            break;
        }else if(WIFSTOPPED(wstatus)){
            //printf("Le fils a été stopé par le signal %d.\n",WSTOPSIG(wstatus));
            //Pas de break, faut retourner attendre, permet d'éviter que le fils reste zombie lorsqu'il se terminera!
        }else if(WIFCONTINUED(wstatus)){
            //printf("Le fils est sorti de sa pause.\n");
            //Pas de break, faut retourner attendre, permet d'éviter que le fils reste zombie lorsqu'il se terminera!
        }else{
            //printf("Le fils a un autre soucis.\n");
        }
    }

    
}

//Fonction de decouverte du nombre de pipe
int pipe_count(char* commande,char c){
        int i=0;
        int n=0;
        while(commande[i]!='\0'){

            if(commande [i] == c){
                n++;
            }
            i++;
        }
        return n;
}

//Fonction retournant les positions des differents pipes

int* pipe_position(char* commande, int n) {
    int i = 0, j = 0;
    int* tab = malloc(sizeof(int) * n);

    if (!tab) {
        perror("malloc");
        return NULL;
    }

    while (commande[i] !='\0') {  
        if (commande[i] =='|') {
            if (j < n) {
                tab[j] = i;  
                j++;
            } else {
                break; 
            }
        }
        i++;
    }

    return tab;
}

listProcess pipe_manage(char* commande, int n){
  			 int pid[n+1];
         int wstatus;
         int fd[n][2];
         process processus[n+1];
        int* position = pipe_position(commande,n);

        char* commandes [n+1]; 

        //retrouver chacune des commandes
        
        //n premieres commandes
        int debut =0;
        for(int i=0;i<n;i++){
            int taille = position[i] - debut;
            commandes[i] = malloc(sizeof(char)*(taille));

            for(int j=0;j<taille;j++){
                commandes[i][j] = commande[j+debut];
            }
            debut = position[i]+1;
			//commandes[i][taille]='\0';

        }
        //derniere commandes
        int taillefin = strlen(commande) - debut;
        commandes[n] = malloc(taillefin+1);

        for(int i=0;i<taillefin;i++){
            commandes[n][i]=commande[i+debut];
        }
      	commandes[n][taillefin]='\0';


        //gestion des processus

          if(n>0){
           
            for(int i=0;i<n;i++){
                pipe(fd[i]);
            }


            for(int i=0;i<n+1;i++){
            //creation du processus
                pid[i] = fork();
                
            //premier en ecriture
                if(pid[i]==0){
                    if(i==0){
                        dup2(fd[i][1],STDOUT_FILENO);
                    }
            //dernier en lecture
                    else if(i==n){
                        dup2(fd[i-1][0],STDIN_FILENO);
                    }

            //les intermediares en lecture et ecriture
                    else{
                        dup2(fd[i-1][0],STDIN_FILENO);
                        dup2(fd[i][1],STDOUT_FILENO);
                    }
            //fermer les descripteurs de chaque fils
                  for(int j=0;j<n;j++){
                    close(fd[j][1]);
                    close(fd[j][0]);
                  }
                  
                    char *args[4] = {"/bin/sh", "-c", commandes[i], NULL};
                    execve(args[0], args, NULL);

                }
                //ajout dans la structure pour le listing
                processus[i].pid=pid[i];
                processus[i].ppid=getpid();
                strcpy(processus[i].command,commandes[i]);
                processus[i].state=1;
            }


            //fermer les descripteurs du processus parent
        for(int i=0;i<n;i++){
            close(fd[i][0]);
            close(fd[i][1]);

        }
        for(int i=0;i<n+1;i++){
          processusList = insert_tete(processusList,processus[i]);
        }
        
        //fermer les descripteurs du 
        for(int i=0;i<n+1;i++){
            waitpid(pid[i],&wstatus,0);
        }

        for(int i = 0; i < n+1; i++){
            free(commandes[i]);
        }
    }

  return processusList;
}

char** decoupage_mot(char*commande, char* c){

    //nombre d'occurence de l'espace
    int n = pipe_count(commande,' ');
    //retour
    char** commande_decoupees = malloc(sizeof(char*)*(n+2));

    char *mot;
    char* temp = strdup(commande);
    mot = strtok(temp,c);
    int i=0;
    while(mot!=NULL){
        commande_decoupees [i] = strdup(mot);
        mot = strtok(NULL,c);
        i++;
    }
    commande_decoupees[i] = NULL;
    return commande_decoupees;

}
char** decoupage_mot2(char*commande, char* c){

    //nombre d'occurence de l'espace
    int n = pipe_count(commande,':');

    //retour
    char** commande_decoupees = malloc(sizeof(char*)*(n+2));

    char *mot;
    char* temp = strdup(commande);
    mot = strtok(temp,c);
    int i=0;
    while(mot!=NULL){
        commande_decoupees [i] = strdup(mot);
        mot = strtok(NULL,c);
        i++;
    }
    commande_decoupees[i] = NULL; //pour avoir directement le dernier element du tebleua des arguments NULL
    return commande_decoupees;

}

void commande_externe1(char* commande){

	int n = pipe_count(commande,' ');
	

	//initialisation du tableau des arguments
	char** args = decoupage_mot(commande, " ");

	execve(args[0],args,NULL);
    
   for(int i=0;i<n+2;i++){
    free(args[i]);
   }
   free(args);
}


void commande_externe2(char* commande, char* env) {

    int nb = pipe_count(env, ':');
    
    printf("  %d\n", nb);
    if(commande[strlen(commande)-1]=='&'){
        commande[strlen(commande)-1]='\0';
    }
    char** decoupe = decoupage_mot2(env, ":");
    char* indicateur = strdup(commande);

    
    char* test;
    char* temp = strtok(indicateur," ");
    char* final[nb];
    int trouve = 0;

    for(int i = 0; i < nb; i++) {

        final[i] = malloc(sizeof(char)*(strlen(decoupe[i]) + strlen(indicateur)));
        if(final[i] == NULL){
            perror("malloc");
            exit(1);
        }
        test = malloc(sizeof(char)*(strlen(decoupe[i])+strlen(commande)));
        strcpy(final[i], decoupe[i]);
        strcat(final[i], "/");
        test = strcpy(test,final[i]);
        strcat(final[i],temp );

        if(access(final[i], X_OK) == 0){
            strcat(test,commande);
            commande_externe1(test);
            
            trouve = 1;
            break;
        }
    }

    if(!trouve){
        printf("Commande introuvable\n");
    }

    // libération mémoire
    for(int i = 0; i < nb; i++){
        free(final[i]);
    }

  
}

