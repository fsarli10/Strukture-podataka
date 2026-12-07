#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DULJINA_RETKA 256
#define DULJINA_NAZIVA 64
#define DULJINA_DATUMA 11

typedef struct _artikl* ArtiklPtr;
typedef struct _artikl {
    char naziv[DULJINA_NAZIVA];
    int kolicina;
    double cijena;
    ArtiklPtr sljedeci;
} Artikl;

typedef struct _racun* RacunPtr;
typedef struct _racun {
    char datum[DULJINA_DATUMA];
    Artikl artikli;
    RacunPtr sljedeci;
} Racun;

int ucitajRacune(RacunPtr glava, const char* glavnaDatoteka);
int ucitajRacun(RacunPtr glava, const char* imeDatoteke);
RacunPtr noviRacun(const char* datum);
int umetniRacun(RacunPtr glava, RacunPtr racun);
ArtiklPtr noviArtikl(const char* naziv, int kolicina, double cijena);
int umetniArtikl(ArtiklPtr glava, ArtiklPtr artikl);
int spojiArtikle(ArtiklPtr odrediste, ArtiklPtr izvor);
void upitZaArtikl(RacunPtr glava);
void oslobodiSve(RacunPtr glava);

int main() {
    Racun glavaRacuna;
    glavaRacuna.datum[0] = '\0';
    glavaRacuna.artikli.sljedeci = NULL;
    glavaRacuna.sljedeci = NULL;

    if (ucitajRacune(&glavaRacuna, "racuni.txt") != 0) {
        printf("Greska pri citanju datoteke racuni.txt!\n");
        return 1;
    }

    upitZaArtikl(&glavaRacuna);
    oslobodiSve(&glavaRacuna);

    return 0;
}

int ucitajRacune(RacunPtr glava, const char* glavnaDatoteka) {
    char imeDatoteke[DULJINA_NAZIVA];
    FILE* dat = fopen(glavnaDatoteka, "r");
    if (!dat) {
        return -1;
    }

    while (fscanf(dat, " %63s", imeDatoteke) == 1) {
        if (ucitajRacun(glava, imeDatoteke) != 0) {
            printf("Upozorenje: Nije moguce otvoriti datoteku %s\n", imeDatoteke);
        }
    }

    fclose(dat);
    return 0;
}

int ucitajRacun(RacunPtr glava, const char* imeDatoteke) {
    char datum[DULJINA_DATUMA];
    char redak[DULJINA_RETKA];
    char nazivArtikla[DULJINA_NAZIVA];
    int kol = 0;
    double cij = 0.0;
    RacunPtr racun = NULL;
    FILE* dat = fopen(imeDatoteke, "r");

    if (!dat) {
        return -1;
    }

    if (fscanf(dat, " %10s", datum) != 1) {
        fclose(dat);
        return -1;
    }

    racun = noviRacun(datum);
    if (!racun) {
        fclose(dat);
        return -1;
    }

    fgets(redak, sizeof(redak), dat);

    while (fgets(redak, sizeof(redak), dat)) {
        if (sscanf(redak, " %63[^,], %d, %lf", nazivArtikla, &kol, &cij) == 3) {
            ArtiklPtr artikl = noviArtikl(nazivArtikla, kol, cij);
            if (artikl) {
                umetniArtikl(&racun->artikli, artikl);
            }
        }
    }

    fclose(dat);
    umetniRacun(glava, racun);
    return 0;
}

RacunPtr noviRacun(const char* datum) {
    RacunPtr novi = (RacunPtr)malloc(sizeof(Racun));
    if (!novi) {
        return NULL;
    }
    strcpy(novi->datum, datum);
    novi->artikli.sljedeci = NULL;
    novi->sljedeci = NULL;
    return novi;
}

int umetniRacun(RacunPtr glava, RacunPtr racun) {
    RacunPtr pom = glava;

    while (pom->sljedeci != NULL && strcmp(pom->sljedeci->datum, racun->datum) < 0) {
        pom = pom->sljedeci;
    }

    if (pom->sljedeci != NULL && strcmp(pom->sljedeci->datum, racun->datum) == 0) {
        spojiArtikle(&pom->sljedeci->artikli, &racun->artikli);
        free(racun);
        return 0;
    }

    racun->sljedeci = pom->sljedeci;
    pom->sljedeci = racun;
    return 0;
}

ArtiklPtr noviArtikl(const char* naziv, int kolicina, double cijena) {
    ArtiklPtr novi = (ArtiklPtr)malloc(sizeof(Artikl));
    if (!novi) {
        return NULL;
    }
    strcpy(novi->naziv, naziv);
    novi->kolicina = kolicina;
    novi->cijena = cijena;
    novi->sljedeci = NULL;
    return novi;
}

int umetniArtikl(ArtiklPtr glava, ArtiklPtr artikl) {
    ArtiklPtr pom = glava;

    while (pom->sljedeci != NULL && strcmp(pom->sljedeci->naziv, artikl->naziv) < 0) {
        pom = pom->sljedeci;
    }

    if (pom->sljedeci != NULL &&
        strcmp(pom->sljedeci->naziv, artikl->naziv) == 0 &&
        pom->sljedeci->cijena == artikl->cijena) {
        pom->sljedeci->kolicina += artikl->kolicina;
        free(artikl);
        return 0;
    }

    artikl->sljedeci = pom->sljedeci;
    pom->sljedeci = artikl;
    return 0;
}

int spojiArtikle(ArtiklPtr odrediste, ArtiklPtr izvor) {
    ArtiklPtr pom = izvor->sljedeci;
    while (pom != NULL) {
        ArtiklPtr iduci = pom->sljedeci;
        pom->sljedeci = NULL;
        umetniArtikl(odrediste, pom);
        pom = iduci;
    }
    izvor->sljedeci = NULL;
    return 0;
}

void upitZaArtikl(RacunPtr glava) {
    char trazeni[DULJINA_NAZIVA];
    char odDatuma[DULJINA_DATUMA];
    char doDatuma[DULJINA_DATUMA];
    int ukupnaKolicina = 0;
    double ukupnoNovca = 0.0;
    RacunPtr r = glava->sljedeci;

    printf("Unesite naziv artikla: ");
    scanf(" %63[^\n]", trazeni);

    printf("Unesite pocetni datum (YYYY-MM-DD): ");
    scanf(" %10s", odDatuma);

    printf("Unesite zavrsni datum (YYYY-MM-DD): ");
    scanf(" %10s", doDatuma);

    while (r != NULL) {
        if (strcmp(r->datum, odDatuma) >= 0 && strcmp(r->datum, doDatuma) <= 0) {
            ArtiklPtr a = r->artikli.sljedeci;
            while (a != NULL) {
                int usporedba = strcmp(a->naziv, trazeni);
                if (usporedba == 0) {
                    ukupnaKolicina += a->kolicina;
                    ukupnoNovca += a->kolicina * a->cijena;
                }
                else if (usporedba > 0) {
                    break;
                }
                a = a->sljedeci;
            }
        }
        else if (strcmp(r->datum, doDatuma) > 0) {
            break;
        }
        r = r->sljedeci;
    }

    printf("\nRezultati za artikl '%s' (%s do %s):\n", trazeni, odDatuma, doDatuma);
    printf("Ukupna kupljena kolicina: %d\n", ukupnaKolicina);
    printf("Ukupno potroseno novca: %.2lf\n", ukupnoNovca);
}

void oslobodiSve(RacunPtr glava) {
    RacunPtr r = glava->sljedeci;
    while (r != NULL) {
        ArtiklPtr a = r->artikli.sljedeci;
        RacunPtr brisiRacun = r;

        while (a != NULL) {
            ArtiklPtr brisiArtikl = a;
            a = a->sljedeci;
            free(brisiArtikl);
        }

        r = r->sljedeci;
        free(brisiRacun);
    }
    glava->sljedeci = NULL;
}
