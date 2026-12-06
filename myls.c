#include <stdio.h>
#include <dirent.h>
#include <stdlib.h>
#include <sys/types.h>


int main(int argc, char **argv) {
    DIR *pDIR;
    struct dirent *pDirent;

    if (argc < 2) {

        pDIR=opendir ("./");

        if (pDIR == NULL) {
            perror("opendir");
            exit(EXIT_FAILURE);
        }


        while ((pDirent = readdir(pDIR)) != NULL) {
            printf("%s\n", pDirent->d_name);
        }

    }

    

    if (pDIR != NULL) {
        closedir (pDIR);
    }
    return 0;
}
