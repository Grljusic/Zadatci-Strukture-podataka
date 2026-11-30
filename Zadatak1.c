#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#define M 20

typedef struct {
	char name[M];
	char lastName[M];
	int score;
}stud;


int NmbrOfRows() {

	int counter = 0;
	char buffer[M] = { 0 };

	FILE* fp = NULL;
	fp = fopen("studenti.txt", "r");

	if (!fp) {
		printf("greska pri otvaranju\n");
		return 1;
	}

	while (fgets(buffer, sizeof(buffer), fp) != NULL) {
		counter++;
	}
	fclose(fp);

	return counter;

}


int main() {

	int nmbr = 0;

	nmbr = NmbrOfRows();

	if (nmbr <= 0) {
		printf("Neuspjesno ucitnan broj studenata\n");
		return 1;
	}

	stud* studenti = (stud*)malloc(nmbr * sizeof(stud));

	if (studenti == NULL) {
		printf("Neuspjesna alokcija memorije\n");
		return 1;
	}

	FILE* fp = NULL;
	fp = fopen("studenti.txt", "r");

	if (!fp) {
		printf("greska pri otvaranju\n");
		return 1;
	}

	for (int i = 0; i < nmbr; i++) {
		fscanf(fp, "%s %s %d", studenti[i].name, studenti[i].lastName, &studenti[i].score);
	}
	for (int i = 0; i < nmbr; i++) {
		printf("%s %s %d %.2lf\n", studenti[i].name, studenti[i].lastName, studenti[i].score, (double)studenti[i].score / 50 * 100);
	}
	fclose(fp);
	free(studenti);

	return 0;
}