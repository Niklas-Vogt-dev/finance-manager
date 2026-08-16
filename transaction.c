#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#include "transaction.h"
#include "compare.h"
#include "input.h"

int transaktionsliste_initialisieren(Transaktionsliste *liste) {

    liste->count = 0;
    liste->capacity = 10;

    liste->transaktionen = malloc(liste->capacity * sizeof(Transaktion));

    if (liste->transaktionen == NULL) {
        return 1;
    }

    return 0;
}

void transaktionsliste_freigeben(Transaktionsliste *liste) {

    free(liste->transaktionen);

    liste->transaktionen = NULL;
    liste->count = 0;
    liste->capacity = 0;
}

void transaktionen_anzeigen(Transaktionsliste *liste) {

    for (size_t i = 0; i < liste->count; i++) {
        transaktion_print(&liste->transaktionen[i], i);
    }
}

int transaktion_buchen(Transaktionsliste *liste) {

    if (liste->count >= liste->capacity) {

        size_t new_capacity = liste->capacity * 2;
        Transaktion *helper = realloc(liste->transaktionen, new_capacity * sizeof(Transaktion));

        if (helper == NULL) {
            printf("Reallocation failed.\n");
            return 1;
        } else {
            liste->transaktionen = helper;
            liste->capacity = new_capacity;
        }
    }

    /* Transaktionstyp */

    int input = get_int(
        "Handelt es sich um eine Einnahme (0) oder Ausgabe (1)? "
    );

    while (input != 0 && input != 1) {
        printf("Ungültige Eingabe.\n");

        input = get_int(
            "Handelt es sich um eine Einnahme (0) oder Ausgabe (1)? "
        );
    }

    if (input == 0) {
        liste->transaktionen[liste->count].typ = Einnahme;
    } else {
        liste->transaktionen[liste->count].typ = Ausgabe;
    }

    /* Betrag */

    int betrag_cent;

    if (get_betrag("Geben Sie den Betrag an: ", &betrag_cent) != 0) {
        return 1;
    }

    liste->transaktionen[liste->count].betrag_cent = betrag_cent;

    /* Kategorie */

    liste->transaktionen[liste->count].kategorie = get_kategorie(liste->transaktionen[liste->count].typ);
    
    /* Beschreibung */

    get_string(
        "Geben Sie eine Beschreibung ein: ",
        liste->transaktionen[liste->count].beschreibung,
        sizeof(liste->transaktionen[liste->count].beschreibung)
    );

    /* Zeitpunkt */

    liste->transaktionen[liste->count].zeitpunkt = time(NULL);

    /* Transaktion wurde erfolgreich hinzugefügt */

    liste->count++;

    return 0;
}

int transaktion_bearbeiten(Transaktionsliste *liste) {

    printf("Filtere zunächst nach dem passenden Monat:\n");

    int jahr = get_int("Jahr: ");
    while (jahr < 1900 || jahr > 2100) {
        printf("Ungültiges Jahr.\n");
        jahr = get_int("Jahr: ");
    }

    int monat = get_int("Monat (1-12): ");
    while (monat < 1 || monat > 12) {
        printf("Ungültiger Monat.\n");
        monat = get_int("Monat: ");
    }

    size_t *indices = malloc(liste->count * sizeof(size_t));

    if (indices == NULL) {
        printf("Speicher konnte nicht reserviert werden.\n");
        return 1;
    }
    size_t anzahl = 0;

    printf("\nGefundene Transaktionen für %d/%d:\n\n", monat, jahr);

    for (size_t i = 0; i < liste->count; i++) {
        struct tm *t = localtime(&liste->transaktionen[i].zeitpunkt);
        if (t == NULL) {
            continue;
        }

        int transaktion_jahr = t->tm_year + 1900;
        int transaktion_monat = t->tm_mon + 1;

        if (transaktion_jahr == jahr && transaktion_monat == monat) {

            indices[anzahl] = i;
            printf("%zu. ", anzahl + 1);
            transaktion_print(&liste->transaktionen[i], i);
            printf("\n");
            anzahl++;
        }
    }

    if (anzahl == 0) {
        printf("Keine Transaktionen in diesem Monat gefunden.\n");
        free(indices);
        return 0;
    }

    int auswahl = get_int("Welche Transaktion möchtest du bearbeiten? ");
    while (auswahl < 1 || auswahl > anzahl) {
        printf("Ungültige Auswahl.\n");
        auswahl = get_int("Welche Transaktion möchtest du bearbeiten? ");
    }

    size_t index = indices[auswahl - 1];

    free(indices);

    printf("Ausgewählte Transaktion:\n\n");
    transaktion_print(&liste->transaktionen[index], index);

    printf("\nWas soll angepasst werden?\n");
    printf("1. Betrag\n");
    printf("2. Beschreibung\n");
    printf("3. Transaktionstyp\n");
    printf("4. Kategorie\n");
    printf("5. Abbrechen\n");

    int eingabe = get_int("Auswahl: ");

    while (eingabe < 1 || eingabe > 5) {
        printf("Ungültige Eingabe.\n");
        eingabe = get_int("Auswahl: ");
    }

    switch (eingabe) {
        case 1:
            if (get_betrag("Neuer Betrag: ", &liste->transaktionen[index].betrag_cent) != 0) {
                return 1;
            }
            break;
        case 2:
            get_string(
                "Neue Beschreibung: ",
                liste->transaktionen[index].beschreibung,
                sizeof(liste->transaktionen[index].beschreibung)
            );
            break;
        case 3:
            int typ = get_int("Einnahme (0) oder Ausgabe (1): ");

            while (typ < 0 || typ > 1) {
                printf("Ungültige Eingabe.\n");
                typ = get_int("Einnahme (0) oder Ausgabe (1): ");
            }

            if (typ == 0) {
                liste->transaktionen[index].typ = Einnahme;
            } else {
                liste->transaktionen[index].typ = Ausgabe;
            }

            liste->transaktionen[index].kategorie = get_kategorie(liste->transaktionen[index].typ);
            break;
        case 4:
            liste->transaktionen[index].kategorie = get_kategorie(liste->transaktionen[index].typ);
            break;
        case 5:
            printf("Bearbeitung abgebrochen.\n");
            return 0;
    }

    printf("\nTransaktion erfolgreich bearbeitet.\n");
    return 0;
}

Kategorie get_kategorie(Transaktionstyp typ) {

    printf("Wählen Sie die Kategorie aus: \n");

    if (typ == Einnahme) {

        printf("1. Gehalt\n");
        printf("2. Nebenjob\n");
        printf("3. Sonstiges\n");

        int input = get_int("Kategorie: ");

        while (input < 1 || input > 3) {
            printf("Ungültige Eingabe.\n");
            input = get_int("Kategorie: ");
        }
        
        switch (input) {
            case 1:
                return Gehalt;
            case 2:
                return Nebenjob;
            case 3:
                return Sonstiges;
            default:
                return Sonstiges;
        }

    } else {

        printf("1. Miete\n");
        printf("2. Lebensmittel\n");
        printf("3. Transport\n");
        printf("4. Freizeit\n");
        printf("5. Kleidung\n");
        printf("6. Sonstiges\n");

        int input = get_int("Kategorie: ");

        while (input < 1 || input > 6) {
            printf("Ungültige Eingabe.\n");
            input = get_int("Kategorie: ");
        }

        switch (input) {
            case 1:
                return Miete;
            case 2:
                return Lebensmittel;
            case 3:
                return Transport;
            case 4:
                return Freizeit;
            case 5:
                return Kleidung;
            case 6:
                return Sonstiges;
            default:
                return Sonstiges;
        }
    }
}

int transaktion_loeschen(Transaktionsliste *liste) {

    int korrekt = 0;

    while (!korrekt) {

        int eingabe = get_int("Welche Transaktion soll gelöscht werden? ");

        if (eingabe < 0 || eingabe >= liste->count) {
            printf("Ungültige Eingabe.\n");
        } else {
            korrekt = 1;

            for (size_t i = eingabe; i < liste->count - 1; i++) {
                (liste->transaktionen)[i] = (liste->transaktionen)[i + 1];
            }

            (liste->count)--;

            if (liste->count <= liste->capacity / 2 && liste->capacity > 10) {

                size_t new_capacity = liste->capacity / 2;

                Transaktion *helper = realloc(liste->transaktionen, new_capacity * sizeof(Transaktion));

                if (helper == NULL) {
                    printf("Reallocation failed.\n");
                    return 1;
                }

                liste->transaktionen = helper;
                liste->capacity = new_capacity;
            }
        }
    }

    return 0;
}

int transaktion_suchen(Transaktionsliste *liste) {

    printf("\nEs kann anhand folgender Kriterien gesucht werden:\n");
    printf("1. Betrag\n");
    printf("2. Beschreibung\n");
    printf("3. Transaktionstyp\n");
    printf("4. Kategorie\n");
    printf("5. Datum\n");
    int eingabe = get_int("Nach welchem Kriterium suchen? ");

    while (eingabe < 1 || eingabe > 5) {
        printf("Ungültige Eingabe.\n");
        eingabe = get_int("Nach welchem Kriterium suchen? ");
    }

    int found = 0;
    switch (eingabe) {
        case 1:
            int betrag_cent;

            if (get_betrag("Betrag eingeben: ", &betrag_cent) != 0) {
                return 1;
            }

            for (size_t i = 0; i < liste->count; i++) {
                if (betrag_cent == liste->transaktionen[i].betrag_cent) {
                    found = 1;
                    printf("\nGefundene Transaktionen:\n\n");
                    transaktion_print(&liste->transaktionen[i], i);
                }
            }
            break;
        case 2:
            char beschreibung[100];
            get_string("Beschreibung suchen: ", beschreibung, sizeof(beschreibung));

            for (size_t i = 0; i < liste->count; i++) {
                if (strstr(liste->transaktionen[i].beschreibung, beschreibung) != NULL) {
                    found = 1;
                    printf("Gefundene Transaktionen:\n");
                    printf("\n");
                    transaktion_print(&liste->transaktionen[i], i);
                }
            }
            break;
        case 3:
            int typ = get_int("Einnahme (0) oder Ausgabe (1): ");

            while (typ < 0 || typ > 1) {
                printf("Ungültige Eingabe.\n");
                typ = get_int("Einnahme (0) oder Ausgabe (1): ");
            }

            for (size_t i = 0; i < liste->count; i++) {
                if (liste->transaktionen[i].typ == typ) {
                    found = 1;
                    printf("Gefundene Transaktionen:\n");
                    printf("\n");
                    transaktion_print(&liste->transaktionen[i], i);
                }
            }
            break;
        case 4:
            printf("Kategorien:\n");
            printf("0. Gehalt\n");
            printf("1. Nebenjob\n");
            printf("2. Miete\n");
            printf("3. Lebensmittel\n");
            printf("4. Transport\n");
            printf("5. Freizeit\n");
            printf("6. Kleidung\n");
            printf("7. Sonstiges\n");

            int kategorie = get_int("Kategorie: ");

            while (kategorie < 0 || kategorie > 7) {
                printf("Ungültige Eingabe.\n");
                kategorie = get_int("Kategorie: ");
            }

            for (size_t i = 0; i < liste->count; i++) {
                if (liste->transaktionen[i].kategorie == kategorie) {
                    found = 1;
                    printf("Gefundene Transaktionen:\n");
                    printf("\n");
                    transaktion_print(&liste->transaktionen[i], i);
                }
            }
            break;
        case 5:
            char datum[20];
            char buffer[20];
            get_string("Datum eingeben (YYYY-MM-DD): ", datum, sizeof(datum));

            for (size_t i = 0; i < liste->count; i++) {
                struct tm *t = localtime(&liste->transaktionen[i].zeitpunkt);
                if (t == NULL) {
                    continue;
                }

                strftime(buffer, sizeof(buffer), "%Y-%m-%d", t);
                if (strcmp(buffer, datum) == 0) {
                    found = 1;
                    printf("Gefundene Transaktionen:\n");
                    printf("\n");
                    transaktion_print(&liste->transaktionen[i], i);
                }
            }
            break;
    }

    if (!found) {
        printf("Keine passenden Transaktionen gefunden.\n");
    }

    return 0;
}

void transaktion_print(const Transaktion *transaktion, size_t nummer) {
    printf("\nTransaktion Nummer: %zu\n", nummer);
    printf(
        "Betrag: %d,%02d €\n",
        transaktion->betrag_cent / 100,
        transaktion->betrag_cent % 100
    );
    printf("Beschreibung: %s\n", transaktion->beschreibung);

    if (transaktion->typ == Einnahme) {
        printf("Typ: Einnahme\n");
    } else {
        printf("Typ: Ausgabe\n");
    }

    switch (transaktion->kategorie) {
        case Gehalt:
            printf("Kategorie: Gehalt\n");
            break;
        case Nebenjob:
            printf("Kategorie: Nebenjob\n");
            break;
        case Miete:
            printf("Kategorie: Miete\n");
            break;
        case Lebensmittel:
            printf("Kategorie: Lebensmittel\n");
            break;
        case Transport:
            printf("Kategorie: Transport\n");
            break;
        case Freizeit:
            printf("Kategorie: Freizeit\n");
            break;
        case Kleidung:
            printf("Kategorie: Kleidung\n");
            break;
        case Sonstiges:
            printf("Kategorie: Sonstiges\n");
            break;
    }

    printf("Zeitpunkt: %s", ctime(&transaktion->zeitpunkt));
}

int transaktionen_sortieren(Transaktionsliste *liste) {

    if (liste->count == 0) {
        printf("Es sind keine Transaktionen vorhanden.\n");
        return 1;
    }

    printf("Nach welchem Kriterium soll sortiert werden?\n");
    printf("1. Betrag\n");
    printf("2. Datum\n");
    printf("3. Beschreibung\n");
    printf("4. Kategorie\n");
    printf("5. Transaktionstyp\n");

    int typ = get_int("Sortieren nach: ");
    while (typ < 1 || typ > 5) {
        printf("Ungültige Eingabe.\n");
        typ = get_int("Sortieren nach: ");
    }

    printf("Aufsteigend oder absteigend sortieren?\n");
    printf("1. Aufsteigend\n");
    printf("2. Absteigend\n");

    int art = get_int("Eingabe: ");
    while (art < 1 || art > 2) {
        printf("Ungültige Eingabe.\n");
        art = get_int("Eingabe: ");
    }

    int (*vergleich)(const void *, const void *);

    switch (typ) {
        case 1:
            vergleich = vergleich_betrag;
            break;

        case 2:
            vergleich = vergleich_datum;
            break;

        case 3:
            vergleich = vergleich_beschreibung;
            break;

        case 4:
            vergleich = vergleich_kategorie;
            break;

        case 5:
            vergleich = vergleich_typ;
            break;
    }

    qsort(
        liste->transaktionen,
        liste->count,
        sizeof(Transaktion),
        vergleich
    );

    if (art == 2) {
        for (size_t i = 0; i < liste->count / 2; i++) {
            Transaktion temp = liste->transaktionen[i];
            liste->transaktionen[i] = liste->transaktionen[liste->count - 1 - i];
            liste->transaktionen[liste->count - 1 - i] = temp;
        }
    }

    printf("Transaktionen erfolgreich sortiert.\n");

    return 0;
}

int transaktionen_speichern(Transaktionsliste *liste) {

    FILE *file = fopen("transactions.tmp", "w");

    if (file == NULL) {
        printf("Fehler beim Öffnen der Datei.\n");
        return 1;
    }

    if (fprintf(file, "betrag;beschreibung;typ;kategorie;zeitpunkt\n") < 0) {
        fclose(file);
        return 1;
    }

    for (size_t i = 0; i < liste->count; i++) {

        if (fprintf(file,
            "%d;%s;%d;%d;%lld\n",
            liste->transaktionen[i].betrag_cent,
            liste->transaktionen[i].beschreibung,
            liste->transaktionen[i].typ,
            liste->transaktionen[i].kategorie,
            (long long)liste->transaktionen[i].zeitpunkt
        ) < 0) {
            fclose(file);
            return 1;
        }
    }

    if (fclose(file) == EOF) {
        return 1;
    }

    if (remove("transactions.csv") != 0) {
        /* Datei existiert möglicherweise nicht */
    }

    if (rename("transactions.tmp", "transactions.csv") != 0) {
        printf("Fehler beim Umbenennen der temporären Datei.\n");
        return 1;
    }

    return 0;
}

int transaktionen_laden(Transaktionsliste *liste) {

    FILE *file = fopen("transactions.csv", "r");

    if (file == NULL) {
        return 0;
    }

    char content[1024];

    /* Kopfzeile überspringen */

    if (fgets(content, sizeof(content), file) == NULL) {
        fclose(file);
        return 0;
    }

    while (fgets(content, sizeof(content), file)) {

        content[strcspn(content, "\n")] = '\0';

        /* Kapazität prüfen */

        if (liste->count >= liste->capacity) {

            size_t new_capacity = liste->capacity * 2;

            Transaktion *helper = realloc(liste->transaktionen, new_capacity * sizeof(Transaktion));

            if (helper == NULL) {
                printf("Reallocation failed.\n");
                fclose(file);
                return 1;
            }

            liste->transaktionen = helper;
            liste->capacity = new_capacity;
        }

        Transaktion *transaktion = &liste->transaktionen[liste->count];

        char *token;
        char *endptr;

        /* Betrag */

        token = strtok(content, ";");

        if (token == NULL) {
            continue;
        }

        long betrag = strtol(token, &endptr, 10);

        if (endptr == token || *endptr != '\0' ||
            betrag < 0 || betrag > INT_MAX) {
            printf("Ungültiger Betrag in CSV-Datei.\n");
            continue;
        }

        transaktion->betrag_cent = (int)betrag;

        /* Beschreibung */

        token = strtok(NULL, ";");

        if (token == NULL) {
            continue;
        }

        strncpy(
            liste->transaktionen[liste->count].beschreibung,
            token,
            sizeof(liste->transaktionen[liste->count].beschreibung) - 1
        );

        liste->transaktionen[liste->count].beschreibung[
            sizeof(liste->transaktionen[liste->count].beschreibung) - 1
        ] = '\0';

        /* Transaktionstyp */

        token = strtok(NULL, ";");

        if (token == NULL) {
            continue;
        }

        long typ = strtol(token, &endptr, 10);

        if (endptr == token || *endptr != '\0' ||
            typ < Einnahme || typ > Ausgabe) {
            printf("Ungültiger Transaktionstyp in CSV-Datei.\n");
            continue;
        }

        transaktion->typ = (Transaktionstyp)typ;

        /* Kategorie */

        token = strtok(NULL, ";");

        token = strtok(NULL, ";");

        if (token == NULL) {
            continue;
        }

        long kategorie = strtol(token, &endptr, 10);

        if (endptr == token || *endptr != '\0' ||
            kategorie < Gehalt || kategorie > Sonstiges) {
            printf("Ungültige Kategorie in CSV-Datei.\n");
            continue;
        }

        transaktion->kategorie = (Kategorie)kategorie;

        /* Zeitpunkt */

        token = strtok(NULL, ";");

        if (token == NULL) {
            continue;
        }

        long long zeitpunkt = strtoll(token, &endptr, 10);

        if (endptr == token || *endptr != '\0') {
            printf("Ungültiger Zeitpunkt in CSV-Datei.\n");
            continue;
        }

        transaktion->zeitpunkt = (time_t)zeitpunkt;

        /* Transaktion erfolgreich geladen */

        liste->count++;
    }

    if (ferror(file)) {
        fclose(file);
        return 1;
    }

    if (fclose(file) == EOF) {
        return 1;
    }

    return 0;
}