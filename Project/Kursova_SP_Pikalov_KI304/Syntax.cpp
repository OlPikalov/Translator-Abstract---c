#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "Header.h"
#include <locale.h>

int pos = 0;
char lastOperation[6];
int idenTable_pos = 0;

void PrintIdentifiers(Iden table[]) {
    if (!tokenFile) return;
    fprintf(tokenFile,"\n\n--------------------------------------------------------------\n");
    fprintf(tokenFile, "|              IDENTIFIER TABLE AFTER SYNTAX ANALYSIS        |\n");
    fprintf(tokenFile, "--------------------------------------------------------------\n");
    fprintf(tokenFile, "| line number |    identifier name  |  id  |  Type     | Size|\n");
    fprintf(tokenFile, "---------------------------------------------------------------");

    for (unsigned int i = 0; i < 20; i++)
    {
        if (i >= idenTable_pos) break;
        const char* type = (table[i].type == INT_16T) ? "INT_16T" : "REAL32";
        if (tokenFile) {
            fprintf(tokenFile, "\n|%12d |%15s       |%4s  |%8s  |%4d |",
                table[i].line,
                table[i].iden,
                table[i].id,
                type,
                table[i].arraySize);
            fflush(tokenFile);
        }

        fprintf(tokenFile, "\n--------------------------------------------------------------");
    }
}

bool isInteger(float x) {
    return floorf(x) == x;  // або ceilf(x) == x
}

ASTNode* createNode(TypeOfNodes type, const char* name,
    ASTNode* left, ASTNode* right, ASTNode* child)
{
    ASTNode* node = (ASTNode*)malloc(sizeof(ASTNode));
    if (!node) return NULL;

    node->nodetype = type;
    strncpy(node->name, name ? name : "", sizeof(node->name) - 1);
    node->name[sizeof(node->name) - 1] = '\0';
    node->left = left;
    node->right = right;
    node->child = child;
    return node;
}

void destroyTree(ASTNode* root)
{
    if (!root) return;
    destroyTree(root->left);
    destroyTree(root->right);
    destroyTree(root->child);
    free(root);
}

void PrintASTToFile(ASTNode* node, int level, FILE* out)
{
    if (!node) return;

    for (int i = 0; i < level; i++)
        fprintf(out, "|    ");

    fprintf(out, "|-- %s\n", node->name);
    PrintASTToFile(node->left, level + 1, out); // child
    switch (node->nodetype)
    {
    case then_node:
        PrintASTToFile(node->child, level, out); // right operand also child
        break;
    default:
        PrintASTToFile(node->child, level+1, out); // right operand also child
        break;
    } 
    PrintASTToFile(node->right, level, out);
}


//static ASTNode* makeStatementNode(ASTNode* inner)
//{
//    if (!inner) return NULL;
//    return createNode(statement_node, "", inner, NULL);
//}



ASTNode* program(void);
ASTNode* variable_declaration(void);
ASTNode* variable_list(void);
ASTNode* program_body(void);
ASTNode* statement(void);
ASTNode* assignment(void);
ASTNode* arithmetic_expression(void);
ASTNode* term(void);
ASTNode* factor(void);
ASTNode* input(void);
ASTNode* output(void);
ASTNode* conditional(TypeOfTokens token);
ASTNode* logical_expression(void);
ASTNode* and_expression(void);
ASTNode* comparison(void);
ASTNode* compound_statement(void);
bool match(TypeOfTokens expectedType);
void SkipToSync(void);
void ReportError(const char* msg);
void ActionName(void);
int find();


// Проста реєстрація помилки
void ReportError(const char* msg,int kase) {
    if (TokenTable[pos].type == STOP) return;

    const char* errorType = NULL;

    switch (kase) {
    case 1:
        errorType = "Syntax error";
        break;

    case 2:
        errorType = "Semantic error";
        break;

    default:
        errorType = "Error";
        break;
    }

    if (errorFile && TokenTable[pos].line > 0) {
        fprintf(errorFile,
            "%s in line %d near '%s': %s\n",
            errorType,                    // використовується в залежності від кейсу
            TokenTable[pos].line,
            TokenTable[pos].name,
            msg
        );
    }
    errorCount++;
    SkipToSync();
}

// Проста синхронізація: пропускаємо токени до ';', '}', 'STOP' або кінця
void SkipToSync()
{
    while (pos < (int)NumberOfTokens &&
        TokenTable[pos].type != Semicolon &&
        TokenTable[pos].type != STOP)
    {
        pos++;
    }

    if (TokenTable[pos].type == STOP) return;

    if (pos < (int)NumberOfTokens &&
        TokenTable[pos].type == Semicolon)
        pos++;
}


bool parser(ASTNode* &root)
{
    pos = 0;

    root = program();   // будуємо AST

    if (errorCount == 0 && root)
    {
        FILE* out = fopen("Tree.txt", "w");
        if (out)
        {
            PrintASTToFile(root, 0, out);
            fclose(out);
            printf("\nTree was saved to Tree.txt.\n");
        }
        printf("\nThe program is syntax correct.\n");
        PrintIdentifiers(Iden_table);
    }
    else
    {
        printf("\nSyntax errors were detected: %d error(s). Tree will not be printed.\n", errorCount);
        return false;
    }
    return true;
}


bool match(TypeOfTokens expectedType)
{
    if (TokenTable[pos].type == expectedType) {
        pos++;
        return true;
    }
    else {
        ReportError("unexpected token",1);
        return false;
    }
}

char progName[7] = "";
// <програма> = ‘ACTION_NAME’ "назва проекту" ‘VARIABLE’ <оголошення змінних> ‘START’ <тіло програми> ‘STOP’


ASTNode* program()
{
    ActionName();

    ASTNode* varBlock = NULL;

    if (TokenTable[pos].type == VARIABLE) {
        pos++;
        varBlock = variable_declaration();
    }

    match(START);
    ASTNode* body = program_body();
    match(STOP);

    ASTNode* stopNode =
        createNode(stop_node, "'STOP'", NULL, NULL,NULL);

    ASTNode* startNode =
        createNode(start_node, "'START'", body, stopNode, NULL);

    ASTNode* progNameNode;

    if (varBlock == NULL) progNameNode =  createNode(program_name_node, progName, NULL, startNode, NULL);
    else {
        progNameNode = createNode(program_name_node, progName, NULL, varBlock, NULL);
        varBlock->right = startNode;
    }

    ASTNode* ActionNode = createNode(action_node, "'ACTION_NAME'", progNameNode, NULL, NULL);
    return createNode(program_node, "<програма>", ActionNode, NULL, NULL);
}


void ActionName() {
    if (TokenTable[pos].type != ACTION_NAME) {
        fprintf(errorFile, "\nSyntax error in line %d ACTION_NAME was expected\n",
            TokenTable[pos].line);
        errorCount++;
        return;
    }
    pos++;

    // ім'я програми
    if (TokenTable[pos].type != Identifier) {
        fprintf(errorFile,"\nSyntax error in line %d name of the program was expected\n", TokenTable[pos].line);
        errorCount++;
        // НЕ рухаємо pos, щоб наступний токен (VARIABLE) не загубити
    }
    else {
        strcat(progName, TokenTable[pos].name);
        pos++;
    }

    // крапка з комою
    if (TokenTable[pos].type != Semicolon) {
        fprintf(errorFile, "\nSyntax error in line %d Semicolon was expected\n",
            TokenTable[pos].line);
        errorCount++;
    }
    else {
        pos++;
    }
}


// <оголошення змінних> = [<тип даних> <список змінних>]
ASTNode* variable_declaration()
{
    match(LSQUAREBRAKET);

    ASTNode* declHead = NULL;
    ASTNode* declTail = NULL;

    while (TokenTable[pos].type == INT_16T || TokenTable[pos].type == REAL32) {
        // Зберігаємо тип змінної
        Iden_table[idenTable_pos].type = TokenTable[pos].type;

        const char* typeName =
            (TokenTable[pos].type == INT_16T) ? "INT_16T" : "REAL32";

        pos++;
        ASTNode* ids = variable_list(); // з’їдає ';' та заповнює Iden_table

        ASTNode* decl = createNode(var_decl_node, ("<Тип данних %s>", typeName), ids, NULL, NULL);
        if (!declHead) { declHead = decl; declTail = decl; }
        else { declTail->right = decl; declTail = decl; }
    }
    match(RSQUAREBRAKET);
    match(Semicolon);

    // Обгортка блоку змінних
    return createNode(var_block_node, "'VARIABLE'", declHead, NULL, NULL);
}

// <список змінних> = <ідентифікатор> { ',' <ідентифікатор> }
ASTNode* variable_list()
{
    if (!checkUniqueIdentifiers(TokenTable[pos].name)) {
        char buf[128];
        sprintf(buf, "duplicate identifier '%s'\n", TokenTable[pos].name);
        ReportError(buf, 2);
    }
    char id_buf[10];
    snprintf(id_buf, sizeof(id_buf), "@%d", TokenTable[pos].id);

    if (TokenTable[pos].type != Identifier) ReportError(" identifier was expected",1);
    strcpy_s(Iden_table[idenTable_pos].iden, sizeof(Iden_table[idenTable_pos].iden), TokenTable[pos].name);
    strcpy_s(Iden_table[idenTable_pos].id, sizeof(Iden_table[idenTable_pos].id), id_buf);
    Iden_table[idenTable_pos].line = TokenTable[pos].line;
    Iden_table[idenTable_pos].init = false;
    ASTNode* head = createNode(id_node, Iden_table[idenTable_pos].iden, NULL, NULL, NULL);
    ASTNode* tail = head;

    pos++;
    if (TokenTable[pos].type != Semicolon && TokenTable[pos].type != Comma && TokenTable[pos].type != LSQUAREBRAKET) {
        ReportError(" Semicolon, Comma or LSquareBracket was expected",1);
        return head;
    }

    if (TokenTable[pos].type == LSQUAREBRAKET) {
        pos++;
        if (TokenTable[pos].type == NUMBER) {
            Iden_table[idenTable_pos].arraySize = TokenTable[pos].value;
            pos++;
        }
        else {
            ReportError("Array size was expected",1);
        }
        match(RSQUAREBRAKET);
    }
    else Iden_table[idenTable_pos].arraySize = 0;

    if (TokenTable[pos].type == Semicolon) {
        idenTable_pos++;
        pos++;
        return head;
    }

    TypeOfTokens lastType = Iden_table[idenTable_pos].type; // зберігаємо тип
    idenTable_pos++;

    while (1) {
        pos++;
        if (!checkUniqueIdentifiers(TokenTable[pos].name)) {
            char buf[128];
            sprintf(buf, "duplicate identifier '%s'\n", TokenTable[pos].name);
            ReportError(buf, 2);
        }
        snprintf(id_buf, sizeof(id_buf), "@%d", TokenTable[pos].id);
        Iden_table[idenTable_pos].type = lastType; // той самий тип
        strcpy_s(Iden_table[idenTable_pos].iden, sizeof(Iden_table[idenTable_pos].iden), TokenTable[pos].name);
        strcpy_s(Iden_table[idenTable_pos].id, sizeof(Iden_table[idenTable_pos].id), id_buf);
        Iden_table[idenTable_pos].line = TokenTable[pos].line;
        Iden_table[idenTable_pos].init = false;
        ASTNode* id = createNode(id_node, Iden_table[idenTable_pos].iden, NULL, NULL, NULL);
        tail->right = id;
        tail = id;

        pos++;
        if (TokenTable[pos].type == LSQUAREBRAKET) {
            pos++;
            if (TokenTable[pos].type == NUMBER) {
                Iden_table[idenTable_pos].arraySize = TokenTable[pos].value;
                pos++;
            }
            else {
                ReportError("Array size was expected",1);
            }
            match(RSQUAREBRAKET);
        }
        else Iden_table[idenTable_pos].arraySize = 0;

        idenTable_pos++;
        if (TokenTable[pos].type != Comma) {
            if (TokenTable[pos].type == Semicolon) {
                pos++;
                break;
            }
            else {
                ReportError(" Semicolon, Comma or LSquareBracket was expected",1);
                break;
            }
        }
    }
    return head;
}


// <тіло програми> = <оператор> ';' { <оператор> ';' }
ASTNode* program_body()
{
    ASTNode* head = NULL;
    ASTNode* tail = NULL;

    while (TokenTable[pos].type != STOP &&
        TokenTable[pos].type != RCURLYBRACKET)
    {
        ASTNode* s = statement();
        if (!s) {
            // помилка вже зареєстрована всередині statement()
            // пробуємо рухатись далі після синхронізації
            continue;
        }

       /* ASTNode* wrap = makeStatementNode(s);
        if (!head) { head = wrap; tail = wrap; }
        else { tail->right = wrap; tail = wrap; }*/
        if (!head) {
            head = s;
            tail = s;
        }
        else {
            tail->right = s;
            tail = s;
        }

    }

    return head;
}

// <оператор> = <присвоєння> | <ввід> | <вивід> | <умовний оператор> | <складений оператор> | виклик функції
ASTNode* statement()
{
    switch (TokenTable[pos].type)
    {
    case GET:
    {
        ASTNode* n = input();
        match(Semicolon);      // навіть якщо помилка — ми вже зареєстрували її
        return n;
    }

    case PUT:
    {
        ASTNode* n = output();
        match(Semicolon);
        return n;
    }

    case IF:
        return conditional(IF);

    case WHILE:
        return conditional(WHILE);

    case START:
        return compound_statement();

    default:
    {

        if (!RealIden(pos)) {
            if (TokenTable[pos].type == Identifier) {
                char buf[128];
                sprintf(buf, "undeclared identifier in statement, '%s'", TokenTable[pos].name);
                ReportError(buf, 2);
            }
        }

        ASTNode* a = assignment();
        match(Semicolon);
        return a;
    }
    }
}


// <присвоєння> = <ідентифікатор> '=' <арифметичний вираз>
ASTNode* assignment()
{
    if (TokenTable[pos].type != Identifier) {
        ReportError("identifier expected in assignment",1);
        pos--;
        return NULL;
    }

    char name[7];
    strcpy(name, TokenTable[pos].name);

    ASTNode* id;
    int idIndex = find();
    match(Identifier);

    if (TokenTable[pos].type == LSQUAREBRAKET) {

        if (Iden_table[idIndex].arraySize == 0) {
            char buf[128];
            sprintf(buf, "'%s' is not an array", name);
            ReportError(buf, 2);
        }

        match(LSQUAREBRAKET);
        ASTNode* index = arithmetic_expression();
        if (index && index->nodetype == id_node) {
            if (!checkType(index)) {
                ReportError("Wrong index data type, INT_16T was expected", 2);
            }
        }
        if (index && index->nodetype == num_node) {
            int idx = atoi(index->name);

            if (idx < 0 || idx >= Iden_table[idIndex].arraySize) {
                char buf[128];
                sprintf(buf,
                    "array index %d out of bounds for '%s' [0..%d]",
                    idx,
                    name,
                    Iden_table[idIndex].arraySize - 1
                );
                ReportError(buf, 2);
            }
        }
        match(RSQUAREBRAKET);

        ASTNode* idNode = createNode(id_node, name, NULL, NULL, NULL);
        id = createNode(array_access_node, "<ARRAY_ACCESS>", idNode, index, NULL);
    }
    else id = createNode(id_node, name, NULL, NULL, NULL);

    if (TokenTable[pos].type != ASSIGN) {
        ReportError(" '=' was expected in assignment",1);
        pos--;
        return NULL;
    }
    else pos++;


    ASTNode* expr = arithmetic_expression();
    if (!expr) {
        // помилка вже десь зареєстрована
        return NULL;
    }
    Iden_table[idIndex].init = true;

    ASTNode* assign = createNode(assign_node, "< = >", id, NULL, expr);
    return assign;
}


// <арифметичний вираз> = <терм> { ('ADD' | 'SUB') <терм> }
ASTNode* arithmetic_expression()
{
    ASTNode* left = term();
    while (TokenTable[pos].type == ADD || TokenTable[pos].type == SUB)
    {
        TypeOfTokens op = TokenTable[pos].type;
        match(op);
        ASTNode* right = term();
        if (op == ADD) {
            left = createNode(add_node, "<ADD>", left, right, NULL);
        }
        else {
            //ASTNode* op = createNode(sub_node, "<SUB>", left, NULL, NULL);
            //left->right = right;     // right operand = sibling
            //left = op;
            left = createNode(sub_node, "<SUB>", left, right, NULL);
        }
    }
    return left;
}

// <терм> = <множник> { ('MUL' | 'DIV' | 'MOD') <множник> }
ASTNode* term()
{
    ASTNode* left = factor();
    while (TokenTable[pos].type == MUL || TokenTable[pos].type == DIV || TokenTable[pos].type == MOD)
    {
        TypeOfTokens op = TokenTable[pos].type;
        match(op);
        ASTNode* right = factor();

        if (op == DIV || op == MOD) {
            if (left && left->nodetype == id_node) {
                if (!checkType(left)) {
                    char buf[128];
                    sprintf(buf, "Wrong data type, INT_16T was expected for DIV and MODE, '%s'\n",left->name);
                    ReportError(buf, 2);
                }
            }

            if (right && right->nodetype == id_node) {
                if (!checkType(right)) {
                    char buf[128];
                    sprintf(buf, "Wrong data type, INT_16T was expected for DIV and MODE, '%s'\n", right->name);
                    ReportError(buf, 2);
                }
            }
        }

        if (op == MUL) {
            left = createNode(mul_node, "<MUL>", left, right, NULL);
        }
        else if (op == DIV){
            left  = createNode(div_node, "<DIV>", left, right, NULL);
        }
        else{
            left = createNode(mod_node, "<MOD>", left, right, NULL);
        }
    }
    return left;
}

// <множник> = <ідентифікатор> | <число> | '(' <арифметичний вираз> ')'
ASTNode* factor()
{
    if (TokenTable[pos].type == Identifier) {
        char name[7];
        strcpy(name, TokenTable[pos].name);

        if (!RealIden(pos)) {
            char buf[128];
            sprintf(buf, "undeclared identifier, '%s'\n", TokenTable[pos].name);
            ReportError(buf, 2);
            return NULL;
        }
        else {
            if (!checkInitialized(name)) {
                char buf[128];
                sprintf(buf, "identifier '%s' used before initialization", TokenTable[pos].name);
                ReportError(buf, 2);

                return NULL;
            }
            
        }
        int idIndex = find();
        match(Identifier);

        if (TokenTable[pos].type == LSQUAREBRAKET) {
            pos++;

            if (Iden_table[idIndex].arraySize == 0) {
                char buf[128];
                sprintf(buf, "'%s' is not an array", name);
                ReportError(buf, 2);
            }
            ASTNode* index = arithmetic_expression();
            if (index && index->nodetype == id_node) {
                if (!checkType(index)) {
                    ReportError("Wrong index data type, INT_16T was expected", 2);
                }
            }
            if (index && index->nodetype == num_node) {
                int idx = atoi(index->name);

                if (idx < 0 || idx >= Iden_table[idIndex].arraySize) {
                    char buf[128];
                    sprintf(buf,
                        "array index %d out of bounds for '%s' [0..%d]",
                        idx,
                        name,
                        Iden_table[idIndex].arraySize - 1
                    );
                    ReportError(buf, 2);
                }
            }
            match(RSQUAREBRAKET);

            ASTNode* id = createNode(id_node, name, NULL, NULL, NULL);
            return createNode(array_access_node, "<ARRAY_ACCESS>", id, index, NULL);
        }

        return createNode(id_node, name, NULL, NULL, NULL);
    }
    else if (TokenTable[pos].type == NUMBER) {
        char buf[32];
        setlocale(LC_NUMERIC, "C");
        if(isInteger(TokenTable[pos].value)) snprintf(buf, sizeof(buf), "%d", (int)TokenTable[pos].value);
        else snprintf(buf, sizeof(buf), "%.3f", TokenTable[pos].value);
        ASTNode* num = createNode(num_node, buf, NULL, NULL, NULL);
        match(NUMBER);
        return num;
    }
    else if (TokenTable[pos].type == LBraket) {
        match(LBraket);
        ASTNode* e = arithmetic_expression();
        match(RBraket);
        return e;
    }
    else if (TokenTable[pos].type == SUB) {
        match(SUB);
        ASTNode* f = factor();
        return createNode(neg_node, "<NEG>", f, NULL, NULL);
    }
    else {
        ReportError("factor expected (identifier/number/'(')",1);
        return NULL;
    }
}


// <ввід> = 'input' <ідентифікатор>
ASTNode* input()
{
    match(GET);
    if (TokenTable[pos].type != Identifier) {
        ReportError("identifier expected after GET",1);
        return NULL;
    }
    char name[7];
    strcpy(name, TokenTable[pos].name);
    ASTNode* id;

    if (!RealIden(pos)) {
        char buf[128];
        sprintf(buf, "undeclared identifier in statement, '%s'", TokenTable[pos].name);
        ReportError(buf, 2);
        return NULL;
    }
    int idIndex = find();
    match(Identifier);
    if (TokenTable[pos].type == LSQUAREBRAKET) {
        pos++;
        if (Iden_table[idIndex].arraySize == 0) {
            char buf[128];
            sprintf(buf, "'%s' is not an array", name);
            ReportError(buf, 2);
        }
        ASTNode* index = arithmetic_expression();
        if (index && index->nodetype == id_node) {
            if (!checkType(index)) {
                ReportError("Wrong index data type, INT_16T was expected", 2);
            }
        }
        if (index && index->nodetype == num_node) {
            int idx = atoi(index->name);

            if (idx < 0 || idx >= Iden_table[idIndex].arraySize) {
                char buf[128];
                sprintf(buf,
                    "array index %d out of bounds for '%s' [0..%d]",
                    idx,
                    name,
                    Iden_table[idIndex].arraySize - 1
                );
                ReportError(buf, 2);
            }
        }
        match(RSQUAREBRAKET);

        id = createNode(id_node, name, NULL, NULL, NULL);
        ASTNode* arr = createNode(array_access_node, "<ARRAY_ACCESS>", id, index, NULL);
        markInitialized(name);
        return createNode(input_node, "<GET>", arr, NULL, NULL);
    }
    markInitialized(name);
    id = createNode(id_node, name, NULL, NULL, NULL);
    return createNode(input_node, "<GET>", id, NULL, NULL);
}

ASTNode* output()
{
    match(PUT);
    if (TokenTable[pos].type != Identifier && TokenTable[pos].type != String) {
        ReportError("identifier or string expected after PUT",1);
        return NULL;
    }
    if (!RealIden(pos) && TokenTable[pos].type == Identifier) {
        char buf[128];
        sprintf(buf, "undeclared identifier in statement, '%s'", TokenTable[pos].name);
        ReportError(buf, 2);
        return NULL;
    }
    if (!checkInitialized(TokenTable[pos].name) && TokenTable[pos].type == Identifier) {
        char buf[128];
        sprintf(buf, "identifier '%s' used before initialization", TokenTable[pos].name);
        ReportError(buf, 2);
    }
    char name[256];
    strcpy(name, TokenTable[pos].name);
    int idIndex = find();
    ASTNode* id;
    pos++;
    if (TokenTable[pos].type == LSQUAREBRAKET) {
        pos++;
        if (Iden_table[idIndex].arraySize == 0) {
            char buf[128];
            sprintf(buf, "'%s' is not an array", name);
            ReportError(buf, 2);
        }
        ASTNode* index = arithmetic_expression();
        if (index && index->nodetype == id_node) {
            if (!checkType(index)) {
                ReportError("Wrong index data type, INT_16T was expected", 2);
            }
        }
        if (index && index->nodetype == num_node) {
            int idx = atoi(index->name);

            if (idx < 0 || idx >= Iden_table[idIndex].arraySize) {
                char buf[128];
                sprintf(buf,
                    "array index %d out of bounds for '%s' [0..%d]",
                    idx,
                    name,
                    Iden_table[idIndex].arraySize - 1
                );
                ReportError(buf, 2);
            }
        }
        match(RSQUAREBRAKET);

        id = createNode(id_node, name, NULL, NULL, NULL);
        ASTNode* arr = createNode(array_access_node, "<ARRAY_ACCESS>", id, index, NULL);
        return createNode(output_node, "<PUT>", arr, NULL, NULL);
    }

    id = (TokenTable[pos - 1].type == Identifier) ? createNode(id_node, name, NULL, NULL, NULL) : createNode(str_node, name, NULL, NULL, NULL);
    return createNode(output_node, "<PUT>", id, NULL, NULL);
}


// <умовний оператор> =  'IF'  <логічний вираз>  '{'<оператор>'}' [ 'ELSE' '{' <вираз> '}']
ASTNode* conditional(TypeOfTokens token)
{
    bool isIf = (token == IF);
    match(isIf ? IF : WHILE);

    ASTNode* cond = logical_expression();

    if (!match(START)) {
        ReportError("START was expected after condition",1);
        return NULL;
    }

    ASTNode* bodyHead = NULL;
    ASTNode* bodyTail = NULL;

    while (TokenTable[pos].type != STOP &&
        TokenTable[pos].type != STOP)
    {
        ASTNode* s = statement();
        if (!s) continue;

        if (!bodyHead) bodyHead = bodyTail = s;
        else {
            bodyTail->right = s;
            bodyTail = s;
        }
    }

    match(STOP);

    ASTNode* thenBlock =
        createNode(comp_stmt_node, "<BLOCK>", bodyHead, NULL, NULL);

    // ===== ELSE =====
    if (isIf && TokenTable[pos].type == ELSE)
    {
        match(ELSE);

        if (!match(START)) {
            ReportError("START was expected after ELSE",1);
            return NULL;
        }

        ASTNode* elseHead = NULL;
        ASTNode* elseTail = NULL;

        while (TokenTable[pos].type != STOP)
        {
            ASTNode* s = statement();
            if (!s) continue;

            if (!elseHead) elseHead = elseTail = s;
            else {
                elseTail->right = s;
                elseTail = s;
            }
        }

        match(STOP);

        ASTNode* elseBlock =
            createNode(else_node, "<ELSE>", elseHead, NULL, NULL);

        ASTNode* thenNode =
            createNode(then_node, "<THEN>", thenBlock, NULL, elseBlock);

        return createNode(if_node, "<IF>", cond, NULL, thenNode);
    }

    if (isIf)
        return createNode(
            if_node, "<IF>",
            cond, NULL,
            createNode(then_node, "<THEN>", thenBlock, NULL, NULL)
        );

    return createNode(while_node, "<WHILE>", cond, NULL, thenBlock);
}




// <логічний вираз> = and_expression { OR and_expression }
ASTNode* logical_expression()
{
    ASTNode* left = and_expression();
    while (TokenTable[pos].type == OR)
    {
        match(OR);
        ASTNode* right = and_expression();
        left = createNode(or_node, "<OR>", left, right, NULL);

    }
    return left;
}

ASTNode* and_expression()
{
    ASTNode* left = comparison();
    while (TokenTable[pos].type == AND)
    {
        match(AND);
        ASTNode* right = comparison();
        left = createNode(and_node, "<AND>", left, right, NULL);
    }
    return left;
}

ASTNode* comparison()
{
    if (TokenTable[pos].type == NOT) {
        match(NOT);
        match(LBraket);
        ASTNode* inner = logical_expression();
        match(RBraket);
        return createNode(not_node, "<NOT>", inner, NULL, NULL);
    }
    else {
        ASTNode* left = arithmetic_expression();
        if (!left) return NULL;

        if (TokenTable[pos].type == GE || TokenTable[pos].type == LE ||
            TokenTable[pos].type == EQUAL || TokenTable[pos].type == NOTEQUAL) {

            char opText[8] = "";
            switch (TokenTable[pos].type)
            {
            case GE:       strcpy(opText, "GE"); break;
            case LE:       strcpy(opText, "LE"); break;
            case EQUAL:    strcpy(opText, "=="); break;
            case NOTEQUAL: strcpy(opText, "!="); break;
            default: break;
            }
            match(TokenTable[pos].type);
            ASTNode* right = arithmetic_expression();
            left = createNode(cmp_node, ("<операція порівняння %s>", opText), left, right, NULL);
            return left;
        }
        else {
            ReportError("comparison operator expected (GE, LE, ==, !=)",1);
            return NULL;
        }
    }
}


// <складений оператор> = 'start' <тіло програми> 'stop'
ASTNode* compound_statement()
{
    match(START);
    ASTNode* body = program_body();
    match(STOP);
    return createNode(comp_stmt_node, "BLOCK", body, NULL, NULL);
}


int find() {
    for (int i = 0; i < idenTable_pos; i++) {
        if (Iden_table[i].iden[0] == '\0') break;
        if (strcmp(Iden_table[i].iden, TokenTable[pos].name) == 0) {
            return i;
        }
    }
}