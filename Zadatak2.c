
#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define M 50
#define EXIT_SUCCESS 0
#define MALLOC_ERROR -2
#define SCANAF_ERROR -3

struct _person;                          //najavljuje da ce biti struktura _person
typedef struct _person* position;        //pointer na strukturu zvana _person ce se zvat position

typedef struct _person {
	char name[M];
	char lastName[M];
	int birthYear;
	position next;                            /*struktura sadrzi pokazivac na samu strukturu koji je prethodno
											  deklariran a sada je on nazvan kao nexst*/
} person;

position createPerson();                  // a), c)
int addToFrontOfTheList(position);        // a)
int printPerson(position);                // b)
int printList(position);                  // b)
int addToEndOfTheList(position);          // c)
position findPerson(position, char*);     // d)
position findPrevPerson(position, char*); // e)
int deletePerson(position, char*);        // e)
int deleteList(position);

//u main šaljemo &head kad funkcija treba MIJENJATI listu, a head.next kad je funkcija samo ČITA.

int main() {

	person head = { .name = {0}, .lastName = {0}, .birthYear = 0, .next = NULL };
	position found = NULL;
	char surname[M] = { 0 };
	char in = 0;

	printf("f - dodaj na pocetak\n"
		"e - dodaj na kraj\n"
		"p - ispisi listu\n"
		"s - trazi po prezimenu\n"
		"d - obrisi po prezimenu\n"
		"0 - izlaz\n");

	do {
		printf("\nOdaberi akciju: ");
		if (scanf(" %c", &in) != 1) return SCANAF_ERROR;

		switch (in) {
		case 'f':
			addToFrontOfTheList(&head);          // mijenja listu -> &head
			break;
		case 'e':
			addToEndOfTheList(&head);            // mijenja listu -> &head
			break;
		case 'p':
			printList(head.next);                // samo cita -> head.next
			break;
		case 's':
			printf("Unesi prezime: ");
			if (scanf(" %s", surname) != 1) return SCANAF_ERROR;

			found = findPerson(head.next, surname);   // samo cita -> head.next
			if (found != NULL)
				printPerson(found);
			else
				printf("\nOsoba s prezimenom %s nije nadena", surname);
			break;
		case 'd':
			printf("Unesi prezime: ");
			if (scanf(" %s", surname) != 1) return SCANAF_ERROR;

			deletePerson(&head, surname);        // mijenja listu -> &head
			break;
		case '0':
			break;
		default:
			printf("\nNepoznata opcija, pokusaj ponovo.");
			break;
		}
	} while (in != '0');

	deleteList(&head);

	return 0;
}

position createPerson() {

	position thePerson = NULL;
	thePerson = (position)malloc(sizeof(person));

	if (!thePerson) return NULL;

	printf("\nIme: ");
	if (scanf(" %s", thePerson->name) != 1) {
		free(thePerson);
		return NULL;
	}

	printf("Prezime: ");
	if (scanf(" %s", thePerson->lastName) != 1) {
		free(thePerson);
		return NULL;
	}

	printf("Godina rodenja: ");
	if (scanf(" %d", &thePerson->birthYear) != 1) {
		free(thePerson);
		return NULL;
	}

	return thePerson;
}

int addToFrontOfTheList(position head) {

	position newPerson = createPerson();

	if (!newPerson) return MALLOC_ERROR;

	newPerson->next = head->next;                              //prvo spoji novi čvor na ostatak liste, pa tek onda prespoji head.
	head->next = newPerson;

	return EXIT_SUCCESS;
}

int printPerson(position p) {

	printf("\nIME: %s, PREZIME: %s, GODINA RODENJA: %d",
		p->name, p->lastName, p->birthYear);

	return EXIT_SUCCESS;
}

int printList(position current) {

	if (current == NULL)
		printf("\nPrazna lista");

	while (current != NULL) {
		printPerson(current);
		current = current->next;
	}
	puts("");

	return EXIT_SUCCESS;
}

int addToEndOfTheList(position head) {

	position newPerson = createPerson();
	position last = head;

	if (!newPerson) return MALLOC_ERROR;

	while (last->next != NULL)
		last = last->next;

	newPerson->next = last->next;
	last->next = newPerson;

	return EXIT_SUCCESS;
}

position findPerson(position current, char* surname) {

	while (current != NULL && strcmp(current->lastName, surname))                    // Provjera NULL mora uvijek biti prva. //strcmp vraca 0 ako nadje 
		current = current->next;

	return current;
}

position findPrevPerson(position current, char* sur) {

	while (current->next != NULL && strcmp(current->next->lastName, sur))
		current = current->next;

	if (current->next == NULL) return NULL;

	return current;
}

int deletePerson(position head, char* sur) {

	position temp = NULL, prev = NULL;

	prev = findPrevPerson(head, sur);

	if (prev != NULL) {
		temp = prev->next;
		prev->next = temp->next;
		free(temp);

		printf("\nOsoba je izbrisana");
	}
	else
		printf("\nOsoba ne postoji");

	return EXIT_SUCCESS;
}

int deleteList(position head) {

	position temp = NULL;

	while (head->next != NULL) {
		temp = head->next;
		head->next = temp->next;
		free(temp);
	}

	return EXIT_SUCCESS;
}