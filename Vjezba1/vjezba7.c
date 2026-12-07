#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DULJINA_IMENA 50

typedef struct _mapa* MapaPtr;
typedef struct _mapa {
    char ime[DULJINA_IMENA];
    MapaPtr brat;
    MapaPtr prvoDijete;
} Mapa;

typedef struct _stog* StogPtr;
typedef struct _stog {
    MapaPtr mapa;
    StogPtr sljedeci;
} Stog;

MapaPtr stvoriMapu(const char* ime);
void napraviMapu(MapaPtr trenutna, const char* ime);
MapaPtr udiUMapu(MapaPtr trenutna, StogPtr vrhStoga, const char* ime);
int stavi(StogPtr vrh, MapaPtr m);
MapaPtr idiGore(MapaPtr trenutna, StogPtr vrhStoga);
MapaPtr skini(StogPtr vrh);
void ispisiMape(MapaPtr trenutna, int razina);
void oslobodiStog(StogPtr vrh);
void oslobodiStablo(MapaPtr korijen);

int main() {
    MapaPtr korijen = stvoriMapu("Strukture podataka");
    if (!korijen) return 1;

    Stog vrhStoga = { NULL, NULL };
    MapaPtr trenutna = korijen;
    int izbor;
    char unos[DULJINA_IMENA];

    do {
        printf("\n--- Trenutni direktorij: %s ---\n", trenutna->ime);
        printf("Upisi broj od 1 do 5:\n");
        printf("1 - md naziv\n");
        printf("2 - cd naziv\n");
        printf("3 - cd..\n");
        printf("4 - dir\n");
        printf("5 - izlaz\n");
        printf("Odabir: ");

        if (scanf("%d", &izbor) != 1) {
            while (getchar() != '\n');
            izbor = 0;
        }

        switch (izbor) {
        case 1:
            printf("Unesite naziv direktorija: ");
            scanf("%49s", unos);
            napraviMapu(trenutna, unos);
            break;
        case 2:
            printf("Unesite naziv direktorija: ");
            scanf("%49s", unos);
            trenutna = udiUMapu(trenutna, &vrhStoga, unos);
            break;
        case 3:
            trenutna = idiGore(trenutna, &vrhStoga);
            break;
        case 4:
            printf("\nSadrzaj [%s]:\n", trenutna->ime);
            if (trenutna->prvoDijete == NULL) {
                printf("  (prazno)\n");
            }
            else {
                ispisiMape(trenutna, 1);
            }
            break;
        case 5:
            oslobodiStog(&vrhStoga);
            oslobodiStablo(korijen);
            printf("Memorija oslobodena. Izlaz.\n");
            break;
        default:
            printf("Nepoznata naredba!\n");
        }
    } while (izbor != 5);

    return 0;
}

MapaPtr stvoriMapu(const char* ime) {
    MapaPtr nova = (MapaPtr)malloc(sizeof(Mapa));
    if (!nova) {
        printf("Greska pri alokaciji memorije!\n");
        return NULL;
    }
    strcpy(nova->ime, ime);
    nova->brat = NULL;
    nova->prvoDijete = NULL;
    return nova;
}

void napraviMapu(MapaPtr trenutna, const char* ime) {
    MapaPtr prethodna = NULL;
    MapaPtr pom = trenutna->prvoDijete;

    while (pom != NULL && strcmp(pom->ime, ime) < 0) {
        prethodna = pom;
        pom = pom->brat;
    }

    if (pom != NULL && strcmp(pom->ime, ime) == 0) {
        printf("Direktorij '%s' vec postoji!\n", ime);
        return;
    }

    MapaPtr nova = stvoriMapu(ime);
    if (!nova) return;

    if (prethodna == NULL) {
        nova->brat = trenutna->prvoDijete;
        trenutna->prvoDijete = nova;
    }
    else {
        nova->brat = pom;
        prethodna->brat = nova;
    }
}

MapaPtr udiUMapu(MapaPtr trenutna, StogPtr vrhStoga, const char* ime) {
    MapaPtr pom = trenutna->prvoDijete;
    while (pom != NULL) {
        if (strcmp(pom->ime, ime) == 0) {
            stavi(vrhStoga, trenutna);
            return pom;
        }
        pom = pom->brat;
    }
    printf("Direktorij '%s' nije pronaden!\n", ime);
    return trenutna;
}

int stavi(StogPtr vrh, MapaPtr m) {
    StogPtr noviEl = (StogPtr)malloc(sizeof(Stog));
    if (!noviEl) return -1;

    noviEl->mapa = m;
    noviEl->sljedeci = vrh->sljedeci;
    vrh->sljedeci = noviEl;
    return 0;
}

MapaPtr idiGore(MapaPtr trenutna, StogPtr vrhStoga) {
    MapaPtr roditelj = skini(vrhStoga);
    if (roditelj == NULL) {
        printf("Vec ste u korijenskom direktoriju!\n");
        return trenutna;
    }
    return roditelj;
}

MapaPtr skini(StogPtr vrh) {
    if (vrh->sljedeci == NULL) {
        return NULL;
    }
    StogPtr pom = vrh->sljedeci;
    MapaPtr m = pom->mapa;
    vrh->sljedeci = pom->sljedeci;
    free(pom);
    return m;
}

void ispisiMape(MapaPtr trenutna, int razina) {
    MapaPtr podmapa = NULL;
    if (trenutna->prvoDijete != NULL) {
        podmapa = trenutna->prvoDijete;
        while (podmapa != NULL) {
            for (int k = 0; k < razina; k++) {
                printf("  ");
            }
            printf("%s\n", podmapa->ime);
            ispisiMape(podmapa, razina + 1);
            podmapa = podmapa->brat;
        }
    }
}

void oslobodiStog(StogPtr vrh) {
    while (vrh->sljedeci != NULL) {
        skini(vrh);
    }
}

void oslobodiStablo(MapaPtr korijen) {
    if (korijen == NULL) return;
    oslobodiStablo(korijen->prvoDijete);
    oslobodiStablo(korijen->brat);
    free(korijen);
}
