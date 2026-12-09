%{
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>
#include "uml_parser.h"

extern int yylex();
extern FILE *yyin;
extern void yyrestart(FILE *input_file);
void yyerror(const char *) {}

static std::vector<ParsedClass> g_classes;
static ParsedClass g_current;
static std::string g_visibility = "-";
static std::vector<std::string> g_stmtTokens;
static bool g_stmtIsMethod = false;
static bool g_stmtHasPureZero = false;

static void flushMember()
{
    if (!g_stmtTokens.empty()) {
        std::string entry = g_visibility + " ";
        if (g_stmtIsMethod) {
            entry += g_stmtTokens.back() + "()";
        } else if (g_stmtTokens.size() >= 2) {
            entry += g_stmtTokens[g_stmtTokens.size() - 2] + " " + g_stmtTokens.back();
        } else {
            entry += g_stmtTokens.back();
        }
        g_current.members.push_back(entry);
        if (g_stmtHasPureZero) {
            g_current.isInterface = true;
        }
    }
    g_stmtTokens.clear();
    g_stmtIsMethod = false;
    g_stmtHasPureZero = false;
}
%}

%union {
    char *str;
}

%token CLASS STRUCT PUBLIC PRIVATE PROTECTED VIRTUAL PURE_ZERO DOUBLE_COLON OTHER
%token <str> IDENT
%type <str> class_kw base_opt

%%

program
    : /* empty */
    | program top_item
    ;

top_item
    : class_decl
    | forward_decl
    | skip_any
    ;

forward_decl
    : class_kw IDENT ';' { free($2); }
    ;

class_decl
    : class_kw IDENT base_opt
      {
          g_current = ParsedClass();
          g_current.name = $2;
          free($2);
          g_current.baseClass = "";
          if ($<str>3) {
              g_current.baseClass = $<str>3;
              free($<str>3);
          }
          g_visibility = ($<str>1 && std::string($<str>1) == "struct") ? "+" : "-";
          g_stmtTokens.clear();
          g_stmtIsMethod = false;
          g_stmtHasPureZero = false;
      }
      '{' member_list '}' ';'
      {
          g_classes.push_back(g_current);
      }
    ;

class_kw
    : CLASS  { $<str>$ = (char*)"class"; }
    | STRUCT { $<str>$ = (char*)"struct"; }
    ;

base_opt
    : /* empty */              { $<str>$ = nullptr; }
    | ':' access_opt IDENT     { $<str>$ = $3; }
    ;

access_opt
    : /* empty */
    | PUBLIC
    | PRIVATE
    | PROTECTED
    ;

member_list
    : /* empty */
    | member_list member_item
    ;

member_item
    : PUBLIC ':'    { g_visibility = "+"; }
    | PRIVATE ':'   { g_visibility = "-"; }
    | PROTECTED ':' { g_visibility = "#"; }
    | decl_seq ';'  { flushMember(); }
    | decl_seq '{' block_body '}' { flushMember(); }
    | ';'
    ;

decl_seq
    : decl_tok
    | decl_seq decl_tok
    ;

decl_tok
    : IDENT
      {
          if (!g_stmtIsMethod) {
              g_stmtTokens.push_back($1);
          }
          free($1);
      }
    | VIRTUAL
    | DOUBLE_COLON
    | '(' { g_stmtIsMethod = true; }
    | ')'
    | PURE_ZERO { g_stmtHasPureZero = true; }
    | OTHER
    ;

block_body
    : /* empty */
    | block_body block_tok
    ;

block_tok
    : '{' block_body '}'
    | IDENT { free($1); }
    | CLASS | STRUCT | PUBLIC | PRIVATE | PROTECTED | VIRTUAL
    | PURE_ZERO | DOUBLE_COLON | OTHER
    | ':' | ';' | '(' | ')'
    ;

skip_any
    : IDENT { free($1); }
    | PUBLIC | PRIVATE | PROTECTED | VIRTUAL
    | PURE_ZERO | DOUBLE_COLON | OTHER
    | '{' | '}' | ':' | ';' | '(' | ')'
    ;

%%

std::vector<ParsedClass> parseCppWithYaccLex(const std::string &filePath)
{
    g_classes.clear();
    FILE *f = std::fopen(filePath.c_str(), "r");
    if (!f) {
        return g_classes;
    }
    yyrestart(f);
    yyparse();
    std::fclose(f);
    return g_classes;
}
