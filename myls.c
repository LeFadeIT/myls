/**************************************************************
* myls.c
* Funktion: Simuliert den ls-Command
* Autor: Eileen Heptner, Mike Wagener
* Historie:
* 2026/12/06: implementierung von den Optionen -a,-l,-g,-o
*************************************************************/


#include <stdio.h>
#include <dirent.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>
#include <pwd.h>
#include <grp.h>
#include <time.h>

int main(int argc, char *argv[]) {
    int a = 0;
    int l = 0;
    int o = 0;
    int g = 0;
    long long total = 0;
    int opt; // optionenn die übergeben werden

    // 1. Optionen auswerten
    while ((opt = getopt(argc, argv, "aglo")) != -1) {
        switch (opt) {
            case 'a':
                a = 1;
                break;
            case 'l':
                l = 1;
                break;
            case 'g':
                g = 1;
                break;
            case 'o':
                o = 1;
                break;
            case '?':
                printf("Usage: myls [-a] [-g] [-l] [-o] [Verzeichnis]\n");
                exit(EXIT_FAILURE);
        }
    }

    // -g und -o schalten das Langformat automatisch ein
    if (g || o) {
        l = 1;
    }

    // Verzeichnis bestimmen und öffnen
    const char *dir = ".";
    if (optind < argc) { //optind -> option index bei dem getopt aös nächstes weiter lesen würde
        dir = argv[optind];
    }
    DIR *pDIR = opendir(dir);
    if (pDIR == NULL) {
        perror("opendir");
        exit(EXIT_FAILURE);
    }

    struct dirent *pDirent;
    struct stat st;
    char path[1024];

    if (l) {
        while ((pDirent = readdir(pDIR)) != NULL) {
            if (!a && pDirent->d_name[0] == '.') {
                continue;
            }
            snprintf(path, sizeof(path), "%s/%s", dir, pDirent->d_name);
            if (lstat(path, &st) == -1) {
                continue;
            }
            total += st.st_blocks;
        }
        printf("total %lld\n", total / 2);
        closedir(pDIR);          // Verzeichnis schließen
        pDIR = opendir(dir);     // neu öffnen readdir startet wieder vorne
        if (pDIR == NULL) {
            perror("opendir");
            exit(EXIT_FAILURE);
        }// wieder zum ersten Eintrag springen
    }

    // Zweiter Durchgang: Dateien ausgeben
    while ((pDirent = readdir(pDIR)) != NULL) {
        if (!a && pDirent->d_name[0] == '.') {
            continue;
        }

        if (l) {
            char zeit[32];
            snprintf(path, sizeof(path), "%s/%s", dir, pDirent->d_name);

            if (lstat(path, &st) == -1) {
                perror("lstat");
                continue;
            }
            strftime(zeit, sizeof(zeit), "%b %d %H:%M", localtime(&st.st_mtime));


            if (S_ISDIR(st.st_mode)) {
                printf("d");
            }else if (S_ISLNK(st.st_mode)) {
                printf("l");
            }
            else if (S_ISCHR(st.st_mode)) {
                printf("c");
            }else if (S_ISBLK(st.st_mode)) {
                printf("b");
            }
            else if (S_ISFIFO(st.st_mode)) {
                printf("f");
            }
            else if (S_ISSOCK(st.st_mode)) {
                printf("s");
            }
            else {
                printf("-");
            }

            char rechte[] = "rwxrwxrwx";
            for (int i = 0; i < 9; i++) {
                if (!(st.st_mode & (1 << (8 - i)))) {
                    rechte[i] = '-';
                }
            }
            printf("%s %lu ", rechte, st.st_nlink);

            if (!g) {
                printf("%s ", getpwuid(st.st_uid)->pw_name);
            }
            if (!o) {
                printf("%s ", getgrgid(st.st_gid)->gr_name);
            }
            printf("%lld %s ", (long long) st.st_size, zeit);

        }

        printf("%s\n", pDirent->d_name);
    }

    closedir(pDIR);
    return 0;
}