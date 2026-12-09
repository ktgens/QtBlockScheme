%option noyywrap nounistd never-interactive

%{
#include <cstring>
#include <cstdlib>
#include "uml.tab.hpp"

#ifdef _MSC_VER
#define strdup _strdup
#endif
%}

%%

"//".*                      { }
"/*"([^*]|\*+[^*/])*\*+"/"  { }
"#"[^\n]*                   { }
\"([^\"\\]|\\.)*\"          { }
\'([^\'\\]|\\.)*\'          { }

"class"                     { return CLASS; }
"struct"                    { return STRUCT; }
"public"                    { return PUBLIC; }
"private"                   { return PRIVATE; }
"protected"                 { return PROTECTED; }
"virtual"                   { return VIRTUAL; }
"="[ \t]*"0"                { return PURE_ZERO; }
"::"                        { return DOUBLE_COLON; }

[a-zA-Z_][a-zA-Z0-9_]*      { yylval.str = strdup(yytext); return IDENT; }

"{"                         { return '{'; }
"}"                         { return '}'; }
":"                         { return ':'; }
";"                         { return ';'; }
"("                         { return '('; }
")"                         { return ')'; }

[ \t\r\n]+                  { }
.                           { return OTHER; }

%%
