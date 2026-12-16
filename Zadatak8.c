#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>

typedef struct cvor* Pozicija;
typedef struct cvor {
	int data;
	Pozicija left;
	Pozicija right;
} Cvor;

Pozicija ubaci(int x, Pozicija root);
Pozicija pronadi(int x, Pozicija root);
Pozicija najmanji(Pozicija root);
Pozicija obrisi(int x, Pozicija root);
int ispisiInorder(Pozicija root);
int ispisiPreorder(Pozicija root);
int ispisiPostorder(Pozicija root);
int visina(Pozicija root);
int ispisiRazinu(Pozicija root, int razina);
int ispisiLevelorder(Pozicija root);
int obrisiStablo(Pozicija root);

int main()
{
	Pozicija root = NULL;
	int izbor = 0;
	int broj = 0;

	while (1)
	{
		printf("\n1 - unos\n2 - inorder\n3 - preorder\n4 - postorder\n");
		printf("5 - level order\n6 - pronadi\n7 - brisi\n0 - izlaz\nIzbor: ");

		if (scanf("%d", &izbor) != 1 || izbor == 0)
			break;

		if (izbor == 1 || izbor == 6 || izbor == 7)
		{
			printf("Broj: ");
			if (scanf("%d", &broj) != 1)
				break;
		}

		switch (izbor)
		{
		case 1:
			root = ubaci(broj, root);
			break;
		case 2:
			ispisiInorder(root);
			printf("\n");
			break;
		case 3:
			ispisiPreorder(root);
			printf("\n");
			break;
		case 4:
			ispisiPostorder(root);
			printf("\n");
			break;
		case 5:
			ispisiLevelorder(root);
			break;
		case 6:
			if (pronadi(broj, root) != NULL)
				printf("%d je u stablu.\n", broj);
			else
				printf("%d nije u stablu.\n", broj);
			break;
		case 7:
			root = obrisi(broj, root);
			break;
		default:
			printf("Krivi izbor.\n");
		}
	}

	obrisiStablo(root);

	return EXIT_SUCCESS;
}

/* manji idu lijevo, veci desno, duplikati se preskacu */
Pozicija ubaci(int x, Pozicija root)
{
	if (root == NULL)
	{
		root = (Pozicija)malloc(sizeof(Cvor));
		if (root == NULL)
		{
			printf("Greska pri alokaciji.\n");
			return NULL;
		}
		root->data = x;
		root->left = NULL;
		root->right = NULL;
	}
	else if (x < root->data)
		root->left = ubaci(x, root->left);
	else if (x > root->data)
		root->right = ubaci(x, root->right);

	return root;
}

Pozicija pronadi(int x, Pozicija root)
{
	if (root == NULL || root->data == x)
		return root;

	if (x < root->data)
		return pronadi(x, root->left);

	return pronadi(x, root->right);
}

/* najmanji element je skroz lijevo */
Pozicija najmanji(Pozicija root)
{
	if (root->left == NULL)
		return root;

	return najmanji(root->left);
}

Pozicija obrisi(int x, Pozicija root)
{
	if (root == NULL)
	{
		printf("%d nije u stablu.\n", x);
		return NULL;
	}

	if (x < root->data)
		root->left = obrisi(x, root->left);
	else if (x > root->data)
		root->right = obrisi(x, root->right);
	else if (root->left != NULL && root->right != NULL)
	{
		/* dvoje djece: prepisi najmanji iz desnog podstabla pa njega obrisi */
		root->data = najmanji(root->right)->data;
		root->right = obrisi(root->data, root->right);
	}
	else
	{
		/* nula ili jedno dijete */
		Pozicija temp = root;

		if (root->left != NULL)
			root = root->left;
		else
			root = root->right;

		free(temp);
	}

	return root;
}

/* lijevo, cvor, desno */
int ispisiInorder(Pozicija root)
{
	if (root == NULL)
		return EXIT_SUCCESS;

	ispisiInorder(root->left);
	printf("%d ", root->data);
	ispisiInorder(root->right);

	return EXIT_SUCCESS;
}

/* cvor, lijevo, desno */
int ispisiPreorder(Pozicija root)
{
	if (root == NULL)
		return EXIT_SUCCESS;

	printf("%d ", root->data);
	ispisiPreorder(root->left);
	ispisiPreorder(root->right);

	return EXIT_SUCCESS;
}

/* lijevo, desno, cvor */
int ispisiPostorder(Pozicija root)
{
	if (root == NULL)
		return EXIT_SUCCESS;

	ispisiPostorder(root->left);
	ispisiPostorder(root->right);
	printf("%d ", root->data);

	return EXIT_SUCCESS;
}

/* broj razina u stablu */
int visina(Pozicija root)
{
	int leftVisina = 0;
	int rightVisina = 0;

	if (root == NULL)
		return 0;

	leftVisina = visina(root->left);
	rightVisina = visina(root->right);

	if (leftVisina > rightVisina)
		return leftVisina + 1;

	return rightVisina + 1;
}

/* ispisuje samo cvorove na zadanoj razini, root je razina 1 */
int ispisiRazinu(Pozicija root, int razina)
{
	if (root == NULL)
		return EXIT_SUCCESS;

	if (razina == 1)
	{
		printf("%d ", root->data);
		return EXIT_SUCCESS;
	}

	ispisiRazinu(root->left, razina - 1);
	ispisiRazinu(root->right, razina - 1);

	return EXIT_SUCCESS;
}

int ispisiLevelorder(Pozicija root)
{
	int i = 0;
	int brojRazina = visina(root);

	for (i = 1; i <= brojRazina; i++)
	{
		ispisiRazinu(root, i);
		printf("\n");
	}

	return EXIT_SUCCESS;
}

/* prvo djeca, pa roditelj */
int obrisiStablo(Pozicija root)
{
	if (root == NULL)
		return EXIT_SUCCESS;

	obrisiStablo(root->left);
	obrisiStablo(root->right);
	free(root);

	return EXIT_SUCCESS;
}