/* parser.y — Mini Compiler (front-end -> Clean TAC + ASM backends)
   Expects a Flex scanner that returns:
   INT IF ELSE WHILE RETURN DEF
   ID (yylval.str)  NUM (yylval.ival)
   PLUS MINUS MUL DIV ASSIGN
   EQ NE LT GT LE GE
   LPAREN RPAREN LBRACE RBRACE SEMICOLON COMMA
*/

%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

/* ---------- Simple symbol table ---------- */
typedef struct Sym {
  char name[64];
  int is_var;  /* 1=var, 0=func */
  int value;   /* optional initial value */
} Sym;

#define MAX_SYMS 1024
static Sym SYMS[MAX_SYMS];
static int SYM_N = 0;

static void st_insert(const char* name, int is_var, int value){
  for(int i=0;i<SYM_N;i++) if(strcmp(SYMS[i].name,name)==0) return;
  strncpy(SYMS[SYM_N].name, name, 63);
  SYMS[SYM_N].name[63] = 0;
  SYMS[SYM_N].is_var = is_var;
  SYMS[SYM_N].value = value;
  SYM_N++;
  printf("ST: insert %-12s (is_var=%d, value=%d)\n", name, is_var, value);
}

static void print_st(void){
  puts("\n=== SYMBOL TABLE ===");
  for(int i=0;i<SYM_N;i++){
    printf("%-8s (var=%d, val=%d)\n", SYMS[i].name, SYMS[i].is_var, SYMS[i].value);
  }
}

/* ---------- TAC storage ---------- */
typedef struct { char text[256]; } TacLine;
#define MAX_TAC 20000
static TacLine TAC[MAX_TAC];
static int tacN = 0;

/* Append raw TAC (no echo while emitting) */
static void emit_raw(const char* fmt, ...){
  if(tacN >= MAX_TAC) return;
  va_list ap; va_start(ap, fmt);
  vsnprintf(TAC[tacN].text, sizeof(TAC[tacN].text), fmt, ap);
  va_end(ap);
  tacN++;
}

/* Common emit helpers (RAW TAC is already "register-style") */
static void emit1(const char* op, const char* a, const char* b){
  emit_raw("%s %s, %s", op, a, b);
}
static void emit3(const char* op, const char* d, const char* a, const char* b){
  emit_raw("%s %s, %s, %s", op, d, a, b);
}
static void emit_label(const char* L){ emit_raw("LABEL %s", L); }
static void emit_goto (const char* L){ emit_raw("GOTO %s", L); }
static void emit_ifz  (const char* t, const char* L){ emit_raw("IF_FALSE %s GOTO %s", t, L); }
static void emit_param(const char* t){ emit_raw("PARAM %s", t); }
static void emit_call_stmt(const char* fname, int argc){ emit_raw("CALL %s, %d", fname, argc); }
static void emit_callr (const char* dst, const char* fname, int argc){ emit_raw("CALLR %s, %s, %d", dst, fname, argc); }

/* ---------- Clean TAC pretty-printer ---------- */
static void output_clean_tac(void){
  puts("\n=== TAC (Clean) ===");
  for(int i=0;i<tacN;i++){
    const char* s = TAC[i].text;

    /* LABEL Lk  ->  Lk: */
    if(!strncmp(s,"LABEL ",6)){
      printf("%s:\n", s+6);
      continue;
    }

    /* GOTO Lk -> goto Lk */
    if(!strncmp(s,"GOTO ",5)){
      printf("goto %s\n", s+5);
      continue;
    }

    /* IF_FALSE tX GOTO Lk -> ifFalse tX goto Lk */
    if(!strncmp(s,"IF_FALSE ",9)){
      char cond[64], lab[64];
      if(sscanf(s, "IF_FALSE %63s GOTO %63s", cond, lab)==2){
        printf("ifFalse %s goto %s\n", cond, lab);
      } else {
        printf("%s\n", s); /* fallback */
      }
      continue;
    }

    /* PARAM x -> param x */
    if(!strncmp(s,"PARAM ",6)){
      printf("param %s\n", s+6);
      continue;
    }

    /* CALLR t, f, n -> t = call f, n */
    if(!strncmp(s,"CALLR ",6)){
      char dst[64], fname[64]; int n;
      if(sscanf(s, "CALLR %63[^,], %63[^,], %d", dst, fname, &n)==3){
        printf("%s = call %s, %d\n", dst, fname, n);
      } else {
        printf("%s\n", s);
      }
      continue;
    }

    /* CALL f, n -> call f, n */
    if(!strncmp(s,"CALL ",5)){
      char fname[64]; int n;
      if(sscanf(s, "CALL %63[^,], %d", fname, &n)==2){
        printf("call %s, %d\n", fname, n);
      } else {
        printf("%s\n", s);
      }
      continue;
    }

    /* MOV d, a -> d = a */
    if(!strncmp(s,"MOV ",4)){
      char dst[64], src[64];
      if(sscanf(s, "MOV %63[^,], %63s", dst, src)==2){
        printf("%s = %s\n", dst, src);
      } else {
        printf("%s\n", s);
      }
      continue;
    }

    /* Binary ops -> d = a op b */
    char op[8], dst[64], a[64], b[64];
    if(sscanf(s, "%7s %63[^,], %63[^,], %63s", op, dst, a, b)==4){
      const char* sym = NULL;
      if(!strcmp(op,"ADD")) sym = "+";
      else if(!strcmp(op,"SUB")) sym = "-";
      else if(!strcmp(op,"MUL")) sym = "*";
      else if(!strcmp(op,"DIV")) sym = "/";
      else if(!strcmp(op,"LT")) sym = "<";
      else if(!strcmp(op,"GT")) sym = ">";
      else if(!strcmp(op,"LE")) sym = "<=";
      else if(!strcmp(op,"GE")) sym = ">=";
      else if(!strcmp(op,"EQ")) sym = "==";
      else if(!strcmp(op,"NE")) sym = "!=";

      if(sym){
        printf("%s = %s %s %s\n", dst, a, sym, b);
        continue;
      }
    }

    /* Fallback: print line as-is */
    printf("%s\n", s);
  }
}

/* ---------- temp/label utils ---------- */
static int tmp_id=0, lbl_id=0;
static char* newtmp(void){
  char buf[32]; sprintf(buf, "t%d", tmp_id++);
  return strdup(buf);
}
static char* newlbl(void){
  char buf[32]; sprintf(buf, "L%d", lbl_id++);
  return strdup(buf);
}

/* ---------- if/while label stacks ---------- */
#define MAX_NEST 1024
static char* ifElseStack[MAX_NEST];
static char* ifEndStack [MAX_NEST];
static int ifTop = 0;

static char* whileBegStack[MAX_NEST];
static char* whileEndStack[MAX_NEST];
static int whileTop = 0;

/* ---------- ASM backends ---------- */
/* --- Helpers --- */
static int is_number(const char* s){
  if(!s||!*s) return 0;
  int i=0; if(s[i]=='+'||s[i]=='-') i++;
  int seen=0;
  for(; s[i]; i++){
    if(s[i]<'0'||s[i]>'9') return 0;
    seen=1;
  }
  return seen;
}

/* 1) Register-3addr view (very close to your RAW TAC) */
static void output_asm_register(void){
  puts("\n=== ASM (Register-3addr) ===");
  for(int i=0;i<tacN;i++){
    const char* s = TAC[i].text;

    if(!strncmp(s,"LABEL ",6)){ printf("%s:\n", s+6); continue; }
    if(!strncmp(s,"GOTO ",5)){  printf("JMP %s\n", s+5); continue; }

    if(!strncmp(s,"IF_FALSE ",9)){
      char cond[64], lab[64];
      if(sscanf(s, "IF_FALSE %63s GOTO %63s", cond, lab)==2){
        /* JZ cond, label */
        printf("JZ %s, %s\n", cond, lab);
      } else {
        printf("%s\n", s);
      }
      continue;
    }

    /* CALLR/CALL/PARAM/MOV/ops/RET: print as-is or with commas normalized */
    if(!strncmp(s,"CALLR ",6) || !strncmp(s,"CALL ",5) ||
       !strncmp(s,"PARAM ",6) || !strncmp(s,"RET",3)   ||
       !strncmp(s,"MOV ",4)     ){
      printf("%s\n", s);
      continue;
    }

    /* Ops already in "OP d, a, b" format */
    printf("%s\n", s);
  }
}

/* 2) Stack-VM translation */
static void output_asm_stack(void){
  puts("\n=== ASM (StackVM) ===");
  for(int i=0;i<tacN;i++){
    char line[256]; strncpy(line, TAC[i].text, sizeof(line)-1); line[sizeof(line)-1]=0;

    /* LABEL Lk */
    if(!strncmp(line,"LABEL ",6)){ printf("LABEL %s\n", line+6); continue; }

    /* GOTO Lk */
    if(!strncmp(line,"GOTO ",5)){ printf("JMP %s\n", line+5); continue; }

    /* IF_FALSE tX GOTO Lk */
    if(!strncmp(line,"IF_FALSE ",9)){
      char cond[64], lab[64];
      if(sscanf(line, "IF_FALSE %63s GOTO %63s", cond, lab)==2){
        printf("LOAD %s\n", cond);
        printf("JZ %s\n", lab);
      } else {
        printf("; unparsed %s\n", line);
      }
      continue;
    }

    /* PARAM x  -> PUSHARG x */
    if(!strncmp(line,"PARAM ",6)){
      printf("PUSHARG %s\n", line+6);
      continue;
    }

    /* CALLR t, f, n */
    if(!strncmp(line,"CALLR ",6)){
      char dst[64], fn[64]; int n=0;
      if(sscanf(line, "CALLR %63[^,], %63[^,], %d", dst, fn, &n)==3){
        printf("CALL %s, %d\n", fn, n);
        printf("MOVR %s, R0\n", dst);
      } else {
        printf("; unparsed %s\n", line);
      }
      continue;
    }

    /* CALL f, n */
    if(!strncmp(line,"CALL ",5)){
      char fn[64]; int n=0;
      if(sscanf(line, "CALL %63[^,], %d", fn, &n)==2){
        printf("CALL %s, %d\n", fn, n);
      } else {
        printf("; unparsed %s\n", line);
      }
      continue;
    }

    /* MOV d, a */
    if(!strncmp(line,"MOV ",4)){
      char d[64], a[64];
      if(sscanf(line, "MOV %63[^,], %63s", d, a)==2){
        if(is_number(a)) printf("LOADI %s\n", a);
        else             printf("LOAD %s\n", a);
        printf("STORE %s\n", d);
      } else {
        printf("; unparsed %s\n", line);
      }
      continue;
    }

    /* Binary ops: OP d, a, b  -> push a; push b; OP; STORE d */
    {
      char op[8], d[64], a[64], b[64];
      if(sscanf(line, "%7s %63[^,], %63[^,], %63s", op, d, a, b)==4){
        /* push a */
        if(is_number(a)) printf("LOADI %s\n", a);
        else             printf("LOAD %s\n", a);
        /* push b */
        if(is_number(b)) printf("LOADI %s\n", b);
        else             printf("LOAD %s\n", b);

        if(!strcmp(op,"ADD")||!strcmp(op,"SUB")||!strcmp(op,"MUL")||!strcmp(op,"DIV")||
           !strcmp(op,"LT") ||!strcmp(op,"GT") ||!strcmp(op,"LE") ||!strcmp(op,"GE") ||
           !strcmp(op,"EQ") ||!strcmp(op,"NE")){
          printf("%s\n", op);
          printf("STORE %s\n", d);
          continue;
        }
      }
    }

    /* RET */
    if(!strcmp(line,"RET")==0){ printf("RET\n"); continue; }

    /* Fallback */
    printf("; unparsed %s\n", line);
  }
}

/* lexer & error */
int yylex(void);
void yyerror(const char* s){ fprintf(stderr, "ERROR: %s\n", s); }

%}

/* ---------- Bison types & tokens ---------- */
%union {
  int   ival;
  char* str;
}

%token INT IF ELSE WHILE RETURN DEF
%token <str> ID
%token <ival> NUM
%token PLUS MINUS MUL DIV ASSIGN
%token EQ NE LT GT LE GE
%token LPAREN RPAREN LBRACE RBRACE SEMICOLON COMMA

%type <str> expr term factor bexpr
%type <ival> opt_arglist arglist

%left PLUS MINUS
%left MUL DIV
%nonassoc LT GT LE GE EQ NE
%nonassoc ELSE
%nonassoc IFX

%start program

%%

program
  : toplevel_list
  ;

toplevel_list
  : /* empty */
  | toplevel_list toplevel
  ;

toplevel
  : vardecl
  | stmt
  | funcdef
  ;

/* ---------- Declarations ---------- */
vardecl
  : INT ID SEMICOLON
      { st_insert($2, 1, 0); }
  | INT ID ASSIGN expr SEMICOLON
      { st_insert($2, 1, 0); emit1("MOV", $2, $4); }
  ;

/* ---------- Statements & Blocks ---------- */
stmt
  : ID ASSIGN expr SEMICOLON        { emit1("MOV", $1, $3); }
  | ID LPAREN opt_arglist RPAREN SEMICOLON
      { emit_call_stmt($1, $3); }
  | RETURN expr SEMICOLON
      { emit1("MOV", "R0", $2); emit_raw("RET"); }
  | block
  | SEMICOLON
  /* IF with ELSE — put BEFORE the no-else rule */
  | IF LPAREN bexpr RPAREN
      {
        ifElseStack[ifTop] = newlbl();
        ifEndStack [ifTop] = newlbl();
        emit_ifz($3, ifElseStack[ifTop]);    /* if false -> else */
      }
    block
      {
        emit_goto(ifEndStack[ifTop]);        /* jump over else */
        emit_label(ifElseStack[ifTop]);      /* else label */
      }
    ELSE block
      {
        emit_label(ifEndStack[ifTop]);       /* end label */
        ifTop++;
      }
  /* IF without ELSE — AFTER, with %prec IFX */
  | IF LPAREN bexpr RPAREN
      {
        ifElseStack[ifTop] = newlbl();
        ifEndStack [ifTop] = newlbl();
        emit_ifz($3, ifElseStack[ifTop]);    /* if false -> skip then */
      }
    block %prec IFX
      {
        emit_goto(ifEndStack[ifTop]);        /* end of then */
        emit_label(ifElseStack[ifTop]);      /* empty else */
        emit_label(ifEndStack[ifTop]);       /* end */
        ifTop++;
      }
  /* WHILE — recompute condition each iteration */
  | WHILE LPAREN
      {
        whileBegStack[whileTop] = newlbl();
        whileEndStack[whileTop] = newlbl();
        emit_label(whileBegStack[whileTop]);     /* loop begin BEFORE bexpr */
      }
    bexpr RPAREN
      {
        emit_ifz($4, whileEndStack[whileTop]);   /* exit if condition false */
      }
    block
      {
        emit_goto(whileBegStack[whileTop]);      /* back to begin */
        emit_label(whileEndStack[whileTop]);     /* loop end */
        whileTop++;
      }
  ;

block
  : LBRACE stmtlist RBRACE
  ;

stmtlist
  : /* empty */
  | stmtlist vardecl
  | stmtlist stmt
  ;

/* ---------- Function definition ---------- */
funcdef
  : DEF ID
      { st_insert($2, 0, 0); emit_label($2); }
    LPAREN fparams_opt RPAREN
    block
  ;

fparams_opt
  : /* empty */
  | fparams
  ;

fparams
  : INT ID                  { st_insert($2, 1, 0); }
  | fparams COMMA INT ID    { st_insert($4, 1, 0); }
  ;

/* ---------- Expressions ---------- */
expr
  : expr PLUS term
      { char* t=newtmp(); emit3("ADD", t, $1, $3); $$=t; }
  | expr MINUS term
      { char* t=newtmp(); emit3("SUB", t, $1, $3); $$=t; }
  | term
  ;

term
  : term MUL factor
      { char* t=newtmp(); emit3("MUL", t, $1, $3); $$=t; }
  | term DIV factor
      { char* t=newtmp(); emit3("DIV", t, $1, $3); $$=t; }
  | factor
  ;

factor
  : NUM
      { char buf[64]; sprintf(buf, "%d", $1); $$=strdup(buf); }
  | ID
      { $$=$1; }
  | ID LPAREN opt_arglist RPAREN
      { char* t=newtmp(); emit_callr(t, $1, $3); $$=t; }
  | LPAREN expr RPAREN
      { $$=$2; }
  ;

/* boolean/relational expression yields temp 0/1 */
bexpr
  : expr LT expr  { char* t=newtmp(); emit3("LT", t, $1, $3); $$=t; }
  | expr GT expr  { char* t=newtmp(); emit3("GT", t, $1, $3); $$=t; }
  | expr LE expr  { char* t=newtmp(); emit3("LE", t, $1, $3); $$=t; }
  | expr GE expr  { char* t=newtmp(); emit3("GE", t, $1, $3); $$=t; }
  | expr EQ expr  { char* t=newtmp(); emit3("EQ", t, $1, $3); $$=t; }
  | expr NE expr  { char* t=newtmp(); emit3("NE", t, $1, $3); $$=t; }
  ;

/* ---------- Call arguments ---------- */
opt_arglist
  : /* empty */     { $$ = 0; }
  | arglist         { $$ = $1; }
  ;

arglist
  : expr            { emit_param($1); $$ = 1; }
  | arglist COMMA expr
      { emit_param($3); $$ = $1 + 1; }
  ;

%%

/* ---------- Driver ---------- */
int main(void){
  puts("Mini Compiler Starting...");
  if(yyparse()==0){
    print_st();
    output_clean_tac();      /* Pretty, readable TAC */
    output_asm_register();   /* Your example style (3-addr) */
    output_asm_stack();      /* Optional StackVM view */
  }
  puts("Compilation Finished.");
  return 0;
}

