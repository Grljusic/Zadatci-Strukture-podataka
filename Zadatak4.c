#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>

// struktura za jedan clan polinoma
typedef struct Polinom
{
    int koef;
    int eks;
    struct Polinom* next;
} Polinom;

// dodaje clan na pravo mjesto (sortirano silazno po eks), zbraja iste eks, brise nule
Polinom* dodPolinom(Polinom* head, int koef, int eks)
{
    if (koef == 0)
        return head;

    Polinom* temp = head;
    Polinom* prev = NULL;

    while (temp != NULL && temp->eks > eks)
    {
        prev = temp;
        temp = temp->next;
    }

    if (temp != NULL && temp->eks == eks)
    {
        temp->koef += koef;
        if (temp->koef == 0)
        {
            if (prev == NULL)
                head = temp->next;
            else
                prev->next = temp->next;
            free(temp);
        }
        return head;
    }

    Polinom* nova = (Polinom*)malloc(sizeof(Polinom));
    if (nova == NULL)
    {
        printf("Greska: Alokacija memorije nije uspjela.\n");
        return head;
    }
    nova->koef = koef;
    nova->eks = eks;

    nova->next = temp;
    if (prev == NULL)
        head = nova;
    else
        prev->next = nova;
    return head;
}

// ispisuje polinom
int ispPolinom(Polinom* head)
{
    if (head == NULL)
    {
        printf("Polinom je prazan.\n");
        return -1;
    }

    Polinom* temp = head;
    while (temp != NULL)
    {
        printf("%dx^%d ", temp->koef, temp->eks);
        temp = temp->next;
        if (temp != NULL)
        {
            printf("+ ");
        }
    }
    printf("\n");
    return 0;
}

// oslobadja sve cvorove liste
Polinom* freeDaPolimons(Polinom* head)
{
    Polinom* temp;
    while (head != NULL)
    {
        temp = head;
        head = head->next;
        free(temp);
    }
    return NULL;
}

//  ucitava cijeli polinom iz jedne datoteke
Polinom* ucitajPolinom(const char* imeDatoteke)
{
    FILE* file = fopen(imeDatoteke, "r");
    if (file == NULL)
    {
        printf("Greska: Nije moguce otvoriti datoteku %s\n", imeDatoteke);
        return NULL;
    }

    Polinom* head = NULL;
    int koef, eks;

    while (fscanf(file, "%d %d", &koef, &eks) == 2)
    {
        head = dodPolinom(head, koef, eks);
    }

    fclose(file);
    return head;
}

// zbrajanje: svi clanovi P1 pa svi clanovi P2 u novu listu
Polinom* zbroji(Polinom* a, Polinom* b)
{
    Polinom* rezultat = NULL;

    Polinom* temp = a;
    while (temp != NULL)
    {
        rezultat = dodPolinom(rezultat, temp->koef, temp->eks);
        temp = temp->next;
    }

    temp = b;
    while (temp != NULL)
    {
        rezultat = dodPolinom(rezultat, temp->koef, temp->eks);
        temp = temp->next;
    }

    return rezultat;
}

// mnozenje: svaki clan P1 sa svakim clanom P2
Polinom* pomnozi(Polinom* a, Polinom* b)
{
    Polinom* rezultat = NULL;

    Polinom* tempA = a;
    while (tempA != NULL)
    {
        Polinom* tempB = b;
        while (tempB != NULL)
        {
            rezultat = dodPolinom(rezultat,
                tempA->koef * tempB->koef,
                tempA->eks + tempB->eks);
            tempB = tempB->next;
        }
        tempA = tempA->next;
    }

    return rezultat;
}

int main()
{
    Polinom* p1 = ucitajPolinom("p1.txt");
    Polinom* p2 = ucitajPolinom("p2.txt");

    printf("P1 = ");
    ispPolinom(p1);
    printf("P2 = ");
    ispPolinom(p2);

    Polinom* zbroj = zbroji(p1, p2);
    Polinom* umnozak = pomnozi(p1, p2);

    printf("P1 + P2 = ");
    ispPolinom(zbroj);
    printf("P1 * P2 = ");
    ispPolinom(umnozak);

    p1 = freePolimons(p1);
    p2 = freePolimons(p2);
    zbroj = freePolimons(zbroj);
    umnozak = freePolimons(umnozak);

    return 0;
}