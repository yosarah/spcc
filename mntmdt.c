#include <stdio.h>
#include <string.h>

char MDT[20][50];
char MNT[10][20];

int main() {
    char line[50];
    int mdtc = 0, mntc = 0;
    int inMacro = 0;

    printf("Enter code (type END to stop):\n");

    while (1) {
        fgets(line, sizeof(line), stdin);

        // Stop condition
        if (strncmp(line, "END", 3) == 0)
            break;

        // Start of macro
        if (strncmp(line, "MACRO", 5) == 0) {
            inMacro = 1;

            // Read macro name
            fgets(line, sizeof(line), stdin);
            sscanf(line, "%s", MNT[mntc]);
            mntc++;

            strcpy(MDT[mdtc++], line);
            continue;
        }

        // Inside macro
        if (inMacro) {
            strcpy(MDT[mdtc++], line);

            if (strncmp(line, "MEND", 4) == 0)
                inMacro = 0;
        }
    }

    // Display MNT
    printf("\nMNT (Macro Name Table):\n");
    for (int i = 0; i < mntc; i++) {
        printf("%d\t%s\n", i, MNT[i]);
    }

    // Display MDT
    printf("\nMDT (Macro Definition Table):\n");
    for (int i = 0; i < mdtc; i++) {
        printf("%d\t%s", i, MDT[i]);
    }

    return 0;
}