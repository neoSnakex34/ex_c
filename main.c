#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <unistd.h>
#include <sys/stat.h>
#include <linux/limits.h>
#include <dirent.h>
#include <string.h>

// Funzione ricorsiva per calcolare la dimensione di una directory
void calculate_size(const char* pathname, long *total_size) {
    DIR* dir;
    struct stat stat_buf;
    struct dirent* entry;
    char fullpath[PATH_MAX];

    // Apre la directory
    if ((dir = opendir(pathname)) == NULL) {
        perror("Errore nell'apertura della directory.\n");
        return;  // Torna indietro senza uscire dal programma
    }

    // Legge ogni elemento nella directory
    while ((entry = readdir(dir)) != NULL) {
        // Salta . e ..
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue;
        }

        // Costruisce il percorso completo
        snprintf(fullpath, PATH_MAX, "%s/%s", pathname, entry->d_name);

        // Ottiene informazioni sul file/directory
        if (stat(fullpath, &stat_buf) < 0) {
            perror("Errore nella lettura dei dati.\n");
            continue;
        }

        // Se è un file regolare, aggiungi la sua dimensione al totale
        if (S_ISREG(stat_buf.st_mode)) {
            *total_size += stat_buf.st_size;
        }
        // Se è una directory, ricorsione
        else if (S_ISDIR(stat_buf.st_mode)) {
            calculate_size(fullpath, total_size);
        }
    }

    // Chiude la directory
    closedir(dir);
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        printf("Errore. Uso: %s <nome_dir>\n", argv[0]);
        return EXIT_FAILURE;
    }

    long size = 0;  // Inizializza size a 0
    calculate_size(argv[1], &size);

    printf("Dimensione in byte: %ld\n", size);
    return EXIT_SUCCESS;
}
