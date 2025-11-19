/*BOBES RAZVAN - 315CB*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tcoada.h"
#define OUT "tema1.out"
#define IN "tema1.in"
#define MAX_DIM 100                 // reprezinta dimensiunea maxima a unei linii din fisierul de citire

int main() {

    FILE *out;                      // fisier de iesire
    FILE *in;                       // fisier din care se citesc liniile

    in = fopen(IN, "r");            // deschid fisierul "tema1.in" in format "read"
    out = fopen(OUT, "w");          // deschid fisierul "tema1.out" in format "write"

    if(!out) {                      // verific daca s-a deschis fisierul de iesire
        printf("Nu se deschide fisierul tema1.out\n");          // se incheie executia programului
        return 1;
    }

    if(!in) {
        printf("Nu se deschide fisierul tema1.in\n");           //verific daca s-a deschis fisierul de intrare
        fclose(out);                // daca nu, inchid fisierul "tema1.out" si se incheie executia programului
        return 1;
    }

    TTren2 tren = NULL;             // am initializat si am declarat variabila tren care va reprezenta lista dublu inlantuita circulara 
    TCoada* coada = NULL;           // am initializat si am declarat variabile coada care va reprezenta o coada dubla inlantuita 
    int n = 0;                      // am initializat si am declarat variabila n care va reprezenta numarul de comenzi din fisierul de intrare

    fscanf(in, "%d\n", &n);
    tren = InitTtot();              //alocam o zona de memorie ptr tren; contine o santinela si un vagon
    coada = InitQL();               //alocam o zona de memorie ptr coada; contine doi pointeri care, momentan, nu puncteaza catre o zona de memorie

    if(n) {
        int i;
        for(i = 0; i < n; i++) {                            // citesc fiecare linie din coada
            char *cuv = (char *)malloc(MAX_DIM * sizeof(char));                 //aloc o zona de memorie pentru sirul de caractere alocat dinamic;
            fgets(cuv, MAX_DIM, in);                            //cuv citeste o linie din fisierul "tema1.in"
            int q = strlen(cuv);
            cuv = realloc(cuv, q);                              // realoc zona de memorie pe care o ocupa variabila cuv
            q--;
            if(cuv[q] == '\n') {                                // elimin caracterul '\n' din sirul de caractere
                cuv[q] = '\0';
            }

            //Verific daca sirul de caractere cuv se potriveste cu una dintre optiunile de mai jos;
            if(strncmp(cuv, "SHOW_CURRENT", 12) == 0) {
                SHOW_CURRENT(tren, out);                        //cuv = "SHOW_CURRENT", afisez informatia din vagonul mecanicului
            } else if(strncmp(cuv, "SHOW", 4) == 0) {
                SHOW(tren, out);                                //cuv = "SHOW", afisez intreg trenul, mai putin santinela
            } else if(strncmp(cuv, "EXECUTE", 7) == 0) {
                EXECUTE(coada, tren, out);                      // cuv = "EXECUTE", voi executa prima comanda care apare in coada
            } else if(strncmp(cuv, "SWITCH", 6) == 0){
                SWITCH(coada);                                  // cuv = "SWITCH", voi inversa ordinea comenzilor din coada creata pana acum
            } else {
                InitLComenzi(coada, cuv);                       //daca cuv nu a verificat testele anterioare, atunci civ se va introduce in coada
            }
        }
    }

    CLEAR_ALL(&tren);                                           //readuc trenul in starea originala
    free(tren);                                                 // eliberez zona de memorie ocupate de tren
    free(coada);                                        //eliberz zona de memorie ocupate de coada

    return 0;

}