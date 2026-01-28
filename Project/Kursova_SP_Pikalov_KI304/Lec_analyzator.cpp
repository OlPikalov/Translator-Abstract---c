#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "Header.h"
#include<math.h>
#include <locale.h>

extern FILE* tokenFile;


unsigned int NumErrors = 0;
int ErrorLines[100];
unsigned int NumberOfTokens;
int idenID = 1;
const char* TokenTypeNames[] = {
	"ZAGLUSHKA",       // 0
	"ACTION_NAME",     // 1
	"VARIABLE",        // 2
	"START",           // 3
	"STOP",            // 4
	"GET",             // 5
	"PUT",             // 6
	"IF",              // 7
	"ELSE",            // 8
	"WHILE",           // 9
	"INT_16T",         // 10
	"REAL32",          // 11
	"Identifier",      // 12
	"NUMBER",          // 13
	"ASSIGN",          // 14
	"ADD",             // 15
	"SUB",             // 16
	"MUL",             // 17
	"DIV",             // 18
	"MOD",             // 19
	"EQUAL",           // 20
	"NOTEQUAL",        // 21
	"LE",              // 22
	"GE",              // 23
	"NOT",             // 24
	"AND",             // 25
	"OR",              // 26
	"LBraket",         // 27  
	"RBraket",         // 28  
	"LSQUAREBRAKET",   // 29  
	"RSQUAREBRAKET",   // 30
	"LCURLYBRACKET",   // 31
	"RCURLYBRACKET",    // 32  
	"Semicolon",       // 33
	"Comma",           // 34  
	"String",           // 35  
	"Unknown"          // 36
};

std::map<TypeOfTokens, int> kode
{

	{ ACTION_NAME,     101 },
	{ VARIABLE,        102 },
	{ START,           103 },
	{ STOP,            104 },
	{ GET,             105 },
	{ PUT,             106 },
	{ IF,              107 },
	{ ELSE,            108 },
	{ WHILE,           109 },


	{ INT_16T,         201 },
	{ REAL32,          202 },
	{ String,          203 },

	{ Identifier,      301 },


	{ NUMBER,          401 },


	{ ASSIGN,          501 },   // '='

	{ ADD,             601 },
	{ SUB,             602 },
	{ MUL,             603 },
	{ DIV,             604 },
	{ MOD,             605 },


	{ EQUAL,           706 },   // ==
	{ NOTEQUAL,        707 },   // !=
	{ LE,              708 },   // ? (LE)
	{ GE,              709 },   // ? (GE)


	{ NOT,             801 },
	{ AND,             802 },
	{ OR,              803 },


	{ LBraket,         901 },   // '('
	{ RBraket,         902 },   // ')'
	{ LSQUAREBRAKET,   903 },   // '['
	{ RSQUAREBRAKET,   904 },   // ']'
	{ LCURLYBRACKET,   905 },   // '{'
	{ RCURLYBRACKET,   906 },   // '}' 
	{ Semicolon,       907 },   // ';'
	{ Comma,           908 },   // ','

	{ Unknown,         1000}
};


unsigned int GetTokens(FILE* F, Token TokenTable[])
{
	States state = STARTS;
	Token TempToken;

	NumberOfTokens = 0;
	char ch, buf[256];
	int line = 1;

	ch = getc(F);

	while (1)
	{
		switch (state)
		{
		case STARTS:
		{
			if (ch == EOF) {
				state = END;
			}
			else if (ch >= 'A' && ch <= 'Z') {
				state = KEY;
			}
			else if (ch >= '0' && ch <= '9') {
				state = NUMB;
			}
			else if (ch == ' ' || ch == '\t' || ch == '\n') {
				state = SEPARATOS;
			}
			else if (ch == '=') {
				state = COMP;
			}
			else if (ch == '!') {
				state = NOTE;
			}
			else if (ch == '/') {
				state = COMM;
			}
			else if (ch == '"') {
				state = STRING;
			}
			else {
				state = ANOTHER;
			}
			break;
		}


		case Finish:
		{
			if (NumberOfTokens < MAX_TOKENS)
			{
				TokenTable[NumberOfTokens++] = TempToken;
				if (ch != EOF)
					state = STARTS;
				else
					state = END;
			}
			else
			{
				printf("\n\t\t\ttoo many tokens !!!\n");
				return NumberOfTokens - 1;
			}
			break;
		}

		case END:
		{
			return NumberOfTokens;
		}


		case KEY:
		{
			buf[0] = ch;
			int j = 1;
			ch = getc(F);
			while (((ch <= 'Z' && ch >= 'A') || (ch <= '9' && ch >= '0') || ch == '_') && j < 15)
			{
				buf[j++] = ch;
				ch = getc(F);
			}
			if (ch <= 'z' && ch >= 'a') {
				ch = getc(F);
				while (ch != ' ' && ch != '\n' && ch != EOF) {
					ch = getc(F);
				}
				state = ERR;
				break;
			}
			buf[j] = '\0';
			TypeOfTokens temp_type = Unknown;
			for (size_t i = 0; i < sizeof(keywords) / sizeof(keywords[0]); ++i) {
				if (!strcmp(buf, keywords[i].name)) {
					temp_type = keywords[i].type;
					break;
				}
			}


			if (temp_type == Unknown) {
				if (strlen(buf) < 6) {
					temp_type = Identifier;
					bool unique = true;
					for (int i = 0; i < NumberOfTokens; i++) {
						if (TokenTable[i].type != Identifier)continue;
						if (!strcmp(TokenTable[i].name, buf)) {
							TempToken.id = TokenTable[i].id;
							unique = false;
						}
					}
					if (unique) TempToken.id = idenID++;
				}
				else {
					
					state = ERR;
					break;
				}
			}

			strcpy_s(TempToken.name, buf);
			TempToken.type = temp_type;
			TempToken.value = 0;
			TempToken.line = line;
			state = Finish;
			break;
		}

		case NUMB:
		{
			int j = 0;
			bool hasDot = false;
			float result = 0.0;
			float fracDiv = 10.0;


			while (((ch >= '0' && ch <= '9') || (ch == '.' && !hasDot)) && j < 15)
			{
				if (ch == '.') {
					hasDot = true;
					buf[j++] = ch;
					ch = getc(F);
					continue;
				}
				if (!hasDot)
					result = result * 10 + (ch - '0');
				else {
					result += (ch - '0') / fracDiv;
					fracDiv *= 10.0f; 
				}
				buf[j++] = ch;
				ch = getc(F);
			}

			buf[j] = '\0';

			strcpy_s(TempToken.name, buf);
			TempToken.type = NUMBER;
			TempToken.line = line;
			TempToken.value = result;

			state = Finish;
			break;
		}


	
		case COMP:
		{
			ch = getc(F);
			if (ch == '=') {
				ch = getc(F);
				if (ch == ' ') {
					strcpy_s(TempToken.name, "==");
					TempToken.type = EQUAL;
					TempToken.value = 0;
					TempToken.id = 0;
					TempToken.line = line;
					state = Finish;
				}
				else {
					ch = getc(F);
					while (ch != ' ' && ch != '\n' && ch != EOF) {
						ch = getc(F);
					}
					state = ERR;
					break;
				}

			}
			else if (ch == ' ' || ch == '\n') {
				strcpy_s(TempToken.name, "=");
				TempToken.type = ASSIGN;
				TempToken.value = 0;
				TempToken.id = 0;
				TempToken.line = line;
				state = Finish;
			}
			else {
				state = ERR;
				break;
			}
			break;
		}

		case NOTE:
		{
			ch = getc(F);
			if (ch == '=') {
				ch = getc(F);
				if (ch == ' ') {
					strcpy_s(TempToken.name, "!=");
					TempToken.type = NOTEQUAL;
					TempToken.value = 0;
					TempToken.id = 0;
					TempToken.line = line;
					state = Finish;
				}
				else {
					ch = getc(F);
					while (ch != ' ' && ch != '\n' && ch != EOF) {
						ch = getc(F);
					}
					state = ERR;
					break;
				}
			}
			else {
				state = ERR;
				break;
			}
			break;
		}
		
		case SEPARATOS:
		{
			if (ch == '\n')
				line++;
			ch = getc(F);
			state = STARTS;
			break;
		}

		case COMM:
		{
			ch = getc(F);
			if (ch == '*') {
				while (1) {
					ch = getc(F);

					if (ch == EOF) {       
						state = END;
						break;
					}
					if (ch == '\n')     
						line++;

					if (ch == '*') {
						ch = getc(F);
						if (ch == EOF) {
							state = END;
							break;
						}
						if (ch == '/') {
							ch = getc(F);
							state = STARTS;
							break;
						}

					}
				}
			}
			else {
				
				state = ERR;
			}
			break;
		}

		case STRING:
		{
			int j = 0;
			ch = getc(F);
			while (ch != EOF && ch != '"' && j < sizeof(buf) - 1) {
				buf[j++] = ch;
				ch = getc(F);
			}
			buf[j] = '\0';

			if (ch == EOF) {
				state = ERR;
			}
			else {

				ch = getc(F);
				strcpy_s(TempToken.name, buf);
				TempToken.type = String;
				TempToken.value = 0;
				TempToken.id = 0;
				TempToken.line = line;
				state = Finish;
			}
			break;
		}

		case ERR:
		{
			ErrorLines[NumErrors] = line;
			NumErrors++;
			strcpy_s(TempToken.name, sizeof(TempToken.name), "???");
			TempToken.type = Unknown;
			TempToken.value = 0;
			TempToken.id = 0;
			TempToken.line = line;
			state = Finish;
			break;
		}

		case ANOTHER:
		{
			switch (ch)
			{
			case '(':
			{
				strcpy_s(TempToken.name, "(");
				TempToken.type = LBraket;
				TempToken.value = 0;
				TempToken.id = 0;
				TempToken.line = line;
				ch = getc(F);
				state = Finish;
				break;
			}
			case ')':
			{
				strcpy_s(TempToken.name, ")");
				TempToken.type = RBraket;
				TempToken.value = 0;
				TempToken.id = 0;
				TempToken.line = line;
				ch = getc(F);
				state = Finish;
				break;
			}
			case '[':
			{
				strcpy_s(TempToken.name, "[");
				TempToken.type = LSQUAREBRAKET;
				TempToken.value = 0;
				TempToken.id = 0;
				TempToken.line = line;
				ch = getc(F);
				state = Finish;
				break;
			}
			case ']':
			{
				strcpy_s(TempToken.name, "]");
				TempToken.type = RSQUAREBRAKET;
				TempToken.value = 0;
				TempToken.id = 0;
				TempToken.line = line;
				ch = getc(F);
				state = Finish;
				break;
			}
			case ';':
			{
				strcpy_s(TempToken.name, ";");
				TempToken.type = Semicolon;
				TempToken.value = 0;
				TempToken.id = 0;
				TempToken.line = line;
				ch = getc(F);
				state = Finish;
				break;
			}
			case ',':
			{
				strcpy_s(TempToken.name, ",");
				TempToken.type = Comma;
				TempToken.value = 0;
				TempToken.id = 0;
				TempToken.line = line;
				ch = getc(F);
				state = Finish;
				break;
			}
			case '{':
			{
				strcpy_s(TempToken.name, "{");
				TempToken.type = LCURLYBRACKET;
				TempToken.value = 0;
				TempToken.id = 0;
				TempToken.line = line;
				ch = getc(F);
				state = Finish;
				break;
			}
			case '}':
			{
				strcpy_s(TempToken.name, "}");
				TempToken.type = RCURLYBRACKET;
				TempToken.value = 0;
				TempToken.id = 0;
				TempToken.line = line;
				ch = getc(F);
				state = Finish;
				break;
			}
			default:
			{
				TempToken.name[0] = ch;
				TempToken.name[1] = '\0';
				TempToken.type = Unknown;
				TempToken.value = 0;
				TempToken.id = 0;
				TempToken.line = line;
				ch = getc(F);
				state = ERR;
				break;
			}
			}
		}
		}
	}
}

void PrintTokens(Token TokenTable[], unsigned int TokensNum) {
	if (!tokenFile) return;
	fprintf(tokenFile, "\n\n------------------------------------------------------------------------------------\n");
	fprintf(tokenFile, "|                              TOKEN TABLE                                         |\n");
	fprintf(tokenFile, "------------------------------------------------------------------------------------\n");
	fprintf(tokenFile, "| line number |      token       |   value    | token code | type of token| Number |\n");
	fprintf(tokenFile, "------------------------------------------------------------------------------------");

	for (unsigned int i = 0; i < TokensNum; i++)
	{
		const char* type_str = TokenTypeNames[TokenTable[i].type];
		char val[16];

		if (TokenTable[i].type == Identifier)
		{
			snprintf(val, sizeof(val), "@%d", TokenTable[i].id);
		}
		else if (TokenTable[i].type == NUMBER)
		{
			snprintf(val, sizeof(val), "%.3f", TokenTable[i].value);
		}
		else
		{
			strcpy_s(val, sizeof(val), "0");
		}

		int lex_code = kode[TokenTable[i].type];
		fprintf(tokenFile, "\n|%12d |%16s |%11s |%11d | %-13s | %-6d |",
			TokenTable[i].line,     
			TokenTable[i].name,      
			val,    
			lex_code,     
			type_str,       
			i 
		);

		fprintf(tokenFile, "\n------------------------------------------------------------------------------------");
	}
}


void PrintLiterals(Token TokenTable[], unsigned int TokensNum) {
	if (!tokenFile) return;
	fprintf(tokenFile, "\n\n-----------------------------------------\n");
	fprintf(tokenFile, "|            LITERAL TABLE              |\n");
	fprintf(tokenFile, "-----------------------------------------\n");
	fprintf(tokenFile, "| line number |      literal value      |\n");
	fprintf(tokenFile, "-----------------------------------------");

	for (unsigned int i = 0; i < TokensNum; i++)
	{
		if (TokenTable[i].type != String)
			continue;
		if (tokenFile) {
			fprintf(tokenFile, "\n|%12d |%19s      |",
				TokenTable[i].line,   
				TokenTable[i].name);
		}
		fprintf(tokenFile, "\n-----------------------------------------");
	}
}

void PrintIdentifiers(Token TokenTable[], unsigned int TokensNum) {
	if (!tokenFile) return;
	fprintf(tokenFile, "\n\n-----------------------------------------------\n");
	fprintf(tokenFile, "|          IDENTIFIER TABLE                    |\n");
	fprintf(tokenFile, "------------------------------------------------\n");
	fprintf(tokenFile, "| line number |      identifier name    |  id  |\n");
	fprintf(tokenFile, "------------------------------------------------");

	char(*seen)[6] = new char[TokensNum][6];
	int seenCount = 0;
	int id = 1;

	for (unsigned int i = 0; i < TokensNum; i++)
	{
		if (TokenTable[i].type != Identifier)
			continue;

		bool alreadySeen = false;
		for (int j = 0; j < seenCount; j++)
		{
			if (strcmp(seen[j], TokenTable[i].name) == 0)
			{
				alreadySeen = true;
				break;
			}
		}

		if (alreadySeen)
			continue; 


		strcpy_s(seen[seenCount], TokenTable[i].name);
		seenCount++;


		char idbuf[16];
		sprintf(idbuf, "@%d", id);

		fprintf(tokenFile, "\n|%12d |%15s          |%4s  |",
			TokenTable[i].line,
			TokenTable[i].name,
			idbuf);

		id++;
		fprintf(tokenFile, "\n------------------------------------------------");
	}
	delete[] seen;
}
