#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct symtab {
    char label[10];
    int address;
} sym[10];

int main() {
    char label[10], opcode[10], operand[10];
    int LOCCTR = 0, start = 0, i = 0;

    printf("Enter instructions (label opcode operand)\n");
    printf("Use '-' for no label. Type END to stop.\n\n");

    while (1) {
        scanf("%s %s %s", label, opcode, operand);

        // Handle START
        if (strcmp(opcode, "START") == 0) {
            start = atoi(operand);
            LOCCTR = start;
            printf("%d\t%s %s %s\n", LOCCTR, label, opcode, operand);
            continue;
        }

        // Handle END
        if (strcmp(opcode, "END") == 0) {
            break;
        }

        // Add to SYMTAB
        if (strcmp(label, "-") != 0) {
            strcpy(sym[i].label, label);
            sym[i].address = LOCCTR;
            i++;
        }

        // Print intermediate line
        printf("%d\t%s %s %s\n", LOCCTR, label, opcode, operand);

        // Update LOCCTR (OPTAB logic simplified)
        if (strcmp(opcode, "LDA") == 0 ||
            strcmp(opcode, "STA") == 0 ||
            strcmp(opcode, "ADD") == 0 ||
            strcmp(opcode, "SUB") == 0) {
            LOCCTR += 3;
        }
        else if (strcmp(opcode, "WORD") == 0) {
            LOCCTR += 3;
        }
        else if (strcmp(opcode, "RESW") == 0) {
            LOCCTR += 3 * atoi(operand);
        }
        else if (strcmp(opcode, "RESB") == 0) {
            LOCCTR += atoi(operand);
        }
    }

    // Print SYMTAB
    printf("\nSYMBOL TABLE:\n");
    for (int j = 0; j < i; j++) {
        printf("%s -> %d\n", sym[j].label, sym[j].address);
    }

    // Program length
    printf("\nProgram Length = %d\n", LOCCTR - start);

    return 0;
}