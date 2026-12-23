#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BROJ_ELEMENATA 10
#define FILE_OPEN_ERROR -1
#define MALLOC_ERROR -2

typedef struct cvor* Pozicija;
typedef struct cvor {
	int data;
	Pozicija left;
	Pozicija right;
} Cvor;

Pozicija ubaci(Pozicija root, int x);
int zamijeni(Pozicija root);
int upisiInorder(Pozicija root, FILE* datoteka);
int obrisiStablo(Pozicija root);

int main()
{
	int niz[BROJ_ELEMENATA] = { 2, 5, 7, 8, 11, 1, 4, 2, 3, 7 };
	int i = 0;
	Pozicija root = NULL;
	FILE* datoteka = NULL;

	srand((unsigned)time(NULL));

	/* a) i b): stablo iz zadanog niza, ispis na ekran */
	for (i = 0; i < BROJ_ELEMENATA; i++)
	{
		root = ubaci(root, niz[i]);
		if (root == NULL)
		{
			printf("Greska pri alokaciji.\n");
			return MALLOC_ERROR;
		}
	}

	printf("Slika 1 (inorder): ");
	upisiInorder(root, stdout);
	printf("\n");

	zamijeni(root);

	printf("Slika 2 (inorder): ");
	upisiInorder(root, stdout);
	printf("\n");

	obrisiStablo(root);
	root = NULL;

	/* c): slucajni brojevi iz <10, 90>, tj. od 11 do 89, upis u datoteku */
	datoteka = fopen("inorder.txt", "w");
	if (datoteka == NULL)
	{
		printf("Datoteka se nije mogla otvoriti.\n");
		return FILE_OPEN_ERROR;
	}

	for (i = 0; i < BROJ_ELEMENATA; i++)
	{
		root = ubaci(root, rand() % 79 + 11);
		if (root == NULL)
		{
			printf("Greska pri alokaciji.\n");
			fclose(datoteka);
			return MALLOC_ERROR;
		}
	}

	fprintf(datoteka, "Prije zamijeni: ");
	upisiInorder(root, datoteka);
	fprintf(datoteka, "\n");

	zamijeni(root);

	fprintf(datoteka, "Poslije zamijeni: ");
	upisiInorder(root, datoteka);
	fprintf(datoteka, "\n");

	fclose(datoteka);
	obrisiStablo(root);

	return EXIT_SUCCESS;
}

/* veci ili jednaki idu lijevo, manji desno (tako nastaje Slika 1) */
Pozicija ubaci(Pozicija root, int x)
{
	if (root == NULL)
	{
		root = (Pozicija)malloc(sizeof(Cvor));
		if (root == NULL)
			return NULL;

		root->data = x;
		root->left = NULL;
		root->right = NULL;
	}
	else if (x >= root->data)
		root->left = ubaci(root->left, x);
	else
		root->right = ubaci(root->right, x);

	return root;
}

/* vraca staru vrijednost cvora + sumu potomaka, tj. sumu cijelog podstabla */
int zamijeni(Pozicija root)
{
	int staro = 0;

	if (root == NULL)
		return 0;

	staro = root->data;
	root->data = zamijeni(root->left) + zamijeni(root->right);

	return staro + root->data;
}

int upisiInorder(Pozicija root, FILE* datoteka)
{
	if (root == NULL)
		return EXIT_SUCCESS;

	upisiInorder(root->left, datoteka);
	fprintf(datoteka, "%d ", root->data);
	upisiInorder(root->right, datoteka);

	return EXIT_SUCCESS;
}

int obrisiStablo(Pozicija root)
{
	if (root == NULL)
		return EXIT_SUCCESS;

	obrisiStablo(root->left);
	obrisiStablo(root->right);
	free(root);

	return EXIT_SUCCESS;
}