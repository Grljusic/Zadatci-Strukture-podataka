#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE 1024
#define DUZINA_NAZIVA 50
#define DUZINA_DATUMA 11   /* YYYY-MM-DD + '\0' */

#define OK 0
#define GRESKA_OTVARANJA -1
#define GRESKA_MALLOC -2
#define GRESKA_UNOS -3

struct artikl;
typedef struct artikl* ArtiklPozicija;
typedef struct artikl {
	char naziv[DUZINA_NAZIVA];
	int kolicina;
	double cijena;
	ArtiklPozicija next;
} Artikl;

struct racun;
typedef struct racun* RacunPozicija;
typedef struct racun {
	char datum[DUZINA_DATUMA];
	Artikl headArtikl;       /* prazan head čvor liste artikala */
	RacunPozicija next;
} Racun;

int dodajArtikl(ArtiklPozicija head, ArtiklPozicija noviArtikl);
int dodajRacun(RacunPozicija head, RacunPozicija noviRacun);
int citajRacun(const char* imeDatoteke, RacunPozicija headRacun);
int ispisiArtikle(ArtiklPozicija prvi);
int ispisiRacune(RacunPozicija prvi);
int potrosnjaArtikla(RacunPozicija prvi, const char* traziniArtikl,
	const char* datumOd, const char* datumDo,
	double* ukupnoNovca, int* ukupnoKomada);
int obrisiArtikle(ArtiklPozicija head);
int obrisiRacune(RacunPozicija head);

int main()
{
	Racun headRacun = { .datum = {0}, .headArtikl = {0}, .next = NULL };
	char red[MAX_LINE] = { 0 };
	char traziniArtikl[MAX_LINE] = { 0 };
	char datumOd[MAX_LINE] = { 0 };
	char datumDo[MAX_LINE] = { 0 };
	double ukupnoNovca = 0.0;
	int ukupnoKomada = 0;
	FILE* datoteka = NULL;

	datoteka = fopen("racuni.txt", "r");
	if (datoteka == NULL) {
		printf("Datoteka racuni.txt se ne moze otvoriti.\n");
		return GRESKA_OTVARANJA;
	}

	while (fgets(red, MAX_LINE, datoteka) != NULL) {
		red[strcspn(red, "\r\n")] = 0;
		if (strlen(red) == 0) continue;
		citajRacun(red, &headRacun);
	}
	fclose(datoteka);

	printf("--- RACUNI ---\n");
	ispisiRacune(headRacun.next);

	printf("\nUnesite naziv artikla: ");
	if (fgets(traziniArtikl, MAX_LINE, stdin) == NULL) return GRESKA_UNOS;
	traziniArtikl[strcspn(traziniArtikl, "\r\n")] = 0;

	printf("Unesite pocetni datum (YYYY-MM-DD): ");
	if (fgets(datumOd, MAX_LINE, stdin) == NULL) return GRESKA_UNOS;
	datumOd[strcspn(datumOd, "\r\n")] = 0;

	printf("Unesite zavrsni datum (YYYY-MM-DD): ");
	if (fgets(datumDo, MAX_LINE, stdin) == NULL) return GRESKA_UNOS;
	datumDo[strcspn(datumDo, "\r\n")] = 0;

	potrosnjaArtikla(headRacun.next, traziniArtikl, datumOd, datumDo,
		&ukupnoNovca, &ukupnoKomada);

	printf("\nArtikl '%s' (%s do %s):\n", traziniArtikl, datumOd, datumDo);
	printf("Ukupno kupljena kolicina: %d\n", ukupnoKomada);
	printf("Ukupno potroseno novaca: %.2f\n", ukupnoNovca);

	obrisiRacune(&headRacun);

	return OK;
}

/* umetanje artikla sortirano po nazivu */
int dodajArtikl(ArtiklPozicija head, ArtiklPozicija noviArtikl)
{
	ArtiklPozicija trenutni = head;

	while (trenutni->next != NULL && strcmp(trenutni->next->naziv, noviArtikl->naziv) < 0)
		trenutni = trenutni->next;

	noviArtikl->next = trenutni->next;
	trenutni->next = noviArtikl;

	return OK;
}

/* umetanje racuna sortirano po datumu */
int dodajRacun(RacunPozicija head, RacunPozicija noviRacun)
{
	RacunPozicija trenutni = head;

	while (trenutni->next != NULL && strcmp(trenutni->next->datum, noviRacun->datum) <= 0)
		trenutni = trenutni->next;

	noviRacun->next = trenutni->next;
	trenutni->next = noviRacun;

	return OK;
}

/* citanje jedne datoteke racuna */
int citajRacun(const char* imeDatoteke, RacunPozicija headRacun)
{
	char red[MAX_LINE] = { 0 };
	char naziv[MAX_LINE] = { 0 };
	int kolicina = 0;
	double cijena = 0.0;
	FILE* datoteka = NULL;
	RacunPozicija noviRacun = NULL;
	ArtiklPozicija noviArtikl = NULL;

	datoteka = fopen(imeDatoteke, "r");
	if (datoteka == NULL) {
		printf("Datoteka %s se ne moze otvoriti.\n", imeDatoteke);
		return GRESKA_OTVARANJA;
	}

	if (fgets(red, MAX_LINE, datoteka) == NULL) {
		fclose(datoteka);
		return GRESKA_UNOS;
	}
	red[strcspn(red, "\r\n")] = 0;

	noviRacun = (RacunPozicija)malloc(sizeof(Racun));
	if (noviRacun == NULL) {
		printf("Greska pri alokaciji memorije.\n");
		fclose(datoteka);
		return GRESKA_MALLOC;
	}

	strncpy(noviRacun->datum, red, DUZINA_DATUMA - 1);
	noviRacun->datum[DUZINA_DATUMA - 1] = '\0';
	noviRacun->headArtikl.next = NULL;
	noviRacun->next = NULL;

	while (fgets(red, MAX_LINE, datoteka) != NULL) {
		red[strcspn(red, "\r\n")] = 0;
		if (strlen(red) == 0) continue;

		if (sscanf(red, " %49[^,], %d, %lf", naziv, &kolicina, &cijena) != 3) {
			printf("Preskacem neispravan red: %s\n", red);
			continue;
		}

		noviArtikl = (ArtiklPozicija)malloc(sizeof(Artikl));
		if (noviArtikl == NULL) {
			printf("Greska pri alokaciji memorije.\n");
			obrisiArtikle(&noviRacun->headArtikl);
			free(noviRacun);
			fclose(datoteka);
			return GRESKA_MALLOC;
		}

		strcpy(noviArtikl->naziv, naziv);
		noviArtikl->kolicina = kolicina;
		noviArtikl->cijena = cijena;
		noviArtikl->next = NULL;

		dodajArtikl(&noviRacun->headArtikl, noviArtikl);
	}

	dodajRacun(headRacun, noviRacun);

	fclose(datoteka);

	return OK;
}

int ispisiArtikle(ArtiklPozicija trenutni)
{
	while (trenutni != NULL) {
		printf("\t%s, %d, %.2f\n", trenutni->naziv, trenutni->kolicina, trenutni->cijena);
		trenutni = trenutni->next;
	}

	return OK;
}

int ispisiRacune(RacunPozicija trenutni)
{
	while (trenutni != NULL) {
		printf("Racun od %s:\n", trenutni->datum);
		ispisiArtikle(trenutni->headArtikl.next);
		trenutni = trenutni->next;
	}

	return OK;
}

/* ukupna potrosnja i kolicina artikla u razdoblju [datumOd, datumDo] */
int potrosnjaArtikla(RacunPozicija trenutniRacun, const char* traziniArtikl,
	const char* datumOd, const char* datumDo,
	double* ukupnoNovca, int* ukupnoKomada)
{
	ArtiklPozicija trenutniArtikl = NULL;

	/* preskoci racune prije datumOd */
	while (trenutniRacun != NULL && strcmp(trenutniRacun->datum, datumOd) < 0)
		trenutniRacun = trenutniRacun->next;

	/* obradi racune do datumDo */
	while (trenutniRacun != NULL && strcmp(trenutniRacun->datum, datumDo) <= 0) {
		trenutniArtikl = trenutniRacun->headArtikl.next;
		while (trenutniArtikl != NULL) {
			if (strcmp(trenutniArtikl->naziv, traziniArtikl) == 0) {
				*ukupnoNovca += trenutniArtikl->kolicina * trenutniArtikl->cijena;
				*ukupnoKomada += trenutniArtikl->kolicina;
			}
			trenutniArtikl = trenutniArtikl->next;
		}
		trenutniRacun = trenutniRacun->next;
	}

	return OK;
}

int obrisiArtikle(ArtiklPozicija head)
{
	ArtiklPozicija privremeni = NULL;

	while (head->next != NULL) {
		privremeni = head->next;
		head->next = privremeni->next;
		free(privremeni);
	}

	return OK;
}

int obrisiRacune(RacunPozicija head)
{
	RacunPozicija privremeni = NULL;

	while (head->next != NULL) {
		privremeni = head->next;
		head->next = privremeni->next;
		obrisiArtikle(&privremeni->headArtikl);
		free(privremeni);
	}

	return OK;
}