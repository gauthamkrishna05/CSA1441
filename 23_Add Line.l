%{
#include <stdio.h>
int line = 1;
%}

%%
.*     { fprintf(yyout,"%d. %s",line, yytext); line++; }
%%

int main()
{
    yyin=fopen("sample.txt","r");
    yyout=fopen("out.txt","w");
    yylex();
    return 0;
}
int yywrap(){ return 1; }
