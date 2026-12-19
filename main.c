#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include<string.h>
#include <errno.h>
#ifdef OS_TYPE
#define CLS system("clear")
#else
#define CLS system("cls")
#endif /* OS_TYPE */
#define MAXSTRLEN 1024

int menu(){
    int change;
    do
    {
        printf("Choose the method of text transmission:\n 1. Terminal \n 2. File \n Enter: ");
        change=myinput();
        CLS;
    } while (change < 1 || change > 2);
    return change;
}
void myfgets(char *str, int lim, FILE* df){
    int i=0;
    char *stroca;
    if ((stroca=(char*)malloc(MAXSTRLEN*sizeof(char)))!=NULL){
        fgets(stroca,lim,df);
        for (i=0;(stroca[i]!='\0' && stroca[i]!='\n');i++)str[i]=stroca[i];
        str[i] =  '\0';
        free(stroca);
    }
    else puts("Error at memory allocation"); 
}
void mygets(char *str, int lim){
    int i=0;
    char sim;
    while((sim=getchar()) != '\n' && i < lim-1 ){
        str[i++] = sim;
    }
    str[i] =  '\0';
}
int myinput(){
    int count;
    scanf("%i",&count);
    while(getchar()!='\n');
    return count;
}
void to_lower(char *str){
    int i,b;
    for (i=0;str[i]!='\0';i++){
        b = tolower((int)str[i]);
        str[i]=(char)b;
    }
}
int wordcount(char *str,char *sep,char *word){
    char *stroca,*posit;
    int counter=0;
    if (((stroca = (char*)malloc(MAXSTRLEN*sizeof(char)))!=NULL)){
        strcpy(stroca, str);
        to_lower(stroca);
        posit= strtok(stroca,sep);
        while (posit != NULL) {
            if (strcmp(posit,word)==0) counter++;
            posit = strtok(NULL, sep);  
        }
    }
    else puts("Error at memory allocation");
    return counter;
}
char** result(char **str, char *sep,char *word,int repeat,int countrow){
    int i,j,k,row,*index, *rep, wk;
    char **res;
    if (((index=(int*)malloc(countrow*sizeof(int)))!=NULL) && ((rep=(int*)malloc(countrow*sizeof(int)))!=NULL)){
        wk=wordcount(str[i],sep,word);
        for(i=0,j=0,k=0;i<countrow;i++){
            if ((wk)<repeat){
                index[j++]=i;
                rep[k++]= wk;
                row++;
            }
        }
        for(i=0;i<row;i++) printf("Index %i repeat %i\n",index[i],rep[i]);
        
    }
    else puts("Error at memory allocation");

} 
int main(){
    int countrow = 0,i, countword;
    FILE *df;
    char **str, *separators,*word;
    if (((word=(char*)malloc(64*sizeof(char)))!=NULL) && ((separators=(char*)malloc(64*sizeof(char)))!=NULL));
    else puts("Error at memory allocation");
    do
    {
        printf("Enter the number of lines: ");
        countrow=myinput();
    } while (countrow <= 0);
    printf("Enter the delimiter string: ");
    mygets(separators,64);
    printf("%s",separators);
    if ((str=(char**)malloc(countrow*sizeof(char*)))!=NULL){
        for(i=0;i<countrow;i++){
            if ((str[i]=(char*)malloc(MAXSTRLEN*sizeof(char)))!=NULL);
            else puts("Error at memory allocation");
        }
    }else puts("Error at memory allocation");
    
    /*Selecting the reading mode*/
    if (menu()==1) {
        for(i=0;i<countrow;i++) mygets(str[i],MAXSTRLEN);
    } else {
        if ((df=fopen("Text.txt","r"))!=NULL){
            for (i=0;i<countrow;i++) myfgets(str[i],MAXSTRLEN,df);
            if(fclose(df) == EOF) puts("Error");
            else puts("Ok");
        } else puts("error");
    }
    CLS;

    printf("Enter the word: ");
    mygets(word,64);
    do
    {
        printf("Enter the number of times the word is repeated: ");
        countword=myinput();
    } while (countword <= 0);
    printf("word: %s \ncount: %i\nsep: %s\n",word,countword,separators);
    to_lower(word);
    result(str,separators,word,countword,countrow);
  
    for (i=0;i<countrow;i++) printf("%s\n",str[i]);
    
    free(word);
    free(separators);
    for (i=0;i<countrow;i++) free(str[i]);
    free(str);
    return 0;
}