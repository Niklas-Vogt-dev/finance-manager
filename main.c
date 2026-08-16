#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <windows.h>

#include "input.h"
#include "transaction.h"

int main(void) {

    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    Transaktionsliste liste;
    
    if (transaktionsliste_initialisieren(&liste) != 0) {
        printf("Initialisierung fehlgeschlagen.\n");
        return 1;
    }

    if (transaktionen_laden(&liste) != 0) {
        printf("Transaktionen konnten nicht geladen werden.\n");
    }

    int running = 1;

    while (running) {

        printf("\n===== Finance Manager =====\n");
        printf("1. Transaktionen anzeigen\n");
        printf("2. Transaktion buchen\n");
        printf("3. Transaktion bearbeiten\n");
        printf("4. Transaktion löschen\n");
        printf("5. Transaktion suchen\n");
        printf("6. Transaktionen sortieren\n");
        printf("7. Transaktionen speichern\n");
        printf("8. Beenden\n");

        int auswahl = get_int("Auswahl: ");

        switch (auswahl) {

            case 1:
                transaktionen_anzeigen(&liste);
                break;

            case 2:
                if (transaktion_buchen(&liste) != 0) {
                    printf("Transaktion konnte nicht gebucht werden.\n");
                }
                break;

            case 3:
                if (transaktion_bearbeiten(&liste) != 0) {
                    printf("Transaktion konnte nicht bearbeitet werden.\n");
                }
                break;

            case 4:
                if (transaktion_loeschen(&liste) != 0) {
                    printf("Transaktion konnte nicht gelöscht werden.\n");
                }
                break;

            case 5:
                if (transaktion_suchen(&liste) != 0) {
                    printf("Suchen fehlgeschlagen.\n");
                }
                break;

            case 6:
                if (transaktionen_sortieren(&liste) != 0) {
                    printf("Sortieren fehlgeschlagen.\n");
                }
                break;

            case 7:
                if (transaktionen_speichern(&liste) != 0) {
                    printf("Transaktionen konnten nicht gespeichert werden.\n");
                } else {
                    printf("Transaktionen erfolgreich gespeichert.\n");
                }
                break;

            case 8:
                running = 0;
                break;

            default:
                printf("Ungültige Eingabe.\n");
                break;
        }
    }

    if (transaktionen_speichern(&liste) != 0) {
        printf("Warnung: Transaktionen konnten nicht gespeichert werden.\n");
    }

    transaktionsliste_freigeben(&liste);

    return 0;
}
