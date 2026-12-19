/* recognize tokens for the calculator and print them out */
%{
#include "calculadora.tab.h"
%}

%%
"+" 	{ return ADD; }
"-"	 	{ return SUB; }
"*" 	{ return MUL; }
"/" 	{ return DIV; }
"(" 	{ return APAR;}
")" 	{ return FPAR;}
[0-9]+	{ yylval = atoi(yytext); return NUMBER; }
\n 		{ return EOL; }
[ \t] 	{ /* ignore whitespace */ }
. 		{ printf("Mystery character %c\n", *yytext); }
%%
