#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <time.h>

typedef enum {
    Einnahme,
    Ausgabe
} Transaktionstyp;

typedef enum {
    Gehalt,
    Nebenjob,
    Miete,
    Lebensmittel,
    Transport,
    Freizeit,
    Kleidung,
    Sonstiges
} Kategorie;

typedef struct {
    int betrag_cent;
    char beschreibung[100];
    Transaktionstyp typ;
    Kategorie kategorie;
    time_t zeitpunkt;
} Transaktion;

typedef struct {
    Transaktion *transaktionen;
    size_t count;
    size_t capacity;
} Transaktionsliste;

int transaktionsliste_initialisieren(Transaktionsliste *liste);
void transaktionsliste_freigeben(Transaktionsliste *liste);

void transaktionen_anzeigen(Transaktionsliste *liste);
int transaktion_buchen(Transaktionsliste *liste);
int transaktion_bearbeiten(Transaktionsliste *liste);
Kategorie get_kategorie(Transaktionstyp typ);
int transaktion_loeschen(Transaktionsliste *liste);

int transaktion_suchen(Transaktionsliste *liste);
void transaktion_print(const Transaktion *transaktion, size_t nummer);
int transaktionen_sortieren(Transaktionsliste *liste);

int transaktionen_speichern(Transaktionsliste *liste);
int transaktionen_laden(Transaktionsliste *liste);

#endif