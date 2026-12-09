#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME 32

#define USPJEH 0
#define GRESKA_ALOKACIJE -1

struct _direktorij;
typedef struct _direktorij* Pozicija;
typedef struct _direktorij {
	char name[MAX_NAME];
	Pozicija parent;   // roditelj (za "cd..")
	Pozicija child;    // prvo dijete (head liste podirektorija)
	Pozicija next;     // sljedeci direktorij na istoj razini
} Direktorij;

Pozicija napraviDirektorij(const char* name, Pozicija parent);
int md(Pozicija trenutni, const char* name);
Pozicija cdDir(Pozicija trenutni, const char* name);
Pozicija cdNazad(Pozicija trenutni);
int dir(Pozicija trenutni);
void ispisiPutanju(Pozicija trenutni);
void obrisiStablo(Pozicija p);
void ispisiIzbornik(Pozicija trenutni);
void ocistiBuffer(void);

int main(void)
{
	Pozicija root = napraviDirektorij("C:", NULL);
	Pozicija trenutni = root;
	char name[MAX_NAME] = { 0 };
	int izbor = 0;

	if (root == NULL) return GRESKA_ALOKACIJE;

	do {
		ispisiIzbornik(trenutni);

		if (scanf("%d", &izbor) != 1) {
			printf("Neispravan unos.\n");
			ocistiBuffer();
			izbor = 0;
			continue;
		}

		switch (izbor) {
		case 1:
			printf("md ");
			if (scanf("%31s", name) != 1) break;
			if (md(trenutni, name) == GRESKA_ALOKACIJE) {
				printf("Greska pri alokaciji memorije.\n");
				obrisiStablo(root);
				return GRESKA_ALOKACIJE;
			}
			break;
		case 2:
			printf("cd ");
			if (scanf("%31s", name) != 1) break;
			trenutni = cdDir(trenutni, name);
			break;
		case 3:
			trenutni = cdNazad(trenutni);
			break;
		case 4:
			dir(trenutni);
			break;
		case 5:
			printf("Izlaz iz programa.\n");
			break;
		default:
			printf("Nepoznata opcija, odaberite 1-5.\n");
			break;
		}
	} while (izbor != 5);

	obrisiStablo(root);

	return USPJEH;
}

Pozicija napraviDirektorij(const char* name, Pozicija parent)
{
	Pozicija novi = (Pozicija)malloc(sizeof(Direktorij));

	if (novi == NULL) return NULL;

	strncpy(novi->name, name, MAX_NAME - 1);
	novi->name[MAX_NAME - 1] = '\0';
	novi->parent = parent;
	novi->child = NULL;
	novi->next = NULL;

	return novi;
}

// md - novi direktorij se dodaje na kraj liste podirektorija trenutnog direktorija
int md(Pozicija trenutni, const char* name)
{
	Pozicija q = trenutni->child;
	Pozicija zadnji = NULL;
	Pozicija novi = NULL;

	while (q != NULL) {
		if (strcmp(q->name, name) == 0) {
			printf("Direktorij '%s' vec postoji.\n", name);
			return USPJEH;
		}
		zadnji = q;
		q = q->next;
	}

	novi = napraviDirektorij(name, trenutni);
	if (novi == NULL) return GRESKA_ALOKACIJE;

	if (zadnji == NULL) trenutni->child = novi;
	else zadnji->next = novi;

	printf("Kreiran direktorij '%s'.\n", name);
	return USPJEH;
}

// cd dir - ulazak u podirektorij
Pozicija cdDir(Pozicija trenutni, const char* name)
{
	Pozicija q = trenutni->child;

	while (q != NULL && strcmp(q->name, name) != 0)
		q = q->next;

	if (q == NULL) {
		printf("Direktorij '%s' ne postoji.\n", name);
		return trenutni;
	}

	return q;
}

// cd.. - povratak u roditelja
Pozicija cdNazad(Pozicija trenutni)
{
	if (trenutni->parent == NULL) {
		printf("Vec ste u korijenskom direktoriju.\n");
		return trenutni;
	}

	return trenutni->parent;
}

// dir - ispis sadrzaja trenutnog direktorija
int dir(Pozicija trenutni)
{
	Pozicija q = trenutni->child;

	printf("Sadrzaj direktorija - ");
	ispisiPutanju(trenutni);
	printf("\n");

	if (q == NULL) {
		printf("  (prazno)\n");
		return USPJEH;
	}

	while (q != NULL) {
		printf("  <DIR>  %s\n", q->name);
		q = q->next;
	}

	return USPJEH;
}

// ispis putanje od korijena do trenutnog direktorija, npr. C:\Dir1\Dir2
void ispisiPutanju(Pozicija trenutni)
{
	if (trenutni->parent != NULL) {
		ispisiPutanju(trenutni->parent);
		printf("\\");
	}
	printf("%s", trenutni->name);
}

// brise direktorij, svu njegovu djecu i sve na istoj razini
void obrisiStablo(Pozicija p)
{
	if (p == NULL) return;

	obrisiStablo(p->child);
	obrisiStablo(p->next);
	free(p);
}

void ispisiIzbornik(Pozicija trenutni)
{
	printf("\n");
	ispisiPutanju(trenutni);
	printf(">\n");
	printf("1 - md\n");
	printf("2 - cd dir\n");
	printf("3 - cd..\n");
	printf("4 - dir\n");
	printf("5 - izlaz\n");
	printf("Odabir: ");
}

void ocistiBuffer(void)
{
	int c;
	while ((c = getchar()) != '\n' && c != EOF);
}