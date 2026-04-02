
#include "fonction.h"
#include <signal.h>


int main(int argc, char** argv){
	//pour gerer les processus zombies
	signal(SIGCHLD, changeStateArriere);
	int pid,rc=0, wstatus;
    char commande[265];
    memset(commande,'\0',256);
	printf("Je démarre\n.");
	int fin_commande; //indicateur de fin de commande avant plan ou arriere plan
	process p;
	var_env var;
	
		//system("clear");
    	while(1){
		
		printf(Gras purple"@Izzyshell2025"end Gras Blinkfs rouge">> "end);
	    fgets(commande, sizeof(commande), stdin);
        commande[strcspn(commande,"\n")] = '\0';
		char* test = strchr(commande,'|');
		//commande interne
		if(strcmp(commande,"exit")==0){
			exit(1);
		}
 
		else if(strcmp(commande,"psm")==0){
		afficherProcessus(processusList);
		}
		else if((commande[0]=='c')&& (commande[1]=='d')){
			char commandei [strlen(commande)-3];
			for(int i=3;i<strlen(commande);i++){
				commandei[i-3] = commande[i];
			}
			commandei[strlen(commande)-3]='\0';
			int check = chdir(commandei);
			//printf(" %s",commandei);
			if(check!=0){printf("Erreur chemin\n");}

		}
		else if(strcmp(commande,"pwd")==0){
			char controlpwd[256];

			if(getcwd(controlpwd,sizeof(controlpwd))!=NULL){
				printf(rouge whitebg"%s"end,controlpwd);
				printf("\n");
			}

		}
		else if(commande[0]=='e' && commande[1]=='x' && commande[2]=='p' && commande[3]=='o' && commande[4]=='r' && commande[5]=='t'){
			int n = count(commande,'=');
			//recuperer la variable d'environnement
			var.valeur = malloc(sizeof(char)*(strlen(commande)-(n+1)));
			for(int i=n+1;i<strlen(commande);i++){
				var.valeur[i-(n+1)]=commande[i];
			}
			//printf("val: %s\n",var.valeur);
			//recuperer le nom
			var.nom = malloc(sizeof(char)*(n-6));
			for(int i=6;i<n;i++){
				var.nom[i-6]=commande[i];
			}
			//executer le export
			int check = setenv(var.nom,var.valeur,1);
		}
		
		else if(test!=NULL){
			//gestion des pipes
			int n = pipe_count(commande,'|');
			processusList = pipe_manage(commande,n);

		}
		else{

		//commande externe
	    pid=fork();
	    if(pid<0){
		printf("Un probleme\n");
		exit(1);
	    }else if(pid==0){
		/*	
			rc=1;
			printf("Je suis le fils (mon-PID=%d), père-PIF=%d. (rc=%d).\n",getpid(),getppid(),rc);
			sleep(5);
			*/	
			if(commande[0]=='/'){
				commande_externe1(commande);
				
            }
			//cas des executables dans le repertoire courant
            else if(commande[0]=='.'){

				if(access(commande, X_OK) == 0){
					commande_externe1(commande);
				}else{
					printf("Executable introuvable\n");
				}
			
			
			}else{
				char* env = getenv("PATH");
				commande_externe2(commande,env);
            }
		}else{
		
			p.ppid = getpid();
            p.pid=pid;
            strcpy(p.command,commande);
            p.state=0;
            processusList = insert_tete(processusList,p);
           
			
			
			//processus en avant plan 
			//printf("commande %s ", commande);
			if (commande[strlen(commande)-1]!='&') {
					printf("Processus en avant plan\n");
                    changeState(-1);
                }
			//processus en arriere plan
				else {
					printf("Processus en arriere plan\n");
					changeStateArriere(-1);
					sleep(1);

				}
				
            processusList = removeProcess(processusList);
		
			
	}
}
}
	//printf("Hello (mon-PID=%d)\n",getpid());
}
	
