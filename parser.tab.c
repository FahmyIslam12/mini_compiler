/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison implementation for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015, 2018-2021 Free Software Foundation,
   Inc.

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <https://www.gnu.org/licenses/>.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* C LALR(1) parser skeleton written by Richard Stallman, by
   simplifying the original so-called "semantic" parser.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output, and Bison version.  */
#define YYBISON 30802

/* Bison version string.  */
#define YYBISON_VERSION "3.8.2"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1




/* First part of user prologue.  */
#line 10 "parser.y"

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


#line 396 "parser.tab.c"

# ifndef YY_CAST
#  ifdef __cplusplus
#   define YY_CAST(Type, Val) static_cast<Type> (Val)
#   define YY_REINTERPRET_CAST(Type, Val) reinterpret_cast<Type> (Val)
#  else
#   define YY_CAST(Type, Val) ((Type) (Val))
#   define YY_REINTERPRET_CAST(Type, Val) ((Type) (Val))
#  endif
# endif
# ifndef YY_NULLPTR
#  if defined __cplusplus
#   if 201103L <= __cplusplus
#    define YY_NULLPTR nullptr
#   else
#    define YY_NULLPTR 0
#   endif
#  else
#   define YY_NULLPTR ((void*)0)
#  endif
# endif

#include "parser.tab.h"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_INT = 3,                        /* INT  */
  YYSYMBOL_IF = 4,                         /* IF  */
  YYSYMBOL_ELSE = 5,                       /* ELSE  */
  YYSYMBOL_WHILE = 6,                      /* WHILE  */
  YYSYMBOL_RETURN = 7,                     /* RETURN  */
  YYSYMBOL_DEF = 8,                        /* DEF  */
  YYSYMBOL_ID = 9,                         /* ID  */
  YYSYMBOL_NUM = 10,                       /* NUM  */
  YYSYMBOL_PLUS = 11,                      /* PLUS  */
  YYSYMBOL_MINUS = 12,                     /* MINUS  */
  YYSYMBOL_MUL = 13,                       /* MUL  */
  YYSYMBOL_DIV = 14,                       /* DIV  */
  YYSYMBOL_ASSIGN = 15,                    /* ASSIGN  */
  YYSYMBOL_EQ = 16,                        /* EQ  */
  YYSYMBOL_NE = 17,                        /* NE  */
  YYSYMBOL_LT = 18,                        /* LT  */
  YYSYMBOL_GT = 19,                        /* GT  */
  YYSYMBOL_LE = 20,                        /* LE  */
  YYSYMBOL_GE = 21,                        /* GE  */
  YYSYMBOL_LPAREN = 22,                    /* LPAREN  */
  YYSYMBOL_RPAREN = 23,                    /* RPAREN  */
  YYSYMBOL_LBRACE = 24,                    /* LBRACE  */
  YYSYMBOL_RBRACE = 25,                    /* RBRACE  */
  YYSYMBOL_SEMICOLON = 26,                 /* SEMICOLON  */
  YYSYMBOL_COMMA = 27,                     /* COMMA  */
  YYSYMBOL_IFX = 28,                       /* IFX  */
  YYSYMBOL_YYACCEPT = 29,                  /* $accept  */
  YYSYMBOL_program = 30,                   /* program  */
  YYSYMBOL_toplevel_list = 31,             /* toplevel_list  */
  YYSYMBOL_toplevel = 32,                  /* toplevel  */
  YYSYMBOL_vardecl = 33,                   /* vardecl  */
  YYSYMBOL_stmt = 34,                      /* stmt  */
  YYSYMBOL_35_1 = 35,                      /* $@1  */
  YYSYMBOL_36_2 = 36,                      /* $@2  */
  YYSYMBOL_37_3 = 37,                      /* $@3  */
  YYSYMBOL_38_4 = 38,                      /* $@4  */
  YYSYMBOL_39_5 = 39,                      /* $@5  */
  YYSYMBOL_block = 40,                     /* block  */
  YYSYMBOL_stmtlist = 41,                  /* stmtlist  */
  YYSYMBOL_funcdef = 42,                   /* funcdef  */
  YYSYMBOL_43_6 = 43,                      /* $@6  */
  YYSYMBOL_fparams_opt = 44,               /* fparams_opt  */
  YYSYMBOL_fparams = 45,                   /* fparams  */
  YYSYMBOL_expr = 46,                      /* expr  */
  YYSYMBOL_term = 47,                      /* term  */
  YYSYMBOL_factor = 48,                    /* factor  */
  YYSYMBOL_bexpr = 49,                     /* bexpr  */
  YYSYMBOL_opt_arglist = 50,               /* opt_arglist  */
  YYSYMBOL_arglist = 51                    /* arglist  */
};
typedef enum yysymbol_kind_t yysymbol_kind_t;




#ifdef short
# undef short
#endif

/* On compilers that do not define __PTRDIFF_MAX__ etc., make sure
   <limits.h> and (if available) <stdint.h> are included
   so that the code can choose integer types of a good width.  */

#ifndef __PTRDIFF_MAX__
# include <limits.h> /* INFRINGES ON USER NAME SPACE */
# if defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stdint.h> /* INFRINGES ON USER NAME SPACE */
#  define YY_STDINT_H
# endif
#endif

/* Narrow types that promote to a signed type and that can represent a
   signed or unsigned integer of at least N bits.  In tables they can
   save space and decrease cache pressure.  Promoting to a signed type
   helps avoid bugs in integer arithmetic.  */

#ifdef __INT_LEAST8_MAX__
typedef __INT_LEAST8_TYPE__ yytype_int8;
#elif defined YY_STDINT_H
typedef int_least8_t yytype_int8;
#else
typedef signed char yytype_int8;
#endif

#ifdef __INT_LEAST16_MAX__
typedef __INT_LEAST16_TYPE__ yytype_int16;
#elif defined YY_STDINT_H
typedef int_least16_t yytype_int16;
#else
typedef short yytype_int16;
#endif

/* Work around bug in HP-UX 11.23, which defines these macros
   incorrectly for preprocessor constants.  This workaround can likely
   be removed in 2023, as HPE has promised support for HP-UX 11.23
   (aka HP-UX 11i v2) only through the end of 2022; see Table 2 of
   <https://h20195.www2.hpe.com/V2/getpdf.aspx/4AA4-7673ENW.pdf>.  */
#ifdef __hpux
# undef UINT_LEAST8_MAX
# undef UINT_LEAST16_MAX
# define UINT_LEAST8_MAX 255
# define UINT_LEAST16_MAX 65535
#endif

#if defined __UINT_LEAST8_MAX__ && __UINT_LEAST8_MAX__ <= __INT_MAX__
typedef __UINT_LEAST8_TYPE__ yytype_uint8;
#elif (!defined __UINT_LEAST8_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST8_MAX <= INT_MAX)
typedef uint_least8_t yytype_uint8;
#elif !defined __UINT_LEAST8_MAX__ && UCHAR_MAX <= INT_MAX
typedef unsigned char yytype_uint8;
#else
typedef short yytype_uint8;
#endif

#if defined __UINT_LEAST16_MAX__ && __UINT_LEAST16_MAX__ <= __INT_MAX__
typedef __UINT_LEAST16_TYPE__ yytype_uint16;
#elif (!defined __UINT_LEAST16_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST16_MAX <= INT_MAX)
typedef uint_least16_t yytype_uint16;
#elif !defined __UINT_LEAST16_MAX__ && USHRT_MAX <= INT_MAX
typedef unsigned short yytype_uint16;
#else
typedef int yytype_uint16;
#endif

#ifndef YYPTRDIFF_T
# if defined __PTRDIFF_TYPE__ && defined __PTRDIFF_MAX__
#  define YYPTRDIFF_T __PTRDIFF_TYPE__
#  define YYPTRDIFF_MAXIMUM __PTRDIFF_MAX__
# elif defined PTRDIFF_MAX
#  ifndef ptrdiff_t
#   include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  endif
#  define YYPTRDIFF_T ptrdiff_t
#  define YYPTRDIFF_MAXIMUM PTRDIFF_MAX
# else
#  define YYPTRDIFF_T long
#  define YYPTRDIFF_MAXIMUM LONG_MAX
# endif
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned
# endif
#endif

#define YYSIZE_MAXIMUM                                  \
  YY_CAST (YYPTRDIFF_T,                                 \
           (YYPTRDIFF_MAXIMUM < YY_CAST (YYSIZE_T, -1)  \
            ? YYPTRDIFF_MAXIMUM                         \
            : YY_CAST (YYSIZE_T, -1)))

#define YYSIZEOF(X) YY_CAST (YYPTRDIFF_T, sizeof (X))


/* Stored state numbers (used for stacks). */
typedef yytype_int8 yy_state_t;

/* State numbers in computations.  */
typedef int yy_state_fast_t;

#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(Msgid) dgettext ("bison-runtime", Msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(Msgid) Msgid
# endif
#endif


#ifndef YY_ATTRIBUTE_PURE
# if defined __GNUC__ && 2 < __GNUC__ + (96 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_PURE __attribute__ ((__pure__))
# else
#  define YY_ATTRIBUTE_PURE
# endif
#endif

#ifndef YY_ATTRIBUTE_UNUSED
# if defined __GNUC__ && 2 < __GNUC__ + (7 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_UNUSED __attribute__ ((__unused__))
# else
#  define YY_ATTRIBUTE_UNUSED
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YY_USE(E) ((void) (E))
#else
# define YY_USE(E) /* empty */
#endif

/* Suppress an incorrect diagnostic about yylval being uninitialized.  */
#if defined __GNUC__ && ! defined __ICC && 406 <= __GNUC__ * 100 + __GNUC_MINOR__
# if __GNUC__ * 100 + __GNUC_MINOR__ < 407
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")
# else
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")              \
    _Pragma ("GCC diagnostic ignored \"-Wmaybe-uninitialized\"")
# endif
# define YY_IGNORE_MAYBE_UNINITIALIZED_END      \
    _Pragma ("GCC diagnostic pop")
#else
# define YY_INITIAL_VALUE(Value) Value
#endif
#ifndef YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_END
#endif
#ifndef YY_INITIAL_VALUE
# define YY_INITIAL_VALUE(Value) /* Nothing. */
#endif

#if defined __cplusplus && defined __GNUC__ && ! defined __ICC && 6 <= __GNUC__
# define YY_IGNORE_USELESS_CAST_BEGIN                          \
    _Pragma ("GCC diagnostic push")                            \
    _Pragma ("GCC diagnostic ignored \"-Wuseless-cast\"")
# define YY_IGNORE_USELESS_CAST_END            \
    _Pragma ("GCC diagnostic pop")
#endif
#ifndef YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_END
#endif


#define YY_ASSERT(E) ((void) (0 && (E)))

#if !defined yyoverflow

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# ifdef YYSTACK_USE_ALLOCA
#  if YYSTACK_USE_ALLOCA
#   ifdef __GNUC__
#    define YYSTACK_ALLOC __builtin_alloca
#   elif defined __BUILTIN_VA_ARG_INCR
#    include <alloca.h> /* INFRINGES ON USER NAME SPACE */
#   elif defined _AIX
#    define YYSTACK_ALLOC __alloca
#   elif defined _MSC_VER
#    include <malloc.h> /* INFRINGES ON USER NAME SPACE */
#    define alloca _alloca
#   else
#    define YYSTACK_ALLOC alloca
#    if ! defined _ALLOCA_H && ! defined EXIT_SUCCESS
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
      /* Use EXIT_SUCCESS as a witness for stdlib.h.  */
#     ifndef EXIT_SUCCESS
#      define EXIT_SUCCESS 0
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's 'empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (0)
#  ifndef YYSTACK_ALLOC_MAXIMUM
    /* The OS might guarantee only one guard page at the bottom of the stack,
       and a page size can be as small as 4096 bytes.  So we cannot safely
       invoke alloca (N) if N exceeds 4096.  Use a slightly smaller number
       to allow for a few compiler-allocated temporary stack slots.  */
#   define YYSTACK_ALLOC_MAXIMUM 4032 /* reasonable circa 2006 */
#  endif
# else
#  define YYSTACK_ALLOC YYMALLOC
#  define YYSTACK_FREE YYFREE
#  ifndef YYSTACK_ALLOC_MAXIMUM
#   define YYSTACK_ALLOC_MAXIMUM YYSIZE_MAXIMUM
#  endif
#  if (defined __cplusplus && ! defined EXIT_SUCCESS \
       && ! ((defined YYMALLOC || defined malloc) \
             && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef EXIT_SUCCESS
#    define EXIT_SUCCESS 0
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined EXIT_SUCCESS
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined EXIT_SUCCESS
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* !defined yyoverflow */

#if (! defined yyoverflow \
     && (! defined __cplusplus \
         || (defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE)) \
      + YYSTACK_GAP_MAXIMUM)

# define YYCOPY_NEEDED 1

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack_alloc, Stack)                           \
    do                                                                  \
      {                                                                 \
        YYPTRDIFF_T yynewbytes;                                         \
        YYCOPY (&yyptr->Stack_alloc, Stack, yysize);                    \
        Stack = &yyptr->Stack_alloc;                                    \
        yynewbytes = yystacksize * YYSIZEOF (*Stack) + YYSTACK_GAP_MAXIMUM; \
        yyptr += yynewbytes / YYSIZEOF (*yyptr);                        \
      }                                                                 \
    while (0)

#endif

#if defined YYCOPY_NEEDED && YYCOPY_NEEDED
/* Copy COUNT objects from SRC to DST.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(Dst, Src, Count) \
      __builtin_memcpy (Dst, Src, YY_CAST (YYSIZE_T, (Count)) * sizeof (*(Src)))
#  else
#   define YYCOPY(Dst, Src, Count)              \
      do                                        \
        {                                       \
          YYPTRDIFF_T yyi;                      \
          for (yyi = 0; yyi < (Count); yyi++)   \
            (Dst)[yyi] = (Src)[yyi];            \
        }                                       \
      while (0)
#  endif
# endif
#endif /* !YYCOPY_NEEDED */

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  3
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   100

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  29
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  23
/* YYNRULES -- Number of rules.  */
#define YYNRULES  52
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  98

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   283


/* YYTRANSLATE(TOKEN-NUM) -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, with out-of-bounds checking.  */
#define YYTRANSLATE(YYX)                                \
  (0 <= (YYX) && (YYX) <= YYMAXUTOK                     \
   ? YY_CAST (yysymbol_kind_t, yytranslate[YYX])        \
   : YYSYMBOL_YYUNDEF)

/* YYTRANSLATE[TOKEN-NUM] -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex.  */
static const yytype_int8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,   362,   362,   366,   367,   371,   372,   373,   378,   380,
     386,   387,   389,   391,   392,   395,   401,   394,   412,   411,
     426,   432,   425,   444,   448,   449,   450,   456,   455,   462,
     463,   467,   468,   473,   475,   477,   481,   483,   485,   489,
     491,   493,   495,   501,   502,   503,   504,   505,   506,   511,
     512,   516,   517
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if YYDEBUG || 0
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "\"end of file\"", "error", "\"invalid token\"", "INT", "IF", "ELSE",
  "WHILE", "RETURN", "DEF", "ID", "NUM", "PLUS", "MINUS", "MUL", "DIV",
  "ASSIGN", "EQ", "NE", "LT", "GT", "LE", "GE", "LPAREN", "RPAREN",
  "LBRACE", "RBRACE", "SEMICOLON", "COMMA", "IFX", "$accept", "program",
  "toplevel_list", "toplevel", "vardecl", "stmt", "$@1", "$@2", "$@3",
  "$@4", "$@5", "block", "stmtlist", "funcdef", "$@6", "fparams_opt",
  "fparams", "expr", "term", "factor", "bexpr", "opt_arglist", "arglist", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-38)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-1)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int8 yypact[] =
{
     -38,    13,    -2,   -38,     7,    -3,     3,    33,    26,   -12,
     -38,   -38,   -38,   -38,   -38,   -38,   -38,    41,    33,   -38,
      16,   -38,    33,     6,    20,   -38,   -38,    33,    33,     5,
      33,   -38,    52,    34,    33,    33,    42,    33,    33,   -38,
      33,    33,    40,    15,    48,    43,    51,   -38,   -38,   -38,
      25,    33,    33,    33,    33,    33,    33,   -38,    56,    57,
     -38,    20,    20,   -38,   -38,    78,   -38,    58,    33,   -38,
      48,    48,    48,    48,    48,    48,    59,    59,   -38,   -38,
      73,    62,    60,   -38,    48,   -38,   -38,    59,   -38,    59,
      83,    84,   -38,   -38,    79,    59,   -38,   -38
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       3,     0,     2,     1,     0,     0,     0,     0,     0,     0,
      24,    14,     4,     5,     6,    13,     7,     0,     0,    20,
      40,    39,     0,     0,    35,    38,    27,     0,    49,     0,
       0,     8,     0,     0,     0,    49,     0,     0,     0,    12,
       0,     0,     0,     0,    51,     0,    50,    23,    25,    26,
       0,     0,     0,     0,     0,     0,     0,    15,     0,     0,
      42,    33,    34,    36,    37,    29,    10,     0,     0,     9,
      47,    48,    43,    44,    45,    46,     0,     0,    21,    41,
       0,     0,    30,    11,    52,    16,    19,     0,    31,     0,
       0,     0,    22,    28,     0,     0,    32,    17
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
     -38,   -38,   -38,   -38,    61,    63,   -38,   -38,   -38,   -38,
     -38,   -37,   -38,   -38,   -38,   -38,   -38,    -7,    37,    36,
      64,    65,   -38
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int8 yydefgoto[] =
{
       0,     1,     2,    12,    13,    14,    76,    91,    77,    34,
      87,    15,    29,    16,    42,    81,    82,    32,    24,    25,
      33,    45,    46
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int8 yytable[] =
{
      23,     4,     5,    27,     6,     7,     8,     9,     4,     5,
      28,     6,     7,     3,     9,    36,    17,    37,    38,    18,
      43,    44,    10,    50,    11,    19,    37,    38,    44,    10,
      47,    11,    39,    40,    41,    26,    37,    38,    35,    85,
      86,    66,    20,    21,    70,    71,    72,    73,    74,    75,
      92,    69,    93,    37,    38,    22,    30,    57,    97,    37,
      38,    84,    65,    37,    38,    60,    67,    31,    51,    52,
      53,    54,    55,    56,    61,    62,    63,    64,    68,    78,
      79,    80,    88,    10,    83,    89,    94,    90,    96,    95,
      48,     0,    49,     0,     0,     0,     0,     0,    58,     0,
      59
};

static const yytype_int8 yycheck[] =
{
       7,     3,     4,    15,     6,     7,     8,     9,     3,     4,
      22,     6,     7,     0,     9,    22,     9,    11,    12,    22,
      27,    28,    24,    30,    26,    22,    11,    12,    35,    24,
      25,    26,    26,    13,    14,     9,    11,    12,    22,    76,
      77,    26,     9,    10,    51,    52,    53,    54,    55,    56,
      87,    26,    89,    11,    12,    22,    15,    23,    95,    11,
      12,    68,    22,    11,    12,    23,    23,    26,    16,    17,
      18,    19,    20,    21,    37,    38,    40,    41,    27,    23,
      23,     3,     9,    24,    26,    23,     3,    27,     9,     5,
      29,    -1,    29,    -1,    -1,    -1,    -1,    -1,    34,    -1,
      35
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,    30,    31,     0,     3,     4,     6,     7,     8,     9,
      24,    26,    32,    33,    34,    40,    42,     9,    22,    22,
       9,    10,    22,    46,    47,    48,     9,    15,    22,    41,
      15,    26,    46,    49,    38,    22,    46,    11,    12,    26,
      13,    14,    43,    46,    46,    50,    51,    25,    33,    34,
      46,    16,    17,    18,    19,    20,    21,    23,    49,    50,
      23,    47,    47,    48,    48,    22,    26,    23,    27,    26,
      46,    46,    46,    46,    46,    46,    35,    37,    23,    23,
       3,    44,    45,    26,    46,    40,    40,    39,     9,    23,
      27,    36,    40,    40,     3,     5,     9,    40
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    29,    30,    31,    31,    32,    32,    32,    33,    33,
      34,    34,    34,    34,    34,    35,    36,    34,    37,    34,
      38,    39,    34,    40,    41,    41,    41,    43,    42,    44,
      44,    45,    45,    46,    46,    46,    47,    47,    47,    48,
      48,    48,    48,    49,    49,    49,    49,    49,    49,    50,
      50,    51,    51
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     1,     0,     2,     1,     1,     1,     3,     5,
       4,     5,     3,     1,     1,     0,     0,     9,     0,     6,
       0,     0,     7,     3,     0,     2,     2,     0,     7,     0,
       1,     2,     4,     3,     3,     1,     3,     3,     1,     1,
       1,     4,     3,     3,     3,     3,     3,     3,     3,     0,
       1,     1,     3
};


enum { YYENOMEM = -2 };

#define yyerrok         (yyerrstatus = 0)
#define yyclearin       (yychar = YYEMPTY)

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab
#define YYNOMEM         goto yyexhaustedlab


#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)                                    \
  do                                                              \
    if (yychar == YYEMPTY)                                        \
      {                                                           \
        yychar = (Token);                                         \
        yylval = (Value);                                         \
        YYPOPSTACK (yylen);                                       \
        yystate = *yyssp;                                         \
        goto yybackup;                                            \
      }                                                           \
    else                                                          \
      {                                                           \
        yyerror (YY_("syntax error: cannot back up")); \
        YYERROR;                                                  \
      }                                                           \
  while (0)

/* Backward compatibility with an undocumented macro.
   Use YYerror or YYUNDEF. */
#define YYERRCODE YYUNDEF


/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)                        \
do {                                            \
  if (yydebug)                                  \
    YYFPRINTF Args;                             \
} while (0)




# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
  if (!yyvaluep)
    return;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/*---------------------------.
| Print this symbol on YYO.  |
`---------------------------*/

static void
yy_symbol_print (FILE *yyo,
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  yy_symbol_value_print (yyo, yykind, yyvaluep);
  YYFPRINTF (yyo, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

static void
yy_stack_print (yy_state_t *yybottom, yy_state_t *yytop)
{
  YYFPRINTF (stderr, "Stack now");
  for (; yybottom <= yytop; yybottom++)
    {
      int yybot = *yybottom;
      YYFPRINTF (stderr, " %d", yybot);
    }
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)                            \
do {                                                            \
  if (yydebug)                                                  \
    yy_stack_print ((Bottom), (Top));                           \
} while (0)


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

static void
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp,
                 int yyrule)
{
  int yylno = yyrline[yyrule];
  int yynrhs = yyr2[yyrule];
  int yyi;
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %d):\n",
             yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      YYFPRINTF (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr,
                       YY_ACCESSING_SYMBOL (+yyssp[yyi + 1 - yynrhs]),
                       &yyvsp[(yyi + 1) - (yynrhs)]);
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, Rule); \
} while (0)

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args) ((void) 0)
# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef YYINITDEPTH
# define YYINITDEPTH 200
#endif

/* YYMAXDEPTH -- maximum size the stacks can grow to (effective only
   if the built-in stack extension method is used).

   Do not make this value too large; the results are undefined if
   YYSTACK_ALLOC_MAXIMUM < YYSTACK_BYTES (YYMAXDEPTH)
   evaluated with infinite-precision integer arithmetic.  */

#ifndef YYMAXDEPTH
# define YYMAXDEPTH 10000
#endif






/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg,
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep)
{
  YY_USE (yyvaluep);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yykind, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/* Lookahead token kind.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;
/* Number of syntax errors so far.  */
int yynerrs;




/*----------.
| yyparse.  |
`----------*/

int
yyparse (void)
{
    yy_state_fast_t yystate = 0;
    /* Number of tokens to shift before error messages enabled.  */
    int yyerrstatus = 0;

    /* Refer to the stacks through separate pointers, to allow yyoverflow
       to reallocate them elsewhere.  */

    /* Their size.  */
    YYPTRDIFF_T yystacksize = YYINITDEPTH;

    /* The state stack: array, bottom, top.  */
    yy_state_t yyssa[YYINITDEPTH];
    yy_state_t *yyss = yyssa;
    yy_state_t *yyssp = yyss;

    /* The semantic value stack: array, bottom, top.  */
    YYSTYPE yyvsa[YYINITDEPTH];
    YYSTYPE *yyvs = yyvsa;
    YYSTYPE *yyvsp = yyvs;

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;



#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */

  goto yysetstate;


/*------------------------------------------------------------.
| yynewstate -- push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;


/*--------------------------------------------------------------------.
| yysetstate -- set current state (the top of the stack) to yystate.  |
`--------------------------------------------------------------------*/
yysetstate:
  YYDPRINTF ((stderr, "Entering state %d\n", yystate));
  YY_ASSERT (0 <= yystate && yystate < YYNSTATES);
  YY_IGNORE_USELESS_CAST_BEGIN
  *yyssp = YY_CAST (yy_state_t, yystate);
  YY_IGNORE_USELESS_CAST_END
  YY_STACK_PRINT (yyss, yyssp);

  if (yyss + yystacksize - 1 <= yyssp)
#if !defined yyoverflow && !defined YYSTACK_RELOCATE
    YYNOMEM;
#else
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYPTRDIFF_T yysize = yyssp - yyss + 1;

# if defined yyoverflow
      {
        /* Give user a chance to reallocate the stack.  Use copies of
           these so that the &'s don't force the real ones into
           memory.  */
        yy_state_t *yyss1 = yyss;
        YYSTYPE *yyvs1 = yyvs;

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
      }
# else /* defined YYSTACK_RELOCATE */
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
        YYNOMEM;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
        yystacksize = YYMAXDEPTH;

      {
        yy_state_t *yyss1 = yyss;
        union yyalloc *yyptr =
          YY_CAST (union yyalloc *,
                   YYSTACK_ALLOC (YY_CAST (YYSIZE_T, YYSTACK_BYTES (yystacksize))));
        if (! yyptr)
          YYNOMEM;
        YYSTACK_RELOCATE (yyss_alloc, yyss);
        YYSTACK_RELOCATE (yyvs_alloc, yyvs);
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;

      YY_IGNORE_USELESS_CAST_BEGIN
      YYDPRINTF ((stderr, "Stack size increased to %ld\n",
                  YY_CAST (long, yystacksize)));
      YY_IGNORE_USELESS_CAST_END

      if (yyss + yystacksize - 1 <= yyssp)
        YYABORT;
    }
#endif /* !defined yyoverflow && !defined YYSTACK_RELOCATE */


  if (yystate == YYFINAL)
    YYACCEPT;

  goto yybackup;


/*-----------.
| yybackup.  |
`-----------*/
yybackup:
  /* Do appropriate processing given the current state.  Read a
     lookahead token if we need one and don't already have one.  */

  /* First try to decide what to do without reference to lookahead token.  */
  yyn = yypact[yystate];
  if (yypact_value_is_default (yyn))
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* YYCHAR is either empty, or end-of-input, or a valid lookahead.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token\n"));
      yychar = yylex ();
    }

  if (yychar <= YYEOF)
    {
      yychar = YYEOF;
      yytoken = YYSYMBOL_YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else if (yychar == YYerror)
    {
      /* The scanner already issued an error message, process directly
         to error recovery.  But do not keep the error token as
         lookahead, it is too special and may lead us to an endless
         loop in error recovery. */
      yychar = YYUNDEF;
      yytoken = YYSYMBOL_YYerror;
      goto yyerrlab1;
    }
  else
    {
      yytoken = YYTRANSLATE (yychar);
      YY_SYMBOL_PRINT ("Next token is", yytoken, &yylval, &yylloc);
    }

  /* If the proper action on seeing token YYTOKEN is to reduce or to
     detect an error, take that action.  */
  yyn += yytoken;
  if (yyn < 0 || YYLAST < yyn || yycheck[yyn] != yytoken)
    goto yydefault;
  yyn = yytable[yyn];
  if (yyn <= 0)
    {
      if (yytable_value_is_error (yyn))
        goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  /* Shift the lookahead token.  */
  YY_SYMBOL_PRINT ("Shifting", yytoken, &yylval, &yylloc);
  yystate = yyn;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END

  /* Discard the shifted token.  */
  yychar = YYEMPTY;
  goto yynewstate;


/*-----------------------------------------------------------.
| yydefault -- do the default action for the current state.  |
`-----------------------------------------------------------*/
yydefault:
  yyn = yydefact[yystate];
  if (yyn == 0)
    goto yyerrlab;
  goto yyreduce;


/*-----------------------------.
| yyreduce -- do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     '$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];


  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
  case 8: /* vardecl: INT ID SEMICOLON  */
#line 379 "parser.y"
      { st_insert((yyvsp[-1].str), 1, 0); }
#line 1494 "parser.tab.c"
    break;

  case 9: /* vardecl: INT ID ASSIGN expr SEMICOLON  */
#line 381 "parser.y"
      { st_insert((yyvsp[-3].str), 1, 0); emit1("MOV", (yyvsp[-3].str), (yyvsp[-1].str)); }
#line 1500 "parser.tab.c"
    break;

  case 10: /* stmt: ID ASSIGN expr SEMICOLON  */
#line 386 "parser.y"
                                    { emit1("MOV", (yyvsp[-3].str), (yyvsp[-1].str)); }
#line 1506 "parser.tab.c"
    break;

  case 11: /* stmt: ID LPAREN opt_arglist RPAREN SEMICOLON  */
#line 388 "parser.y"
      { emit_call_stmt((yyvsp[-4].str), (yyvsp[-2].ival)); }
#line 1512 "parser.tab.c"
    break;

  case 12: /* stmt: RETURN expr SEMICOLON  */
#line 390 "parser.y"
      { emit1("MOV", "R0", (yyvsp[-1].str)); emit_raw("RET"); }
#line 1518 "parser.tab.c"
    break;

  case 15: /* $@1: %empty  */
#line 395 "parser.y"
      {
        ifElseStack[ifTop] = newlbl();
        ifEndStack [ifTop] = newlbl();
        emit_ifz((yyvsp[-1].str), ifElseStack[ifTop]);    /* if false -> else */
      }
#line 1528 "parser.tab.c"
    break;

  case 16: /* $@2: %empty  */
#line 401 "parser.y"
      {
        emit_goto(ifEndStack[ifTop]);        /* jump over else */
        emit_label(ifElseStack[ifTop]);      /* else label */
      }
#line 1537 "parser.tab.c"
    break;

  case 17: /* stmt: IF LPAREN bexpr RPAREN $@1 block $@2 ELSE block  */
#line 406 "parser.y"
      {
        emit_label(ifEndStack[ifTop]);       /* end label */
        ifTop++;
      }
#line 1546 "parser.tab.c"
    break;

  case 18: /* $@3: %empty  */
#line 412 "parser.y"
      {
        ifElseStack[ifTop] = newlbl();
        ifEndStack [ifTop] = newlbl();
        emit_ifz((yyvsp[-1].str), ifElseStack[ifTop]);    /* if false -> skip then */
      }
#line 1556 "parser.tab.c"
    break;

  case 19: /* stmt: IF LPAREN bexpr RPAREN $@3 block  */
#line 418 "parser.y"
      {
        emit_goto(ifEndStack[ifTop]);        /* end of then */
        emit_label(ifElseStack[ifTop]);      /* empty else */
        emit_label(ifEndStack[ifTop]);       /* end */
        ifTop++;
      }
#line 1567 "parser.tab.c"
    break;

  case 20: /* $@4: %empty  */
#line 426 "parser.y"
      {
        whileBegStack[whileTop] = newlbl();
        whileEndStack[whileTop] = newlbl();
        emit_label(whileBegStack[whileTop]);     /* loop begin BEFORE bexpr */
      }
#line 1577 "parser.tab.c"
    break;

  case 21: /* $@5: %empty  */
#line 432 "parser.y"
      {
        emit_ifz((yyvsp[-1].str), whileEndStack[whileTop]);   /* exit if condition false */
      }
#line 1585 "parser.tab.c"
    break;

  case 22: /* stmt: WHILE LPAREN $@4 bexpr RPAREN $@5 block  */
#line 436 "parser.y"
      {
        emit_goto(whileBegStack[whileTop]);      /* back to begin */
        emit_label(whileEndStack[whileTop]);     /* loop end */
        whileTop++;
      }
#line 1595 "parser.tab.c"
    break;

  case 27: /* $@6: %empty  */
#line 456 "parser.y"
      { st_insert((yyvsp[0].str), 0, 0); emit_label((yyvsp[0].str)); }
#line 1601 "parser.tab.c"
    break;

  case 31: /* fparams: INT ID  */
#line 467 "parser.y"
                            { st_insert((yyvsp[0].str), 1, 0); }
#line 1607 "parser.tab.c"
    break;

  case 32: /* fparams: fparams COMMA INT ID  */
#line 468 "parser.y"
                            { st_insert((yyvsp[0].str), 1, 0); }
#line 1613 "parser.tab.c"
    break;

  case 33: /* expr: expr PLUS term  */
#line 474 "parser.y"
      { char* t=newtmp(); emit3("ADD", t, (yyvsp[-2].str), (yyvsp[0].str)); (yyval.str)=t; }
#line 1619 "parser.tab.c"
    break;

  case 34: /* expr: expr MINUS term  */
#line 476 "parser.y"
      { char* t=newtmp(); emit3("SUB", t, (yyvsp[-2].str), (yyvsp[0].str)); (yyval.str)=t; }
#line 1625 "parser.tab.c"
    break;

  case 36: /* term: term MUL factor  */
#line 482 "parser.y"
      { char* t=newtmp(); emit3("MUL", t, (yyvsp[-2].str), (yyvsp[0].str)); (yyval.str)=t; }
#line 1631 "parser.tab.c"
    break;

  case 37: /* term: term DIV factor  */
#line 484 "parser.y"
      { char* t=newtmp(); emit3("DIV", t, (yyvsp[-2].str), (yyvsp[0].str)); (yyval.str)=t; }
#line 1637 "parser.tab.c"
    break;

  case 39: /* factor: NUM  */
#line 490 "parser.y"
      { char buf[64]; sprintf(buf, "%d", (yyvsp[0].ival)); (yyval.str)=strdup(buf); }
#line 1643 "parser.tab.c"
    break;

  case 40: /* factor: ID  */
#line 492 "parser.y"
      { (yyval.str)=(yyvsp[0].str); }
#line 1649 "parser.tab.c"
    break;

  case 41: /* factor: ID LPAREN opt_arglist RPAREN  */
#line 494 "parser.y"
      { char* t=newtmp(); emit_callr(t, (yyvsp[-3].str), (yyvsp[-1].ival)); (yyval.str)=t; }
#line 1655 "parser.tab.c"
    break;

  case 42: /* factor: LPAREN expr RPAREN  */
#line 496 "parser.y"
      { (yyval.str)=(yyvsp[-1].str); }
#line 1661 "parser.tab.c"
    break;

  case 43: /* bexpr: expr LT expr  */
#line 501 "parser.y"
                  { char* t=newtmp(); emit3("LT", t, (yyvsp[-2].str), (yyvsp[0].str)); (yyval.str)=t; }
#line 1667 "parser.tab.c"
    break;

  case 44: /* bexpr: expr GT expr  */
#line 502 "parser.y"
                  { char* t=newtmp(); emit3("GT", t, (yyvsp[-2].str), (yyvsp[0].str)); (yyval.str)=t; }
#line 1673 "parser.tab.c"
    break;

  case 45: /* bexpr: expr LE expr  */
#line 503 "parser.y"
                  { char* t=newtmp(); emit3("LE", t, (yyvsp[-2].str), (yyvsp[0].str)); (yyval.str)=t; }
#line 1679 "parser.tab.c"
    break;

  case 46: /* bexpr: expr GE expr  */
#line 504 "parser.y"
                  { char* t=newtmp(); emit3("GE", t, (yyvsp[-2].str), (yyvsp[0].str)); (yyval.str)=t; }
#line 1685 "parser.tab.c"
    break;

  case 47: /* bexpr: expr EQ expr  */
#line 505 "parser.y"
                  { char* t=newtmp(); emit3("EQ", t, (yyvsp[-2].str), (yyvsp[0].str)); (yyval.str)=t; }
#line 1691 "parser.tab.c"
    break;

  case 48: /* bexpr: expr NE expr  */
#line 506 "parser.y"
                  { char* t=newtmp(); emit3("NE", t, (yyvsp[-2].str), (yyvsp[0].str)); (yyval.str)=t; }
#line 1697 "parser.tab.c"
    break;

  case 49: /* opt_arglist: %empty  */
#line 511 "parser.y"
                    { (yyval.ival) = 0; }
#line 1703 "parser.tab.c"
    break;

  case 50: /* opt_arglist: arglist  */
#line 512 "parser.y"
                    { (yyval.ival) = (yyvsp[0].ival); }
#line 1709 "parser.tab.c"
    break;

  case 51: /* arglist: expr  */
#line 516 "parser.y"
                    { emit_param((yyvsp[0].str)); (yyval.ival) = 1; }
#line 1715 "parser.tab.c"
    break;

  case 52: /* arglist: arglist COMMA expr  */
#line 518 "parser.y"
      { emit_param((yyvsp[0].str)); (yyval.ival) = (yyvsp[-2].ival) + 1; }
#line 1721 "parser.tab.c"
    break;


#line 1725 "parser.tab.c"

      default: break;
    }
  /* User semantic actions sometimes alter yychar, and that requires
     that yytoken be updated with the new translation.  We take the
     approach of translating immediately before every use of yytoken.
     One alternative is translating here after every semantic action,
     but that translation would be missed if the semantic action invokes
     YYABORT, YYACCEPT, or YYERROR immediately after altering yychar or
     if it invokes YYBACKUP.  In the case of YYABORT or YYACCEPT, an
     incorrect destructor might then be invoked immediately.  In the
     case of YYERROR or YYBACKUP, subsequent parser actions might lead
     to an incorrect destructor call or verbose syntax error message
     before the lookahead is translated.  */
  YY_SYMBOL_PRINT ("-> $$ =", YY_CAST (yysymbol_kind_t, yyr1[yyn]), &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;

  *++yyvsp = yyval;

  /* Now 'shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */
  {
    const int yylhs = yyr1[yyn] - YYNTOKENS;
    const int yyi = yypgoto[yylhs] + *yyssp;
    yystate = (0 <= yyi && yyi <= YYLAST && yycheck[yyi] == *yyssp
               ? yytable[yyi]
               : yydefgoto[yylhs]);
  }

  goto yynewstate;


/*--------------------------------------.
| yyerrlab -- here on detecting error.  |
`--------------------------------------*/
yyerrlab:
  /* Make sure we have latest lookahead translation.  See comments at
     user semantic actions for why this is necessary.  */
  yytoken = yychar == YYEMPTY ? YYSYMBOL_YYEMPTY : YYTRANSLATE (yychar);
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
      yyerror (YY_("syntax error"));
    }

  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse lookahead token after an
         error, discard it.  */

      if (yychar <= YYEOF)
        {
          /* Return failure if at end of input.  */
          if (yychar == YYEOF)
            YYABORT;
        }
      else
        {
          yydestruct ("Error: discarding",
                      yytoken, &yylval);
          yychar = YYEMPTY;
        }
    }

  /* Else will try to reuse lookahead token after shifting the error
     token.  */
  goto yyerrlab1;


/*---------------------------------------------------.
| yyerrorlab -- error raised explicitly by YYERROR.  |
`---------------------------------------------------*/
yyerrorlab:
  /* Pacify compilers when the user code never invokes YYERROR and the
     label yyerrorlab therefore never appears in user code.  */
  if (0)
    YYERROR;
  ++yynerrs;

  /* Do not reclaim the symbols of the rule whose action triggered
     this YYERROR.  */
  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);
  yystate = *yyssp;
  goto yyerrlab1;


/*-------------------------------------------------------------.
| yyerrlab1 -- common code for both syntax error and YYERROR.  |
`-------------------------------------------------------------*/
yyerrlab1:
  yyerrstatus = 3;      /* Each real token shifted decrements this.  */

  /* Pop stack until we find a state that shifts the error token.  */
  for (;;)
    {
      yyn = yypact[yystate];
      if (!yypact_value_is_default (yyn))
        {
          yyn += YYSYMBOL_YYerror;
          if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYSYMBOL_YYerror)
            {
              yyn = yytable[yyn];
              if (0 < yyn)
                break;
            }
        }

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
        YYABORT;


      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END


  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", YY_ACCESSING_SYMBOL (yyn), yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturnlab;


/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturnlab;


/*-----------------------------------------------------------.
| yyexhaustedlab -- YYNOMEM (memory exhaustion) comes here.  |
`-----------------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  goto yyreturnlab;


/*----------------------------------------------------------.
| yyreturnlab -- parsing is finished, clean up and return.  |
`----------------------------------------------------------*/
yyreturnlab:
  if (yychar != YYEMPTY)
    {
      /* Make sure we have latest lookahead translation.  See comments at
         user semantic actions for why this is necessary.  */
      yytoken = YYTRANSLATE (yychar);
      yydestruct ("Cleanup: discarding lookahead",
                  yytoken, &yylval);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif

  return yyresult;
}

#line 521 "parser.y"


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

