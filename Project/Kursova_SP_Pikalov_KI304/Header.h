#include<map>
#pragma once
#define MAX_TOKENS 1000
#define MAX_IDENTIFIER 20


struct Token;
struct Iden;
struct ASTNode;
extern ASTNode* root;
extern Token* TokenTable;
extern Iden* Iden_table;
extern int idenTable_pos;
extern unsigned int NumberOfTokens;
extern unsigned int errorCount;
extern unsigned int NumErrors;
extern int ErrorLines[100];
extern FILE* errorFile;
extern FILE* tokenFile;
// перерахування, яке описує всі можливі типи лексем
enum TypeOfTokens
{
	ZAGLUSHKA,
	ACTION_NAME, // фунція
	VARIABLE, // блок змінних
	START,
	STOP,
	GET, // Оператор вводу
	PUT, // Оператор виводу
	IF,
	ELSE,
	WHILE,
	INT_16T, // Тип змінної
	REAL32, // Тип змінної
	Identifier, // Ідентифікатор
	NUMBER, //Число
	ASSIGN, //Присвоєння
	ADD,
	SUB,
	MUL,
	DIV,
	MOD,
	EQUAL, //Порівняння
	NOTEQUAL, //Недорівнює
	LE, //Меньше або дорівнює
	GE, //Більшк або дорівнює
	NOT, //Логічне NOT
	AND, //Логічне AND
	OR, //Логічне OR
	LBraket, // (
	RBraket, // )
	LSQUAREBRAKET, // [
	RSQUAREBRAKET, // ]
	LCURLYBRACKET, // {
	RCURLYBRACKET, // }
	Semicolon, // ;
	Comma, // ,
	String,
	Unknown
};

//const char* TokenTypeNames[];

typedef struct {
	const char* name;
	TypeOfTokens type;
} Keyword;

static const Keyword keywords[] = {
	{"ACTION_NAME", ACTION_NAME},
	{"VARIABLE",    VARIABLE},
	{"START",       START},
	{"STOP",        STOP},
	{"GET",         GET},
	{"PUT",         PUT},
	{"IF",          IF},
	{"ELSE",        ELSE},
	{"WHILE",       WHILE},
	{"ADD",         ADD},
	{"SUB",         SUB},
	{"MUL",         MUL},
	{"DIV",         DIV},
	{"MOD",         MOD},
	{"LE",          LE},
	{"GE",          GE},
	{"NOT",         NOT},
	{"AND",         AND},
	{"OR",          OR},
	{"INT_16T",     INT_16T},
	{"REAL32",      REAL32}
};

// структура для зберігання інформації про лексему
struct Token
{
	char name[256]; // ім'я лексеми
	float value; // значення лексеми (для цілих констант)
	int line; // номер рядка
	TypeOfTokens type; // тип лексеми
	int id;
};
typedef char Id[5];

struct Literal
{
	int line;
	char value[256];
};
// перерахування, яке описує стани лексичного аналізатора
enum States
{
	STARTS, // початок виділення чергової лексеми
	Finish, // кінець виділення чергової лексеми
	KEY, // Зчитування ключового слова, ідентифікатора , типу данних або оператора
	NUMB, // Зчитування чисел, цілих або дійсних.
	COMP, // перевірка: присвоєння чи операція ==
	NOTE, // перевірка: операція != чи помилка
	COMM, // перевірка на коментар
	ERR, // Невідома лексема
	SEPARATOS, // опрацювання роздільників
	ANOTHER, // Перевірка символів що не піходить під інші стани
	STRING,
	END // Кінець файлу.
};


struct Iden {
	char iden[6];
	TypeOfTokens type;
	char id[10];
	int line;
	bool init;
	unsigned int arraySize;
};


typedef enum
{
	program_name_node,
	program_node,
	action_node,
	start_node,
	stop_node,
	var_block_node,
	var_decl_node,
	id_node,
	array_access_node,
	num_node,
	assign_node,
	input_node,
	output_node,
	if_node,
	then_node,
    else_node,
	while_node,
	comp_stmt_node,
	or_node,
	and_node,
	not_node,
	cmp_node,
	add_node,
	sub_node,
	mul_node,
	div_node,
	mod_node,
	str_node,
	statement_node,
	neg_node
} TypeOfNodes;

typedef struct ASTNode
{
	TypeOfNodes nodetype;
	char        name[256];
	struct ASTNode* left;
	struct ASTNode* right;
	struct ASTNode* child;
} ASTNode;

extern bool parser(ASTNode* &root);

extern void PrintIdentifiers(Token TokenTable[], unsigned int TokensNum);

extern void PrintLiterals(Token TokenTable[], unsigned int TokensNum);

extern void PrintTokens(Token TokenTable[], unsigned int TokensNum);

extern unsigned int GetTokens(FILE* F, Token TokenTable[]);

extern void destroyTree(ASTNode* root);

extern void generateCodefromAST(ASTNode* node, FILE* outFile);

extern void markInitialized(char* name);

//extern void checkInitialized(ASTNode* node);

extern bool checkInitialized(char * name);

extern bool checkUniqueIdentifiers(char ident[]);

extern bool checkType(ASTNode* node);

extern bool RealIden(int pos);
