#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "Header.h"
#include<math.h>
#include <locale.h>


void markInitialized(char* name) {
    for (int i = 0; i < idenTable_pos; i++) {
        if (!strcmp(Iden_table[i].iden, name)) {
            Iden_table[i].init = true;
            return;
        }
    }
}

//void checkInitialized(ASTNode* node) {
//    if (node == NULL) return;
//
//    if (node->nodetype == id_node) {
//        for (int i = 0; i < idenTable_pos; i++) {
//            if (!strcmp(Iden_table[i].iden, node->name)) {
//                if (!Iden_table[i].init) {
//                    fprintf(errorFile, "\n\nSemantic error: identifier '%s' used before initialization\n",
//                        node->name);
//                    errorCount++;
//                }
//            }
//        }
//    }
//
//    checkInitialized(node->left);
//    checkInitialized(node->right);
//    checkInitialized(node->child);
//}

bool checkInitialized(char* name) {
    for (int i = 0; i < idenTable_pos; i++) {
        if (!strcmp(Iden_table[i].iden, name)) {
            if (!Iden_table[i].init) {
                return false;
            }
        }
    }
    return true;
}

bool checkUniqueIdentifiers(char ident[]){
    for (int i = 0; i < idenTable_pos; i++) {
        if (!strcmp(Iden_table[i].iden, ident)) {
            return false;
        }
    }
    return true;
}

bool checkType(ASTNode* node){
    for (int i = 0; i < idenTable_pos; i++) {
        if (!strcmp(Iden_table[i].iden, node->name)) {
            if (Iden_table[i].type == REAL32) {
                return false;
            }
            break;
        }
    }
    return true;
}

bool RealIden(int pos) {
    for (int i = 0; i < 20; i++) {
        if (Iden_table[i].iden[0] == '\0') break;
        if (strcmp(Iden_table[i].iden, TokenTable[pos].name) == 0) {
            return true;
        }
    }
    return false;
}


