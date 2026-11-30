#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include<string.h>

#define MALLOC_ERROR 1

#define M 50

struct _osoba;
typedef struct _osoba* pozicija;

typedef struct _osoba {
	char ime[M];
	char prezime[M];
	int godina;
	pozicija next;
}osoba;


int dodajNaPocetak(pozicija);
pozicija izradiOsobu();
int printList(pozicija);
int dodajNaKraj(pozicija);
pozicija nadiElement(pozicija, char*);
int brisiElement(pozicija, char*);
pozicija nadjiPrethodnika(pozicija, char*);
int brisiSve(pozicija);
int dodajIzaOdredenog(pozicija, char*);
int dodajIspredOdredenog(pozicija, char*);
int sortirajListu(pozicija);
int upisiDatoteku(pozicija);
int citajDatoteku(pozicija);



int main() {

	osoba head = { .ime = {0}, .prezime = {0}, .godina = 0, .next = NULL };
	pozicija nadi = NULL, brisi = NULL;

	char prezime[M] = { 0 };

	/*dodajNaPocetak(&head);
	dodajNaKraj(&head);
	dodajNaKraj(&head);

	printList(head.next);
	*/


	/*
	printf("\nPrezime osobe koju oces pronac: ");
	scanf(" %s", prezime);

	nadi=nadiElement(head.next, prezime);

	if (nadi == NULL)
		printf("Nema te osobe");
	else
		printf("osoba sa prezimenom '%s' je pronadena", prezime);
		*/


		/*
	printf("\nPrezime osobe koje oces obrisat:");
	scanf(" %s", prezime);
	brisiElement(&head, prezime);

	printList(head.next);
	*/


	/*
	printf("\nPrezime clana iza kojeg zelis dodati element:");
	scanf(" %s", prezime);
	dodajIzaOdredenog(&head, prezime);
	printList(head.next);
	*/

	/*
	printf("\nPrezime clana ispred kojeg zelis dodati element:");
	scanf(" %s", prezime);
	dodajIspredOdredenog(&head, prezime);
	printList(head.next);
	*/

	//sortirajListu(&head);

	citajDatoteku(&head);

	//upisiDatoteku(head.next);
	printList(head.next);
	brisiSve(&head);

	return 0;
}

int dodajNaPocetak(pozicija head) {

	pozicija nova = NULL;
	nova = izradiOsobu();

	if (!nova) return MALLOC_ERROR;

	nova->next = head->next;
	head->next = nova;



	return EXIT_SUCCESS;
}
pozicija izradiOsobu() {

	pozicija novaOsoba = NULL;
	novaOsoba = (pozicija)malloc(sizeof(osoba));

	if (!novaOsoba) return NULL;

	printf("\nIME:");
	scanf(" %s", novaOsoba->ime);

	printf("\nPREZIME:");
	scanf(" %s", novaOsoba->prezime);

	printf("\nGODINE:");
	scanf("%d", &novaOsoba->godina);

	novaOsoba->next = NULL;


	return novaOsoba;
}

int printList(pozicija trenutni) {

	if (trenutni == NULL) {
		printf("\nLista je prazna");
	}

	while (trenutni != NULL) {

		printf("\n%s", trenutni->ime);
		printf(" %s", trenutni->prezime);
		printf(" %d", trenutni->godina);

		trenutni = trenutni->next;
	}

	return EXIT_SUCCESS;
}

int dodajNaKraj(pozicija trenutni) {

	pozicija novi = NULL;
	novi = izradiOsobu();

	if (!novi) return MALLOC_ERROR;

	while (trenutni->next != NULL)
		trenutni = trenutni->next;

	novi->next = trenutni->next;
	trenutni->next = novi;

	return EXIT_SUCCESS;
}

pozicija nadiElement(pozicija P, char* prezime) {

	while (P != NULL && strcmp(P->prezime, prezime))
		P = P->next;

	return P;
}

pozicija nadjiPrethodnika(pozicija head, char* prezime) {

	while (head->next != NULL && strcmp(head->next->prezime, prezime))
		head = head->next;

	if (head->next == NULL) return NULL;

	return head;
}

int brisiElement(pozicija P, char* prezime) {

	pozicija prethodni = NULL, temp = NULL;
	prethodni = nadjiPrethodnika(P, prezime);

	if (prethodni != NULL) {

		temp = prethodni->next;
		prethodni->next = temp->next;
		free(temp);
	}
	else
		printf("\nOsoba ne postoji");

	return EXIT_SUCCESS;
}

int brisiSve(pozicija P) {

	pozicija temp = NULL;

	while (P->next != NULL) {
		temp = P->next;
		P->next = temp->next;
		free(temp);
	}

	return EXIT_SUCCESS;
}

int dodajIzaOdredenog(pozicija P, char* prezime) {

	pozicija cilj = NULL, novi = NULL;

	cilj = nadiElement(P->next, prezime);
	if (!cilj) {
		printf("\nNije nadena osoba");
		return EXIT_FAILURE;
	}

	novi = izradiOsobu();
	if (!novi) return MALLOC_ERROR;

	novi->next = cilj->next;
	cilj->next = novi;
	return EXIT_SUCCESS;
}

int dodajIspredOdredenog(pozicija P, char* prezime) {

	pozicija pred = NULL, novi = NULL;

	pred = nadjiPrethodnika(P, prezime);

	if (!pred) {
		printf("\nnije nadena osoba");
		return EXIT_FAILURE;
	}
	novi = izradiOsobu();
	if (!novi) return MALLOC_ERROR;

	novi->next = pred->next;
	pred->next = novi;


	return EXIT_SUCCESS;
}

int sortirajListu(pozicija head) {

	pozicija j = NULL, prev_j = NULL, temp = NULL, kraj = NULL;

	while (head->next != kraj) {
		prev_j = head;
		j = head->next;

		while (j->next != kraj) {
			if (strcmp(j->prezime, j->next->prezime) > 0) {
				temp = j->next;
				prev_j->next = temp;
				j->next = temp->next;
				temp->next = j;

				j = temp;
			}
			prev_j = j;
			j = j->next;
		}
		kraj = j;
	}

	return EXIT_SUCCESS;
}

int upisiDatoteku(pozicija trenutni) {

	FILE* fp = NULL;

	fp = fopen("osobe.txt", "w");

	if (fp == NULL) {
		printf("\nDatoteka se ne moze otvoriti");
		return EXIT_FAILURE;
	}

	while (trenutni != NULL) {
		fprintf(fp, "%s %s %d\n", trenutni->ime, trenutni->prezime, trenutni->godina);
		trenutni = trenutni->next;
	}

	fclose(fp);

	return EXIT_SUCCESS;
}

int citajDatoteku(pozicija head) {

	FILE* fp = NULL;

	pozicija zadnji = head, novi = NULL;

	char ime[M] = { 0 }, prezime[M] = { 0 };
	int godina = 0;

	fp = fopen("osobe.txt", "r");

	if (fp == NULL) {
		printf("\nDatoteka se ne moze otvoriti");
		return EXIT_FAILURE;
	}

	brisiSve(head);

	while (fscanf(fp, " %s %s %d", ime, prezime, &godina) == 3) {

		novi = (pozicija)malloc(sizeof(osoba));

		if (!novi) {
			fclose(fp);
			return MALLOC_ERROR;
		}

		strcpy(novi->ime, ime);
		strcpy(novi->prezime, prezime);
		novi->godina = godina;

		novi->next = zadnji->next;
		zadnji->next = novi;
		zadnji = novi;
	}

	fclose(fp);

	return EXIT_SUCCESS;
}