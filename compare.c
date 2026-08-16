#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "transaction.h"

int vergleich_betrag(const void *a, const void *b) {
    const Transaktion *valA = a;
    const Transaktion *valB = b;

    if (valA->betrag_cent < valB->betrag_cent) return -1;
    if (valA->betrag_cent > valB->betrag_cent) return 1;
    return 0;
}

int vergleich_datum(const void *a, const void *b) {
    const Transaktion *valA = a;
    const Transaktion *valB = b;

    if (valA->zeitpunkt < valB->zeitpunkt) return -1;
    if (valA->zeitpunkt > valB->zeitpunkt) return 1;
    return 0;
}

int vergleich_beschreibung(const void *a, const void *b) {
    const Transaktion *valA = a;
    const Transaktion *valB = b;

    return strcmp(valA->beschreibung, valB->beschreibung);
}

int vergleich_kategorie(const void *a, const void *b) {
    const Transaktion *valA = a;
    const Transaktion *valB = b;

    if (valA->kategorie < valB->kategorie) return -1;
    if (valA->kategorie > valB->kategorie) return 1;
    return 0;
}

int vergleich_typ(const void *a, const void *b) {
    const Transaktion *valA = a;
    const Transaktion *valB = b;

    if (valA->typ < valB->typ) return -1;
    if (valA->typ > valB->typ) return 1;
    return 0;
}