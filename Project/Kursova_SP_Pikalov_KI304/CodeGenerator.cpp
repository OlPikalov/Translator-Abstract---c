#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Header.h"


// Рекурсивна функція для генерації коду з AST
void generateCodefromAST(ASTNode* node, FILE* outFile)
{
    if (node == NULL)  return;

    switch (node->nodetype)
    {
    case program_node:
        fprintf(outFile, "#include <stdio.h>\n#include <locale.h>\n#include <stdlib.h> \n#include <stdint.h>\ntypedef float REAL32;\ntypedef int16_t INT_16T;\n\nint main() \n{\n    setlocale(LC_ALL, \"\");\n");
        generateCodefromAST(node->left, outFile);  // Оголошення змінних
        generateCodefromAST(node->right, outFile); // Тіло програми
        fprintf(outFile, "\n    printf(\"\\n\");\n    return 0;\n}\n");
        break;

    case action_node:
        generateCodefromAST(node->left, outFile);  
        generateCodefromAST(node->right, outFile); 
        break;

    case start_node:
        generateCodefromAST(node->left, outFile);
        generateCodefromAST(node->right, outFile);
        break;

    case program_name_node:
        generateCodefromAST(node->left, outFile);
        generateCodefromAST(node->right, outFile);
        break;

    case var_block_node:  
        generateCodefromAST(node->left, outFile);
        generateCodefromAST(node->right, outFile);
        break;

    case var_decl_node: 
        fprintf(outFile, "  %s ", node->name);
        /*unsigned int arraySize = 0;
        for (int i = 0; i <= idenTable_pos; i++) {
            if (!strcmp(Iden_table[i].iden, node->left->name)) {
                arraySize = Iden_table[i].arraySize;
                break;
            }
        }*/
        generateCodefromAST(node->left, outFile);
        /*if (arraySize > 0) {
            fprintf(outFile, "[%d]", arraySize);
        }*/

        fprintf(outFile, ";\n");
        generateCodefromAST(node->right, outFile);
        break;
    
    case id_node: {
        unsigned int arraySize = 0;
        for (int i = 0; i <= idenTable_pos; i++) {
            if (!strcmp(Iden_table[i].iden, node->name)) {
                arraySize = Iden_table[i].arraySize;
                break;
            }
        }
        char buf[13];
        if (arraySize > 0) {
            snprintf(buf, sizeof(buf), "%s[%d]", node->name, arraySize);
        }
        else {
            snprintf(buf, sizeof(buf), "%s", node->name);
        }
        if (node->right == NULL) fprintf(outFile, "%s", buf);
        else {
            if (node->right->nodetype == id_node) fprintf(outFile, "%s, ", buf);
            else fprintf(outFile, " %s", buf);
            generateCodefromAST(node->right, outFile);
        }

        break;
    }
    case array_access_node:
        fprintf(outFile, "%s", node->left->name);
        fprintf(outFile, "[");
        generateCodefromAST(node->right, outFile);
        fprintf(outFile, "]");
        break;
    case str_node:
        fprintf(outFile, "\" %s\"", node->name);
        break;
    case num_node:
        fprintf(outFile, "%s", node->name);
        break;

    case assign_node:
        fprintf(outFile, "  ");
        generateCodefromAST(node->left, outFile);
        //if ((node->left->nodetype == id_node && node->child->nodetype == id_node) || node->child->nodetype == div_node || node->child->nodetype == mod_node) {
        //    for (int i = 0; i <= idenTable_pos; i++) {
        //        if (!strcmp(Iden_table[i].iden, node->left->name)) {
        //            if ((node->child->nodetype == div_node || node->child->nodetype == mod_node)) /*checkType(node->left, 2);*/
        //            if (Iden_table[i].type == INT_16T) /*checkType(node->child,1);*/
        //        }
        //    }
        //}
        fprintf(outFile, " = ");
       /* checkInitialized(node->child);*/
        generateCodefromAST(node->child, outFile);
        fprintf(outFile, ";\n");
        /*markInitialized(node->left);*/
        generateCodefromAST(node->right, outFile);
        break;

    case add_node:
        fprintf(outFile, "(");
        //checkInitialized(node->left);
        generateCodefromAST(node->left, outFile);
        fprintf(outFile, " + ");
        /*checkInitialized(node->right);*/
        generateCodefromAST(node->right, outFile);
        fprintf(outFile, ")");
        break;

    case sub_node:
        fprintf(outFile, "(");
       /* checkInitialized(node->left);*/
        generateCodefromAST(node->left, outFile);
        fprintf(outFile, " - ");
        /*checkInitialized(node->right);*/
        generateCodefromAST(node->right, outFile);
        fprintf(outFile, ")");
        break;

    case mul_node:
        fprintf(outFile, "(");
        /*checkInitialized(node->left);*/
        generateCodefromAST(node->left, outFile);
        fprintf(outFile, " * ");
       /* checkInitialized(node->right);*/
        generateCodefromAST(node->right, outFile);
        fprintf(outFile, ")");
        break;

    case mod_node:
        fprintf(outFile, "(");
        /*checkInitialized(node->left);*/
        generateCodefromAST(node->left, outFile);
        fprintf(outFile, " %% ");
        /*checkInitialized(node->right);*/
        generateCodefromAST(node->right, outFile);
        fprintf(outFile, ")");
        break;

    case div_node:
        fprintf(outFile, "(");
        /*checkInitialized(node->left);*/
        generateCodefromAST(node->left, outFile);
        fprintf(outFile, " / ");
        /*checkInitialized(node->right);*/
        generateCodefromAST(node->right, outFile);
        fprintf(outFile, ")");
        break;

    case input_node: {
        fprintf(outFile, "   printf(\"Enter ");
        generateCodefromAST(node->left, outFile);
        fprintf(outFile, ":\");\n");

        int kase = (node->left->nodetype == id_node) ? 1 : 2;
        const char* id_name = NULL;
        ASTNode* point;

        if (kase == 1) {
            id_name = node->left->name;
            point = node->left;
        }
        else {
            id_name = node->left->left->name;
            point = node->left->left;
        }

        for (int i = 0; i <= idenTable_pos; i++) {
            if (!strcmp(Iden_table[i].iden, id_name)) {
                if (Iden_table[i].type == INT_16T) fprintf(outFile, "\n   scanf(\"%%d\",& ");
                else fprintf(outFile, "\n   scanf(\"%%f\",& ");
            }
        }
        generateCodefromAST(node->left, outFile);
        fprintf(outFile, ");\n");
        /*markInitialized(point);*/
        generateCodefromAST(node->right, outFile);
        break;
    }
    case output_node: 
        if (node->left->nodetype == id_node || (node->left->left != NULL && node->left->left->nodetype == id_node)) {
            int kase = (node->left->nodetype == id_node) ? 1 : 2;
            const char* id_name = NULL;

            if (kase == 1) {
                id_name = node->left->name;
            }
            else {
                id_name = node->left->left->name;
            }
            for (int i = 0; i <= idenTable_pos; i++) {
                if (!strcmp(Iden_table[i].iden, id_name)) {
                    if (Iden_table[i].type == INT_16T) fprintf(outFile, "\n   printf(\"%%d\\n\", ");
                    else fprintf(outFile, "\n   printf(\"%%f\\n\", ");
                    if (Iden_table[i].init == false) {
                        fprintf(errorFile, "Semantic error: identifier '%s' used before initialization\n",
                            id_name);
                        errorCount++;
                    }
                    break;
                }
            }
        }
        else fprintf(outFile, "\n   printf(");
        generateCodefromAST(node->left, outFile);
        fprintf(outFile, ");\n");
        generateCodefromAST(node->right, outFile);
        break;

    case if_node:
        fprintf(outFile, "\n    if (");
        generateCodefromAST(node->left, outFile); // Умова
        fprintf(outFile, ")");
        generateCodefromAST(node->child, outFile); // Тіло if
        generateCodefromAST(node->right, outFile);
        break;

    case then_node:
        fprintf(outFile, "\n    {");
        generateCodefromAST(node->left, outFile);
        fprintf(outFile, "\n    }");
        if (node->child != NULL) generateCodefromAST(node->child, outFile);
        break;

    case else_node:
        fprintf(outFile, "\n    else {\n");
        generateCodefromAST(node->left, outFile);
        fprintf(outFile, "\n    }");
        break;

    case while_node:
        fprintf(outFile, "\n    while(");
        generateCodefromAST(node->left, outFile);
        fprintf(outFile, ")");
        generateCodefromAST(node->child, outFile); // Тіло while
        generateCodefromAST(node->right, outFile);
        break;

    case or_node:
        fprintf(outFile, "(");
        generateCodefromAST(node->left, outFile);
        fprintf(outFile, " || ");
        generateCodefromAST(node->right, outFile);
        fprintf(outFile, ")");
        break;

    case and_node:
        fprintf(outFile, "(");
        generateCodefromAST(node->left, outFile);
        fprintf(outFile, " && ");
        generateCodefromAST(node->right, outFile);
        fprintf(outFile, ")");
        break;

    case not_node:
        fprintf(outFile, "!(");
        generateCodefromAST(node->left, outFile);
        fprintf(outFile, ")");
        break;

    case cmp_node:
        /*checkInitialized(node->left);*/
        generateCodefromAST(node->left, outFile);
        if (!strcmp(node->name, "GE")) fprintf(outFile, " >= ");
        else if (!strcmp(node->name, "LE")) fprintf(outFile, " <= ");
        else fprintf(outFile, " %s ", node->name);
       /* checkInitialized(node->right);*/
        generateCodefromAST(node->right, outFile);
        break;

    case statement_node:
        generateCodefromAST(node->left, outFile);
        if (node->right != NULL)
            generateCodefromAST(node->right, outFile);
        break;

    case comp_stmt_node:
        fprintf(outFile, "   {\n");
        generateCodefromAST(node->left, outFile);
        fprintf(outFile, "   }\n");
        break;
    case neg_node:
        fprintf(outFile, "(-");
        generateCodefromAST(node->left, outFile);
        fprintf(outFile, ")");
        break;

    case stop_node:
        break;

    default:
        fprintf(errorFile, "Unknown node type: %d\n", node->nodetype);
        break;
    }
}

