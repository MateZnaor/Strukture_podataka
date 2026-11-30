#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAZIV 50
#define MAX_LINE 256
#define DATUM_LEN 11

struct _Artikl;
typedef struct _Artikl* ArtiklPos;
typedef struct _Artikl {
    char naziv[MAX_NAZIV];
    int kolicina;
    double cijena;
    ArtiklPos next;
} Artikl;

struct _Racun;
typedef struct _Racun* RacunPos;
typedef struct _Racun {
    char datum[DATUM_LEN];      
    Artikl artikli;             
    RacunPos next;
} Racun;



void trimRight(char* s)
{
    int len = (int)strlen(s);
    while (len > 0 && (s[len - 1] == ' ' || s[len - 1] == '\n' || s[len - 1] == '\r' || s[len - 1] == '\t'))
        s[--len] = '\0';
}


int provjeriDatum(const char* datum)
{
    int g, m, d;
    if (strlen(datum) != 10 || sscanf(datum, "%4d-%2d-%2d", &g, &m, &d) != 3)
        return -1;
    if (m < 1 || m > 12 || d < 1 || d > 31)
        return -1;
    return 0;
}



ArtiklPos createArtikl(const char* naziv, int kolicina, double cijena)
{
    ArtiklPos newA = (ArtiklPos)malloc(sizeof(Artikl));
    if (newA == NULL) {
        printf("Greska pri alokaciji memorije.\n");
        return NULL;
    }
    strcpy(newA->naziv, naziv);
    newA->kolicina = kolicina;
    newA->cijena = cijena;
    newA->next = NULL;
    return newA;
}


int insertArtiklSorted(ArtiklPos head, const char* naziv, int kolicina, double cijena)
{
    ArtiklPos q = head;
    ArtiklPos newA = createArtikl(naziv, kolicina, cijena);
    if (newA == NULL)
        return -1;

    while (q->next != NULL && strcmp(q->next->naziv, naziv) < 0)
        q = q->next;

    newA->next = q->next;
    q->next = newA;
    return 0;
}

void freeArtikli(ArtiklPos head)
{
    ArtiklPos temp;
    while (head->next != NULL) {
        temp = head->next;
        head->next = temp->next;
        free(temp);
    }
}




RacunPos createRacun(const char* datum)
{
    RacunPos newR = (RacunPos)malloc(sizeof(Racun));
    if (newR == NULL) {
        printf("Greska pri alokaciji memorije.\n");
        return NULL;
    }
    strcpy(newR->datum, datum);
    newR->artikli.naziv[0] = '\0';
    newR->artikli.kolicina = 0;
    newR->artikli.cijena = 0;
    newR->artikli.next = NULL;
    newR->next = NULL;
    return newR;
}


void insertRacunSorted(RacunPos head, RacunPos newR)
{
    RacunPos q = head;

    while (q->next != NULL && strcmp(q->next->datum, newR->datum) <= 0)
        q = q->next;

    newR->next = q->next;
    q->next = newR;
}


int readRacun(RacunPos head, const char* filename)
{
    FILE* fp = fopen(filename, "r");
    char line[MAX_LINE];
    char datum[DATUM_LEN];
    char naziv[MAX_NAZIV];
    int kolicina;
    double cijena;
    RacunPos newR = NULL;

    if (fp == NULL) {
        printf("Datoteku \"%s\" nije moguce otvoriti.\n", filename);
        return -1;
    }

    if (fgets(line, MAX_LINE, fp) == NULL || sscanf(line, " %10s", datum) != 1 || provjeriDatum(datum) != 0) {
        printf("Greska: neispravan datum u datoteci \"%s\".\n", filename);
        fclose(fp);
        return -1;
    }

    newR = createRacun(datum);
    if (newR == NULL) {
        fclose(fp);
        return -1;
    }


    while (fgets(line, MAX_LINE, fp) != NULL) {
        trimRight(line);
        if (line[0] == '\0')
            continue;  

        if (sscanf(line, " %49[^,], %d, %lf", naziv, &kolicina, &cijena) != 3) {
            printf("Upozorenje: preskacem neispravan red u \"%s\": %s\n", filename, line);
            continue;
        }
        trimRight(naziv);

        if (insertArtiklSorted(&newR->artikli, naziv, kolicina, cijena) != 0) {
            freeArtikli(&newR->artikli);
            free(newR);
            fclose(fp);
            return -1;
        }
    }

    fclose(fp);
    insertRacunSorted(head, newR);
    return 0;
}

/* cita racuni.txt i za svaki naziv datoteke ucitava racun */
int readAll(RacunPos head, const char* filename)
{
    FILE* fp = fopen(filename, "r");
    char line[MAX_LINE];

    if (fp == NULL) {
        printf("Datoteku \"%s\" nije moguce otvoriti.\n", filename);
        return -1;
    }

    while (fgets(line, MAX_LINE, fp) != NULL) {
        trimRight(line);
        if (line[0] == '\0')
            continue;

        if (readRacun(head, line) != 0)
            printf("Racun \"%s\" nije ucitan.\n", line);
    }

    fclose(fp);
    return 0;
}

void printRacuni(RacunPos head)
{
    RacunPos r = head->next;
    ArtiklPos a;

    if (r == NULL) {
        printf("Lista racuna je prazna.\n");
        return;
    }

    while (r != NULL) {
        printf("\nRacun %s:\n", r->datum);
        for (a = r->artikli.next; a != NULL; a = a->next)
            printf("\t%-20s %4d x %8.2f\n", a->naziv, a->kolicina, a->cijena);
        r = r->next;
    }
}

void freeRacuni(RacunPos head)
{
    RacunPos temp;
    while (head->next != NULL) {
        temp = head->next;
        head->next = temp->next;
        freeArtikli(&temp->artikli);
        free(temp);
    }
}




int upit(RacunPos head, const char* naziv, const char* od, const char* doDatum, double* ukupno, int* kolicina)
{
    RacunPos r;
    ArtiklPos a;

    *ukupno = 0;
    *kolicina = 0;

    for (r = head->next; r != NULL; r = r->next) {
        if (strcmp(r->datum, od) < 0)
            continue;
        if (strcmp(r->datum, doDatum) > 0)
            break;     

        for (a = r->artikli.next; a != NULL; a = a->next) {
            int cmp = strcmp(a->naziv, naziv);
            if (cmp == 0) {
                *kolicina += a->kolicina;
                *ukupno += a->kolicina * a->cijena;
            }
            else if (cmp > 0) {
                break;  
            }
        }
    }

    return 0;
}


int main(void)
{
    Racun head = { .datum = { 0 }, .artikli = { .naziv = { 0 }, .kolicina = 0, .cijena = 0, .next = NULL }, .next = NULL };
    char naziv[MAX_NAZIV];
    char od[DATUM_LEN], doDatum[DATUM_LEN];
    double ukupno;
    int kolicina;

    if (readAll(&head, "racuni.txt") != 0)
        return -1;

    printRacuni(&head);

    do
    {
        printf("\nUnesite naziv artikla (ili e/E za izlaz): ");
        if (scanf(" %49[^\n]", naziv) != 1)
            break;
        trimRight(naziv);

        if (strcmp(naziv, "e") == 0 || strcmp(naziv, "E") == 0)
            break;

        printf("Unesite pocetni datum (YYYY-MM-DD): ");
        scanf(" %10s", od);
        printf("Unesite krajnji datum (YYYY-MM-DD): ");
        scanf(" %10s", doDatum);

        if (provjeriDatum(od) != 0 || provjeriDatum(doDatum) != 0) {
            printf("Neispravan format datuma.\n");
            continue;
        }

        if (strcmp(od, doDatum) > 0) {
            printf("Pocetni datum je nakon krajnjeg.\n");
            continue;
        }

        upit(&head, naziv, od, doDatum, &ukupno, &kolicina);

        if (kolicina == 0)
            printf("Artikl \"%s\" nije kupljen u razdoblju %s - %s.\n", naziv, od, doDatum);
        else
            printf("Artikl \"%s\" (%s - %s): kupljeno %d kom, ukupno potroseno %.2f EUR.\n",
                naziv, od, doDatum, kolicina, ukupno);

    } while (1);

    freeRacuni(&head);
    return 0;
}