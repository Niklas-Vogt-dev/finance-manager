#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#include "input.h"

int get_int(const char *prompt) {

    char input[100];
    char *endptr;
    long value;

    while (1) {

        printf("%s", prompt);

        if (fgets(input, sizeof(input), stdin) == NULL) {
            return 0;
        }

        value = strtol(input, &endptr, 10);

        if (value < 0 || value > INT_MAX) {
            printf("Ungültige Eingabe.\n");
            continue;
        }

        if (endptr == input) {
            printf("Ungültige Eingabe.\n");
            continue;
        }

        if (*endptr != '\n' && *endptr != '\0') {
            printf("Ungültige Eingabe.\n");
            continue;
        }

        if (value < 0) {
            printf("Ungültige Eingabe.\n");
            continue;
        }

        return (int)value;
    }
}

void get_string(const char *prompt, char *buffer, size_t size) {

    while (1) {

        printf("%s", prompt);

        if (fgets(buffer, size, stdin) == NULL) {
            buffer[0] = '\0';
            return;
        }

        /* Zu lange Eingabe verwerfen */
        if (strchr(buffer, '\n') == NULL) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {}
        } else {
            buffer[strcspn(buffer, "\n")] = '\0';
        }

        /* Semikolon verhindern */
        if (strchr(buffer, ';') != NULL) {
            printf("Ungültige Eingabe: ';' ist nicht erlaubt.\n");
            continue;
        }

        return;
    }
}

int get_betrag(const char *prompt, int *betrag_cent) {

    char input[100];
    char *endptr;
    char *separator;

    long euro;
    long cent;

    while (1) {

        printf("%s", prompt);

        if (fgets(input, sizeof(input), stdin) == NULL) {
            return 1;
        }

        /* Zu lange Eingabe erkennen */
        if (strchr(input, '\n') == NULL) {
            int c;

            while ((c = getchar()) != '\n' && c != EOF) {}

            printf("Ungültiger Betrag.\n");
            continue;
        }

        /* Zeilenumbruch entfernen */
        input[strcspn(input, "\n")] = '\0';

        /* Leere Eingabe verhindern */
        if (input[0] == '\0') {
            printf("Ungültiger Betrag.\n");
            continue;
        }

        /* Negative Beträge verhindern */
        if (input[0] == '-') {
            printf("Ungültiger Betrag.\n");
            continue;
        }

        /* Nach Dezimaltrennzeichen suchen */
        separator = strchr(input, ',');

        if (separator == NULL) {
            separator = strchr(input, '.');
        }

        if (separator != NULL) {

            /* String an Dezimaltrennzeichen trennen */
            *separator = '\0';

            /* Euro einlesen */
            euro = strtol(input, &endptr, 10);

            if (endptr == input || *endptr != '\0') {
                printf("Ungültiger Betrag.\n");
                continue;
            }

            /* Cent einlesen */
            char *cent_string = separator + 1;

            cent = strtol(cent_string, &endptr, 10);

            if (endptr == cent_string || *endptr != '\0') {
                printf("Ungültiger Betrag.\n");
                continue;
            }

            /* Maximal zwei Nachkommastellen */
            if (strlen(cent_string) > 2) {
                printf("Ungültiger Betrag.\n");
                continue;
            }

            /* Eine Nachkommastelle -> z.B. 5 = 50 Cent */
            if (strlen(cent_string) == 1) {
                cent *= 10;
            }

        } else {

            /* Kein Dezimaltrennzeichen -> kompletter Betrag ist Euro */
            euro = strtol(input, &endptr, 10);

            if (endptr == input || *endptr != '\0') {
                printf("Ungültiger Betrag.\n");
                continue;
            }

            cent = 0;
        }

        /* Wertebereich prüfen */
        if (euro < 0 || cent < 0) {
            printf("Ungültiger Betrag.\n");
            continue;
        }

        /* Überlauf von int verhindern */
        if (euro > (INT_MAX - cent) / 100) {
            printf("Betrag ist zu groß.\n");
            continue;
        }

        /* Ergebnis in Cent */
        *betrag_cent = (int)(euro * 100 + cent);

        return 0;
    }
}