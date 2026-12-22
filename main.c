#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include<string.h>
#include <errno.h>
#ifdef _WIN32
#define CLS system("cls")
#else
#define CLS system("clear")
#endif
#define MAXSTRLEN 1024

/*Prototip*/
int menu();
void myfgets(char *str, int lim, FILE* df);
void mygets(char *str, int lim);
int myinput();
void to_lower(char *str);
int wordcount(char *str,char *sep,char *word,int reg);
void result(char **str, char *sep, char *word, int repeat, int countrow, int reg);

int main(){
    int countrow, i, countword, reg;
    FILE *df;
    char **str, *separators, *word;
    countrow = 0;
    reg = 0;
    if (((word = (char*)malloc(64*sizeof(char))) != NULL) && ((separators = (char*)malloc(64*sizeof(char))) != NULL));
    else puts("Error at memory allocation");
    do
    {
        printf("Enter the number of lines: ");
        countrow = myinput();
    } while (countrow <= 0);
    printf("Enter the delimiter string: ");
    mygets(separators,64);

    if ((str = (char**)malloc(countrow*sizeof(char*))) != NULL){
        for(i = 0; i < countrow; i++){
            if ((str[i] = (char*)malloc(MAXSTRLEN*sizeof(char))) != NULL);
            else puts("Error at memory allocation");
        }
    }else puts("Error at memory allocation");
    CLS;
    
    /*Selecting the reading mode*/
    if (menu() == 1) {
        printf("Enter text:\n");
        for(i = 0; i < countrow; i++) mygets(str[i],MAXSTRLEN);
    } else {
        if ((df=fopen("Text.txt","r")) != NULL){
            for (i = 0; i < countrow; i++) myfgets(str[i],MAXSTRLEN,df);
            if(fclose(df) == EOF) puts("Error");
            else puts("Ok");
        } else puts("error");
    }
    
    CLS;
    printf("Text:\n");
    for (i = 0;i < countrow; i++) if (strlen(str[i]) != 0) printf("%s\n", str[i]);
    printf("Enter the word: ");
    mygets(word,64);
    do
    {
        printf("Enter the number of times the word is repeated: ");
        countword = myinput();
    } while (countword <= 0);
    do
    {
        printf("Should case be taken into account?\nNo - 1\nYes - 2\nEnter: ");
        reg = myinput();
        if (reg == 1) to_lower(word);
        CLS;
    } while (reg < 1 || reg > 2);
    

    result(str, separators, word, countword, countrow, reg);
    
    /* Clear*/
    free(word);
    free(separators);
    for (i = 0; i < (countrow); i++) free(str[i]);
    free(str);
    return 0;
}

/* Menu */
int menu(){
    int change;
    do
    {
        printf("Choose the method of text transmission:\n 1. Terminal \n 2. File \n Enter: ");
        change = myinput();
        CLS;
    } while (change < 1 || change > 2);
    return change;
}
/* file reading function */
void myfgets(char *str, int lim, FILE* df){
    int i;
    char *stroca;
    i = 0;
    if ((stroca = (char*)malloc(MAXSTRLEN*sizeof(char))) != NULL){
        if(fgets(stroca,lim,df) != NULL){
            for (i=0;(stroca[i] !='\0' && stroca[i] != '\n');i++)str[i] = stroca[i];
            str[i] =  '\0';
        }else str[i] =  '\0';
        free(stroca);
    }
    else puts("Error at memory allocation"); 
}
/* reading string function */
void mygets(char *str, int lim){
    int i;
    char sim;
    i = 0;
    while((sim = getchar()) != '\n' && i < lim-1 ){
        str[i++] = sim;
    }
    str[i] = '\0';
}
/* reading integer function */
int myinput(){
    int count;
    scanf("%i", &count);
    while(getchar() != '\n');
    return count;
}
/*function to convert to lowercase*/
void to_lower(char *str){
    int i,b;
    for (i = 0; str[i] != '\0'; i++){
        b = tolower((int)str[i]);
        str[i] = (char)b;
    }
}
/*word count function*/
int wordcount(char *str,char *sep,char *word,int reg){
    char *stroca,*posit;
    int counter;
    counter=0;
    if (((stroca = (char*)malloc(MAXSTRLEN*sizeof(char))) != NULL)){
        strcpy(stroca, str);
        if (reg == 1) to_lower(stroca);
        posit = strtok(stroca,sep);
        while (posit != NULL) {
            if (strcmp(posit,word) == 0) counter++;
            posit = strtok(NULL, sep);  
        }
        free(stroca);
    }
    else puts("Error at memory allocation");
    return counter;
}
/*Resulting function*/
void result(char **str, char *sep, char *word, int repeat, int countrow, int reg){
    int i, j, k, row, *index, *rep, wk, min, tmp, ind, tmpind;
    row = 0;
    min = -1;
    if (((index = (int*)malloc(countrow*sizeof(int))) != NULL) && ((rep = (int*)malloc(countrow*sizeof(int))) != NULL)){
        for(i = 0, j = 0, k = 0; i < countrow; i++){
            wk = wordcount(str[i], sep,word, reg);
            if ((wk) != repeat){
                index[j++] = i;
                rep[k++] = wk;
                row++;
            }
        }
        /*Sorting*/
        for(i = 0; i < row; i++){
            min = rep[i];
            ind = i;
            for(j = i + 1; j < row; j++){
                if(min > rep[j]){
                    ind = j;
                    min = rep[j];
                }
            }
            tmp = rep[i];
            tmpind = index[i];
            rep[i] = min;
            index[i] = index[ind];
            rep[ind] = tmp;
            index[ind] = tmpind;
        }
        printf("Main text:\n");
        for (i = 0;i < countrow; i++) if (strlen(str[i]) != 0) printf("%s\n", str[i]);
        printf("\nResult:\n");
        for (i = 0; i < row; i++) if (strlen(str[index[i]]) != 0) printf("%s\n", str[index[i]]);
        /* Clear*/
        free(index);
        free(rep);
    }else puts("Error at memory allocation"); 
} 