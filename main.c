#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <locale.h>
#define MAX 100


struct Potrawa {
 char nazwa[30];
 char rodzaj[30];
 float cena;
 };

char* removeChar(char *str, char toRemove) {
    int j = 0;
    for(int i = 0; str[i] != '\n' && str[i] != '\0'; i++) {
        if(str[i] != toRemove) {
            str[j] = str[i];
            j++;
        }
    }
    str[j] = '\0';
    return str;
}

int exactMatch(const char *tekst, const char *szukany) {
    if(tekst == NULL || szukany == NULL) return 0;
    int len_szukany = strlen(szukany);
    // Porównaj znak po znaku
    for(int i = 0; i < len_szukany; i++) {
        if(tekst[i] != szukany[i]) {
            return 0;
        }
    }

    return 1;
}

int main()
{
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001); // Dla wejścia też
    setlocale(LC_ALL, ".UTF-8");
    printf("Wczytanie menu restauracji - lista dań!\n");
    FILE *plik;
    plik = fopen("dane.txt", "r");
    struct Potrawa potrawy[MAX];
    char napis[20];
    float cena;
    int ile = 0;
    for(int i = 0; i < MAX; i++) {
        memset(napis, 0, sizeof(napis));
        fgets(napis, 30, plik);
        if (strlen(napis) < 2)
            break;
        ile++;
        removeChar(napis, '\n');
        strcpy(potrawy[i].nazwa, napis);
        fgets(napis, 30, plik);
        removeChar(napis, '\n');
        strcpy(potrawy[i].rodzaj, napis);
        fscanf(plik, "%f\n", &cena);
        potrawy[i].cena = cena;
    }
    fclose(plik);
    printf("====++++=====\nJest %d dań\n====++++=====\n", ile);
    for (int i = 0; i < ile; i++)
    {
       int len = strlen(potrawy[i].nazwa);
       printf("Potrawa: %-25s\t", potrawy[i].nazwa);
       printf(", rodzaj: %s\t", potrawy[i].rodzaj);
       len = strlen(potrawy[i].rodzaj);
       if (len < 6)
         printf("\t");
       printf(", kosztuje %5.2f zł\n", potrawy[i].cena);
    }
    printf("=====================\nZupy:\n");
    char zupa[] = "zupa";
     for (int i = 0; i < ile; i++) {
        int jest = exactMatch(potrawy[i].rodzaj, zupa);
        if (jest == 1)
            printf("%s\n", potrawy[i].nazwa);
     }
    //liczba różnych rodzajów dań
    char rodzaje[10][25];
    int liczba[10];
    for(int i = 0; i < 10; i++)
        liczba[i] = 0;
    int ileR = 0;
    for(int i = 0; i < ile; i++) {
        boolean jest = FALSE;
        if (ileR > 0) {
            for (int r = 0; r < ileR; r++) {
                    int match = exactMatch(potrawy[i].rodzaj, rodzaje[r]);
                    if (match == 1) {
                        jest = TRUE;
                        liczba[r]++;
                        break;
                    }
            }
            if (jest == FALSE) {
                strcpy(rodzaje[ileR], potrawy[i].rodzaj);
                liczba[ileR]++;
                ileR++;
            }
        }
        else
        {
            strcpy(rodzaje[ileR], potrawy[i].rodzaj);
            liczba[0] = 1;
            ileR++;
        }
    }
    printf("===============\nRodzaje potraw (jeśli razi Cię, że w wierszach nie ma porządku, to zwróć uwagę na liczbę polskich znaków :):\n");
    for (int i = 0; i < ileR; i++)
        printf("%-25s %-2d\n", rodzaje[i], liczba[i]);
    return 0;
}
