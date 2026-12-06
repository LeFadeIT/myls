#include <stdio.h>
#include <dirent.h>
#include <stdlib.h>
#include <time.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/stat.h>
#include <pwd.h>
#include <grp.h>


int main(int argc, char *argv[]) {
    DIR *pDIR = NULL;
    struct dirent *pDirent;
    pDIR=opendir ("./");

    if (pDIR == NULL) {
        perror("opendir");
        exit(EXIT_FAILURE);
    }

    if (argc == 1) {
        while ((pDirent = readdir(pDIR)) != NULL) {
            if (pDirent->d_name[0] == '.') {
                continue;
            }
            printf("%s\n", pDirent->d_name);
        }
    }

    if (argc > 1) {
        int option;

        while ((option = getopt(argc, argv, "aglo")) != -1) {
            switch (option) {
                case 'a':
                    while ((pDirent = readdir(pDIR)) != NULL) {
                        printf("%s\n", pDirent->d_name);
                    }
                    break;
                case 'g':
                    while ((pDirent = readdir(pDIR)) != NULL) {
                        if (pDirent->d_name[0] == '.') {
                            continue;
                        }
                        struct stat st;
                        // Error
                        if (lstat(pDirent->d_name, &st) == -1) {
                            perror("lstat");
                            continue;
                        }
                        // Dateityp & Rechte
                        char mode[11];
                        mode[0] = S_ISDIR(st.st_mode) ? 'd' : S_ISLNK(st.st_mode) ? 'l' : '-';
                        mode[1] = (st.st_mode & S_IRUSR) ? 'r' : '-';
                        mode[2] = (st.st_mode & S_IWUSR) ? 'w' : '-';
                        mode[3] = (st.st_mode & S_IXUSR) ? 'x' : '-';
                        mode[4] = (st.st_mode & S_IRGRP) ? 'r' : '-';
                        mode[5] = (st.st_mode & S_IWGRP) ? 'w' : '-';
                        mode[6] = (st.st_mode & S_IXGRP) ? 'x' : '-';
                        mode[7] = (st.st_mode & S_IROTH) ? 'r' : '-';
                        mode[8] = (st.st_mode & S_IWOTH) ? 'w' : '-';
                        mode[9] = (st.st_mode & S_IXOTH) ? 'x' : '-';
                        mode[10] = '\0';

                        // Gruppe
                        struct group  *gr = getgrgid(st.st_gid);

                        // Datum & Uhrzeit der letzen Änderung
                        char timebuf[32];
                        strftime(timebuf, sizeof(timebuf), "%b %d %H:%M", localtime(&st.st_mtime));

                        // Dateiname
                        printf("%s %lu %s %8ld %s %s\n",
                            mode,
                            (unsigned long) st.st_nlink,
                            gr ? gr->gr_name : "?",
                            (long) st.st_size,
                            timebuf,
                            pDirent->d_name);
                    }
                    break;
                case 'l':
                    while ((pDirent = readdir(pDIR)) != NULL) {
                        if (pDirent->d_name[0] == '.') {
                            continue;
                        }
                        struct stat st;
                        // Error
                        if (lstat(pDirent->d_name, &st) == -1) {
                            perror("lstat");
                            continue;
                        }
                        // Dateityp & Rechte
                        char mode[11];
                        mode[0] = S_ISDIR(st.st_mode) ? 'd' : S_ISLNK(st.st_mode) ? 'l' : '-';
                        mode[1] = (st.st_mode & S_IRUSR) ? 'r' : '-';
                        mode[2] = (st.st_mode & S_IWUSR) ? 'w' : '-';
                        mode[3] = (st.st_mode & S_IXUSR) ? 'x' : '-';
                        mode[4] = (st.st_mode & S_IRGRP) ? 'r' : '-';
                        mode[5] = (st.st_mode & S_IWGRP) ? 'w' : '-';
                        mode[6] = (st.st_mode & S_IXGRP) ? 'x' : '-';
                        mode[7] = (st.st_mode & S_IROTH) ? 'r' : '-';
                        mode[8] = (st.st_mode & S_IWOTH) ? 'w' : '-';
                        mode[9] = (st.st_mode & S_IXOTH) ? 'x' : '-';
                        mode[10] = '\0';

                        // Besitzer
                        struct passwd *pw = getpwuid(st.st_uid);
                        // Gruppe
                        struct group  *gr = getgrgid(st.st_gid);

                        // Datum & Uhrzeit der letzen Änderung
                        char timebuf[32];
                        strftime(timebuf, sizeof(timebuf), "%b %d %H:%M", localtime(&st.st_mtime));

                        // Dateiname
                        printf("%s %lu %s %s %8ld %s %s\n",
                            mode,
                            (unsigned long) st.st_nlink,
                            pw ? pw->pw_name : "?",
                            gr ? gr->gr_name : "?",
                            (long) st.st_size,
                            timebuf,
                            pDirent->d_name);
                    }
                        break;
                        case 'o':
                        while ((pDirent = readdir(pDIR)) != NULL) {
                        if (pDirent->d_name[0] == '.') {
                            continue;
                        }
                        struct stat st;
                        // Error
                        if (lstat(pDirent->d_name, &st) == -1) {
                            perror("lstat");
                            continue;
                        }
                        // Dateityp & Rechte
                        char mode[11];
                        mode[0] = S_ISDIR(st.st_mode) ? 'd' : S_ISLNK(st.st_mode) ? 'l' : '-';
                        mode[1] = (st.st_mode & S_IRUSR) ? 'r' : '-';
                        mode[2] = (st.st_mode & S_IWUSR) ? 'w' : '-';
                        mode[3] = (st.st_mode & S_IXUSR) ? 'x' : '-';
                        mode[4] = (st.st_mode & S_IRGRP) ? 'r' : '-';
                        mode[5] = (st.st_mode & S_IWGRP) ? 'w' : '-';
                        mode[6] = (st.st_mode & S_IXGRP) ? 'x' : '-';
                        mode[7] = (st.st_mode & S_IROTH) ? 'r' : '-';
                        mode[8] = (st.st_mode & S_IWOTH) ? 'w' : '-';
                        mode[9] = (st.st_mode & S_IXOTH) ? 'x' : '-';
                        mode[10] = '\0';

                        // Besitzer
                        struct passwd *pw = getpwuid(st.st_uid);

                        // Datum & Uhrzeit der letzen Änderung
                        char time[32];
                        strftime(time, sizeof(time), "%b %d %H:%M", localtime(&st.st_mtime));

                        // Dateiname
                        printf("%s %lu %s %8ld %s %s\n",
                            mode,
                            (unsigned long) st.st_nlink,
                            pw ? pw->pw_name : "?",
                            (long) st.st_size,
                            time,
                            pDirent->d_name);
                    }
                        break;
                    }
            }

            if (pDIR != NULL) {
                closedir (pDIR);
            }
            return 0;
        }
    }
