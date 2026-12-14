#include <stdio.h>
#include <stdlib.h>
#include "keys.h"
#include "terminal.h"

static const char *special_name(int key) {
    const char *names[] = {"Haut", "Bas", "Droite", "Gauche", "Début", "Fin", "Page préc.", "Page suiv.", "Suppr", "inconnue"};

    return names[key - KEY_UP];
}

static void print_key(int key) {
    char line[64];
    int size;

    if (key >= KEY_UP) {
        size = snprintf(line, sizeof(line), "touche : %s\r\n", special_name(key));
    } else if (key == KEY_ESCAPE) {
        size = snprintf(line, sizeof(line), "touche : Échap\r\n");
    } else if (key < 32 || key == 127) {
        size = snprintf(line, sizeof(line), "contrôle : Ctrl-%c\r\n", (key + 64) & 0x7f);
    } else if (key > 127) {
        size = snprintf(line, sizeof(line), "octet UTF-8 : 0x%02X\r\n", key);
    } else {
        size = snprintf(line, sizeof(line), "caractère : '%c'\r\n", key);
    }
    terminal_write(line, (size_t)size);
}

static int fail(const char *message) {
    terminal_restore();
    perror(message);
    return EXIT_FAILURE;
}

static void print_size(void) {
    char line[64];
    t_size size;
    int length;

    if (terminal_get_size(&size) == -1) {
        length = snprintf(line, sizeof(line), "fenêtre : taille inconnue\r\n");
    } else {
        length = snprintf(line, sizeof(line), "fenêtre : %d lignes, %d colonnes\r\n", size.rows, size.cols);
    }
    terminal_write(line, (size_t)length);
}

int main(void) {
    if (terminal_start() == -1) {
        return fail("plume: impossible de préparer le terminal");
    }
    print_size();
    t_input input = {.size = 0};
    int key = 0;
    while (key != CTRL('q')) {
        int status = read_key(&input, &key);
        if (status == -1) {
            return fail("plume: lecture du clavier");
        }
        if (status == 1) {
            print_key(key);
        }
    }
    return EXIT_SUCCESS;
}
