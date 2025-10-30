CC=gcc
LEX=flex
YACC=bison
CFLAGS=-O2 -Wall
LDFLAGS=-lfl

all: minic

lex.yy.c: lexical.l parser.tab.h
	$(LEX) lexical.l

parser.tab.c parser.tab.h: parser.y
	$(YACC) -d -v parser.y

minic: lex.yy.c parser.tab.c
	$(CC) $(CFLAGS) -o minic lex.yy.c parser.tab.c $(LDFLAGS)

clean:
	rm -f minic lex.yy.c parser.tab.c parser.tab.h parser.output

