#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <locale.h>
#include <ctype.h>
#include <math.h>
#include "Header.h"


void EnsureExtension(char* filename, const char* ext)
{
    const char* dot = strrchr(filename, '.');

    if (!dot || strcmp(dot, ext) != 0)
    {
        strcat_s(filename, 64, ext);
    }
}

void clear() {
    if (TokenTable) { delete[] TokenTable; TokenTable = NULL; }
    if (Iden_table) { delete[] Iden_table; Iden_table = NULL; }
    idenTable_pos = 0;
    if (errorFile) { fclose(errorFile); errorFile = NULL; }
    if (tokenFile) { fclose(tokenFile); tokenFile = NULL; }
    if (root) { destroyTree(root); root = NULL; }
}

/* ---------- Глобальні змінні ---------- */

FILE* errorFile = NULL;
FILE* tokenFile = NULL;
Iden* Iden_table = NULL;
Token* TokenTable = NULL;
ASTNode* root = NULL;

unsigned int errorCount = 0;

/* ---------- Меню ---------- */

void PrintMenu()
{
    printf("\n==============================\n");
    printf("     Translator menu (.p17)\n");
    printf("==============================\n");

    printf("1  - DEBUG:   Test1.p17 (analysis)\n");
    printf("2  - DEBUG:   Test2.p17 (analysis)\n");
    printf("3  - DEBUG:   Test3.p17 (analysis)\n");
    printf("4  - DEBUG:   Custom file (analysis)\n");

    printf("------------------------------\n");

    printf("5  - RELEASE: Test1.p17 (generate)\n");
    printf("6  - RELEASE: Test2.p17 (generate)\n");
    printf("7  - RELEASE: Test3.p17 (generate)\n");
    printf("8  - RELEASE: Custom file (generate)\n");

    printf("0  - Exit\n");
    printf("==============================\n");
    printf("Your choice: ");
}

/* ---------- main ---------- */

int main()
{

    while (1) {
        setlocale(LC_ALL, "");
        bool isDebug = false;
        char InputFile[64] = { 0 };
        char OutputFile[64] = { 0 };
        char ExeFile[64] = { 0 };
        char command[256];

        FILE* InFile = NULL;
        FILE* out = NULL;
        int choice;
        /* ---------- Меню ---------- */
        PrintMenu();
        scanf("%d", &choice);

        if (choice == 0)
            return 0;

        switch (choice)
        {
        case 1:
            strcpy_s(InputFile, sizeof(InputFile), "Test1.p17");
            isDebug = true;
            break;

        case 2:
            strcpy_s(InputFile, sizeof(InputFile), "Test2.p17");
            isDebug = true;
            break;

        case 3:
            strcpy_s(InputFile, sizeof(InputFile), "Test3.p17");
            isDebug = true;
            break;

        case 4:
            printf("Enter file name: ");
            scanf("%63s", InputFile);
            EnsureExtension(InputFile, ".p17");
            isDebug = true;
            break;

        case 5:
            strcpy_s(InputFile, sizeof(InputFile), "Test1.p17");
            isDebug = false;
            break;

        case 6:
            strcpy_s(InputFile, sizeof(InputFile), "Test2.p17");
            isDebug = false;
            break;

        case 7:
            strcpy_s(InputFile, sizeof(InputFile), "Test3.p17");
            isDebug = false;
            break;

        case 8:
            printf("Enter file name: ");
            scanf("%63s", InputFile);
            EnsureExtension(InputFile, ".p17");
            isDebug = false;
            break;

        default:
            printf("Invalid choice\n");
            return 1;
        }
        errorFile = fopen("errors.txt", "w");

        if (!errorFile) {
            printf("Cannot open errors file\n");
            clear();
            return 1;
        }
        if (fopen_s(&InFile, InputFile, "rt") != 0){
            printf("Cannot open input file: %s\n", InputFile);
            clear();
            return 1;
        }

        TokenTable = new Token[MAX_TOKENS];
        Iden_table = new Iden[20];

        /* ---------- Лексичний аналіз ---------- */

        unsigned int TokensNum = GetTokens(InFile, TokenTable);
        fclose(InFile);

        printf("\nLexical analysis completed\n");
        if (isDebug)
        {
            errorFile = fopen("errors.txt", "w");
            tokenFile = fopen("tokens.txt", "w");

            if (!tokenFile){
                printf("Cannot open service files\n");
                clear();
                return 1;
            }

            PrintTokens(TokenTable, TokensNum);
            PrintLiterals(TokenTable, TokensNum);
            PrintIdentifiers(TokenTable, TokensNum);
        }

        /* ---------- Синтаксис + семантика ---------- */

        if (!parser(root))
        {
            printf("\nParsing failed\n");
            clear();
            return 1;
        }

        if (isDebug)
        {
            printf("\nAnalysis completed successfully\n");

            // ---------- Опція повернення в меню ----------
            printf("\n[1] Return to menu | [0] Exit: ");
            int menuChoice;
            if (scanf("%d", &menuChoice) != 1) {
                menuChoice = 0;
            }

            if (menuChoice == 0) {
                clear();
                return 0;
            }
            else {
                system("cls");
                clear();
                continue;
            }
                 
        }

        /* ---------- Генерація C-коду ---------- */

        strcpy_s(OutputFile, sizeof(OutputFile), InputFile);
        char* dot = strrchr(OutputFile, '.');
        if (dot)
            strcpy_s(dot, 3, ".c");

        out = fopen(OutputFile, "w");
        if (!out)
        {
            printf("Cannot create output file\n");
            clear();
            return 1;
        }

        generateCodefromAST(root, out);
        fclose(out);

        printf("\nC code generated: %s\n", OutputFile);

        /* ---------- Запуск (опційно) ---------- */

        char runChoice;
        printf("\nRun generated program? (y/n): ");
        scanf(" %c", &runChoice);

        if (runChoice == 'y' || runChoice == 'Y')
        {
            strcpy_s(ExeFile, sizeof(ExeFile), OutputFile);
            char* dotExe = strrchr(ExeFile, '.');
            if (dotExe)
                strcpy_s(dotExe, 5, ".exe");

            sprintf_s(command, sizeof(command),
                "gcc %s -o %s", OutputFile, ExeFile);

            if (system(command) == 0)
            {
                printf("\n--- Program output ---\n");
                system(ExeFile);
                printf("\n--- Program finished ---\n");
            }
            else
            {
                printf("\nCompilation error\n");
            }
        }
        

        printf("\n[1] Return to menu | [0] Exit: ");
        int menuChoice;
        if (scanf("%d", &menuChoice) != 1) break; // або очистити буфер
        if (menuChoice == 0) break;
        system("cls");

        /* ---------- Очищення ---------- */

        clear();
    }
    return 0;
}
