#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <signal.h>

#define LED_PATH "/sys/class/leds/hps_led0/brightness"

static volatile int keep_running = 1;

// Gestionnaire de signal pour arrêter proprement le programme avec Ctrl+C
void int_handler(int dummy) {
    keep_running = 0;
}

int main(void) {
    int fd;

    // Interception du signal SIGINT (Ctrl+C)
    signal(SIGINT, int_handler);

    // Ouverture du fichier en écriture seule
    fd = open(LED_PATH, O_WRONLY);
    if (fd < 0) {
        perror("Erreur lors de l'ouverture de " LED_PATH);
        return EXIT_FAILURE;
    }

    printf("Clignotement de la LED en cours (Ctrl+C pour quitter)...\n");

    while (keep_running) {
        // Allumer la LED (écriture de "1")
        if (write(fd, "1", 1) < 0) {
            perror("Erreur d'écriture (allumage)");
            break;
        }
        usleep(500000); // Pause de 500 ms

        if (!keep_running) break;

        // Éteindre la LED (écriture de "0")
        if (write(fd, "0", 1) < 0) {
            perror("Erreur d'écriture (extinction)");
            break;
        }
        usleep(500000); // Pause de 500 ms
    }

    // S'assurer que la LED est éteinte avant de quitter
    write(fd, "0", 1);
    close(fd);

    printf("\nProgramme terminé.\n");
    return EXIT_SUCCESS;
}