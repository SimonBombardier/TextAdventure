#include <stdint.h>
#include <stdio.h>
#include <string.h>

const int TAILLE_MAX_TITRE = 255;
const int MAX_CHOIX = 10;
const int MAX_BRANCHE = 255;
const int MAX_PATH_LEN = 260;
const int MAX_HISTOIRE = 10;

char nomHistoire[TAILLE_MAX_TITRE] = {0};
char storyFlowBranches[MAX_BRANCHE][TAILLE_MAX_TITRE] = {0};
char storyFlowChoix[MAX_BRANCHE][MAX_CHOIX][TAILLE_MAX_TITRE] = {0};

void choisirHistoire();
void histoire();
int printFile(const char path[]);
int printChoix(int branchId);
int getChoixUtilisateur(int nbrChoix);
void stripTraillingNewLine(char buffer[]);
void loadStoryFlow();
void printBranch(int branchId);
int gotoBranch(int branchId, int choix);
void printStoryFlow();

//TODO
//  userInput()  handel meta command (quit, save, settings)



int main(){
    printf("\033[1;3;4;34;52m");
    printFile("data/bienvenue.txt");
    printf("\e[0m");
    choisirHistoire();
    histoire();

    return 0;
}


// Affiche une liste avec tout les nom d'histoire contenu dans data/Histoire/liste.txt
// Demande a l'utilisateur dans choisir une.
// Assine nomHistoire avec le choix.
void choisirHistoire(){
    char histoires[MAX_HISTOIRE][TAILLE_MAX_TITRE] = {0};
    int choixUtilisateur;
    int nbrHistoire = 0;
    
    // Reads and stores all stories from liste.txt inside histoires.
    FILE *file;
    errno_t err;
    char textBuffer[TAILLE_MAX_TITRE];

    err = fopen_s(&file, "data/Histoires/liste.txt", "r");
    if (err == 0){
        int i = 0;
        while (fgets(textBuffer, TAILLE_MAX_TITRE, file)) {
            stripTraillingNewLine(textBuffer);
            strcpy_s(histoires[i], TAILLE_MAX_TITRE, textBuffer);
            i++;
        }
    }

    // Prints and counts the stories.
    int i = 0;
    while(i <= MAX_HISTOIRE && histoires[i][0] != '\0'){
        printf("\e[36m%d.\e[0m %s\n", i + 1, histoires[i]);
        i++;
        nbrHistoire++;
    }

    // Get user input
    choixUtilisateur = getChoixUtilisateur(nbrHistoire);

    // Stores the chosen story in nomHistoire and print it.
    strcpy_s(nomHistoire, TAILLE_MAX_TITRE, histoires[choixUtilisateur]);
    stripTraillingNewLine(nomHistoire);
    printf("\n\e[1;3;36mNous allons commencer\e[0m %s\e[1;3;36m.\n", nomHistoire);
}

void histoire(){
    
    //loop
    //  display text
    //  display choice

    int storyEnded = 0;
    int branchId = 0;
    char choix[MAX_CHOIX][TAILLE_MAX_TITRE] = {0};
    
    loadStoryFlow();

    while(storyEnded == 0){
        printBranch(branchId);
               
        int nbrChoix = printChoix(branchId);
        //printf("\n\nDEBUG\n\n%d\n\nDEBUG\n\n", nbrChoix); //Debug
                
        if (nbrChoix == 0){
            printf("\n\e[1;3;36mFin de \e[0m%s\e[1;3;36m.\e[0m\n", nomHistoire);
            storyEnded = 1;
        } else {
            
            branchId = gotoBranch(branchId, getChoixUtilisateur(nbrChoix));
        }
    }
}

// Affiche le contenu du fichier.
int printFile(const char path[]){
    FILE *file;
    errno_t err;
    char textBuffer[100];


    err = fopen_s(&file, path, "r");
    if (err == 0){
        printf("\n");
        //printf("Printing file : %s\n", path);
        while (fgets(textBuffer, 100, file)) {
            printf("%s", textBuffer);
        }
        printf("\n\n");
        return 0;
    } else {
        printf("\e[91mERROR reading file : \e[31m%s\e[0m\n", path);
    }

    
    return 1;
}

// Retourne le nombre de choix et print les choix.
int printChoix(int branchId){
    int nbrChoix = 0;


    int i = 0;   
    while (storyFlowChoix[branchId][i][0] != '\0') {
        printf("\e[36m%d.\e[0m %s\n", i + 1, storyFlowChoix[branchId][i]);
        i++;
        nbrChoix++;
    }

    return nbrChoix;
}

// Demande a l'utilisateur son choix et le retourne.
int getChoixUtilisateur(int nbrChoix){
    int choixUtilisateur;
    int choixValide = 0;

    while(choixValide == 0){
        printf("\n\e[1;3;36mEntrer le numero que vous desirez selectionner : \e[0m");
        scanf_s("%d", &choixUtilisateur);
        choixUtilisateur--;
        if(choixUtilisateur >= 0 && choixUtilisateur < nbrChoix){
            choixValide = 1;
        } else {
            printf("Choix invalide.\n");
            // clear invalide input.
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {}
        }
    }

    return choixUtilisateur;
}

void stripTraillingNewLine(char buffer[]){
    size_t len = strlen(buffer);
    
    if(len > 0 && buffer[len - 1] == '\n'){
        buffer[len - 1] = '\0';
    }
}

// Remplie les Array "storyFlowChoix" et "storyFlowBranches" avec le fichier _StoryFlow.txt de l'histoire active(nomHistoire).
void loadStoryFlow(){
    FILE *storyFlowFile;
    errno_t err;

    // Makes path
    char path[MAX_PATH_LEN] = "data/Histoires/";
    strcat_s(path,MAX_PATH_LEN,nomHistoire);
    strcat_s(path,MAX_PATH_LEN,"/_StoryFlow.txt");

    err = fopen_s(&storyFlowFile, path, "r");

    if (err == 0){
        int i = 0;
        int branchId = 0;
        char buffer[TAILLE_MAX_TITRE * MAX_CHOIX];
        while (fgets(buffer, TAILLE_MAX_TITRE * MAX_CHOIX, storyFlowFile)) {
            stripTraillingNewLine(buffer);
            if (i%2 == 1){
                // Split choix
                char *context = NULL;
                char *ptrToken = strtok_s(buffer, ",", &context);
                int i = 0;
                while (ptrToken != NULL) {
                    stripTraillingNewLine(ptrToken);

                    strcpy_s(storyFlowChoix[branchId][i], TAILLE_MAX_TITRE, ptrToken);

                    ptrToken = strtok_s(NULL, ",", &context);

                    i++;
                }

                branchId++;
            } else {
                strcpy_s(storyFlowBranches[branchId], TAILLE_MAX_TITRE * MAX_CHOIX, buffer);
            }
            i++;
        }
    } else {
        printf("\e[91mErreur opening StoryFlow : %s\e[0m\n", path);
    }
}

// Print le fichier corespondant au branchID donnée.
void printBranch(int branchId){
    char path[MAX_PATH_LEN] = "data/Histoires/";
    strcat_s(path,MAX_PATH_LEN,nomHistoire);
    strcat_s(path,MAX_PATH_LEN,"/");
    strcat_s(path,MAX_PATH_LEN,storyFlowBranches[branchId]);
    strcat_s(path,MAX_PATH_LEN,".txt");

    printf("\n\e[1;3;4;36m%s\e[0m\n", storyFlowBranches[branchId]);
    printFile(path);
}

int gotoBranch(int branchId, int choix){
    char newBranchName[TAILLE_MAX_TITRE];
    char list[TAILLE_MAX_TITRE * MAX_CHOIX];

    strcpy_s(newBranchName, TAILLE_MAX_TITRE, storyFlowChoix[branchId][choix]);


    // Trouve l'ID de la destination.
    for(int j = 0; j < MAX_BRANCHE; j++){
        if(strcmp(storyFlowBranches[j], newBranchName) == 0){
            // printf("\e[33m Debug goto branch %d : %s\e[0m\n", j, newBranchName);
            return j;
        }
    }
    
    printf("\e[91mBranche \e[93m%s\e[91m not found, going back to first branch (index 0)\e[0m\n", newBranchName);
    return 0;
}

// For debug.
void printStoryFlow(){
    printf("\e[1;103mStoryFlow\e[0m\n");
    
    int i = 0;
    int j = 0;
    while(storyFlowBranches[i][0] != '\0' && i <= MAX_BRANCHE){
        printf("\e[32m%s\n ", storyFlowBranches[i]);
        j = 0;
        while(storyFlowChoix[i][j][0] != '\0' && i <= MAX_CHOIX){
            printf("\e[35m%s\t", storyFlowChoix[i][j]);
            j++;
        }
        printf("\n\e[0m");
        i++;
    }
    
}