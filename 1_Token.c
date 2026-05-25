#include <stdio.h>
#include <ctype.h>
#include <string.h>

int isKeyword(char str[]) {
    char keywords[][10] = {"int", "float", "if", "else", "while", "return"};
    int i;

    for(i = 0; i < 6; i++) {
        if(strcmp(str, keywords[i]) == 0)
            return 1;
    }
    return 0;
}

int main() {
    FILE *fp;
    char ch, buffer[20];
    int i;

    fp = fopen("input.c", "r");

    if(fp == NULL) {
        printf("File not found\n");
        return 0;
    }

    while((ch = fgetc(fp)) != EOF) {

        /* Identifier or Keyword */
        if(isalpha(ch)) {
            i = 0;
            buffer[i++] = ch;

            while(isalnum(ch = fgetc(fp))) {
                buffer[i++] = ch;
            }

            buffer[i] = '\0';

            if(isKeyword(buffer))
                printf("Keyword: %s\n", buffer);
            else
                printf("Identifier: %s\n", buffer);
        }

        /* Constant */
        else if(isdigit(ch)) {
            printf("Constant: %c\n", ch);
        }

        /* Operators */
        else if(ch=='+' || ch=='-' || ch=='*' || ch=='/' || ch=='=') {
            printf("Operator: %c\n", ch);
        }
    }

    fclose(fp);
    return 0;
}
