#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include<string.h>
#include <errno.h>
#ifdef OS_TYPE
#define CLS system("clear")
#else
#define CLS system("cls")
#endif
#define MAXSTRLEN 1024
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
    i=0;
    if ((stroca = (char*)malloc(MAXSTRLEN*sizeof(char))) != NULL){
        if(fgets(stroca,lim,df) != NULL){
            for (i=0;(stroca[i] !='\0' && stroca[i] != '\n');i++)str[i]=stroca[i];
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
    i=0;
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
    for (i=0; str[i] != '\0'; i++){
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
        posit= strtok(stroca,sep);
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
    char **res;
    row = 0;
    min = -1;
    if (((index = (int*)malloc(countrow*sizeof(int))) != NULL) && ((rep = (int*)malloc(countrow*sizeof(int))) != NULL)){
        for(i = 0, j = 0, k = 0; i < countrow; i++){
            wk=wordcount(str[i], sep,word, reg);
            if ((wk) < repeat){
                index[j++] = i;
                rep[k++] = wk;
                row++;
            }
        }
        /*Sorting*/
        for(i=0; i < row; i++){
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
        /*Formation of the resulting array*/
        if ((res = (char**)malloc(row*sizeof(char*))) != NULL){
            for(i = 0; i < row; i++){
                if ((res[i] = (char*)malloc(MAXSTRLEN*sizeof(char)))!=NULL){
                    res[i] = str[index[i]];
                }
                else puts("Error at memory allocation");
            }
        }else puts("Error at memory allocation");

    }else puts("Error at memory allocation");
    printf("Main text:\n");
    for (i = 0;i < countrow; i++) printf("%s\n", str[i]);
    printf("Result:\n");
    for (i = 0; i < row; i++) printf("%s\n", res[i]);
    /* Clear*/
    free(index);
    free(rep);
    for(i = 0; i < row; i++) free(res[i]);
    free(res);
} 
int main(){
    int countrow, i, countword, divergence, reg;
    FILE *df;
    char **str, *separators, *word;
    countrow = 0;
    divergence = 0;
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
    printf("%s",separators);
    if ((str = (char**)malloc(countrow*sizeof(char*))) != NULL){
        for(i = 0; i < countrow; i++){
            if ((str[i] = (char*)malloc(MAXSTRLEN*sizeof(char))) != NULL);
            else puts("Error at memory allocation");
        }
    }else puts("Error at memory allocation");
    CLS;
    
    /*Selecting the reading mode*/
    if (menu() == 1) {
        for(i = 0; i < countrow; i++) mygets(str[i],MAXSTRLEN);
    } else {
        if ((df=fopen("Text.txt","r"))!=NULL){
            for (i = 0; i < countrow; i++) myfgets(str[i],MAXSTRLEN,df);
            if(fclose(df) == EOF) puts("Error");
            else puts("Ok");
        } else puts("error");
    }
    /*Check for empty strings*/
    for(i = 0; i < countrow; i++){
        if (strlen(str[i]) == 0){
            divergence++;
        }
    }
    countrow = countrow - divergence;

    CLS;
    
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
    } while (reg < 1 && reg>2);
    

    result(str,separators,word,countword,countrow,reg);
    
    /* Clear*/
    free(word);
    free(separators);
    for (i = 0; i < (countrow + divergence); i++) free(str[i]);
    free(str);
    return 0;
}