/*BOBES RAZVAN - 315CB*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tcoada.h"
#define NOUA 9
#define CINCI 5
#define SASE 6
#define ZECE 10
#define UNSPR 11
#define DOISPR 12

// Initializare tren cu santinela, info este de tip char
TTren2 InitTs() {
    TTren2 tren;                            // primul element din tren va fi santinela
    tren = (TTren2)malloc(sizeof(TTren));   // aloc dinamic o zona de memorie

    if(!tren) return NULL;                  // verifica daca s-a alocat cu succes o zona de memorie

    tren->santinela = (TL2)malloc(sizeof(TVagon2));

    tren->santinela->info = 0;              // stare initiala pentru santinela
    tren->santinela->pre = NULL;
    tren->santinela->urm = NULL;
    tren->mecanic = NULL;

    return tren;                            // returnez santinela
}

TTren2 InitTtot() {
    TL2 aux = (TL2)malloc(sizeof(TVagon2)); // creez o zona de memorie ptr primul vagon
    if(!aux) {                              // verific daca s-a alocat o zona de memorie pentru noul vagon
        return NULL;
    }
    TTren2 tren = InitTs();                 //tren primeste o structura de tip TTren2 care contine santinela

    aux->info = '#';
    aux->pre = tren->santinela;             // creez legatura dintre noul vagon creat si santinela
    aux->urm = tren->santinela;
    tren->mecanic = aux;

    tren->santinela->urm = aux;
    tren->santinela->pre = aux;

    return tren;                            //voi returna trenul care contine santinela si primul vagon din lista
}

// Initializare coada pentru lista de comenzi
TCoada* InitQL() {
    TCoada* c;                              // reprezinta coada in stare initiala
    c = (TCoada*)malloc(sizeof(TCoada));    // aloc o zona de memorie ptr coada
    if(!c) return NULL;                     // verific daca s-a alocat o zona de memorie; in caz contart, returnez o coada vida

    c->inc = NULL; c->sf = NULL; 

    return c;                               // returnez o coada alocata dinamic
}

// Initializare lista pentru o coada cu n elemente (n - 1 pentru ca am creat deja o celula) 
void InitLComenzi(TCoada *c, char *cuv) {   //cuv reprezinta sirul de caractere care va fi introdus in coada
    Tll list;                               // element de tip Tll pe care il voi introduce in lista de comenzi
    list = (Tll)malloc(sizeof(TLista));     //aloc dinamic o zona de memorie pentru list

    if(!list) return ;                      //in cazul in care nu se aloca o zona de memorie, ies din functie

    int q = strlen(cuv);

    list->pre = NULL;                       // declar elementele din lista
    list->urm = NULL;

    list->info.commd = (char*)malloc(sizeof(char) * (q));   // aloc o zona de memorie pentru sirul de caractere retinut in lista
    strncpy(list->info.commd, cuv, q);
    list->info.commd[q] = '\0';                             // adaug la final separatorul                    

    if(!list) {
        return ;
    }

    if( c->inc == NULL ) {                                  // verific daca coada nu contine un element
    c->inc = list;                                          // in caz afirmativ, c->inc si c->sf vor puncta catre lista
    c->sf = list;
    } else if(c->inc == c->sf) {                            // altfel, daca exista un singur element in lista
        list->pre = c->inc;									// c->sf puncteaza catre noul element si fac legaturile dintre comenzi
        c->inc->urm = list;
        c->sf = list;
    } else {												// altfel
        list->pre = c->sf;									// c->sf puncteaza catre noul element si refac legaturile dintre elemente
        c->sf->urm = list;
        c->sf = list;
        }
}

void WRITEC(TTren2 a, char x) {				// suprascrie informatia din vagonul mecanicului
    a->mecanic->info = x;					// x reprezinta noul caracter pe care il va primi a->mecanic->info
}

//Insereaza un nou vagon langa cel curent, muta si mecanicul
void INSERT_LEFT(TTren2 a, char x, FILE *out) {
    if(a->mecanic->pre == a->santinela) {					// verific daca vagonul din stanga mecanicului este santinela
        fprintf(out, "ERROR\n");							// daca da, se printeaza in fisierul de output mesajul "ERROR"
    } else {
        TL2 aux = (TL2)malloc(sizeof(TVagon2));				// aloc o zona de memorie pentru noul element care va fi introdus in lista
        if(!aux) return;									// daca alocarea esueaza, se anuleaza executia functiei
    
        aux->info = x;										// am initializat variabilele din noul element
        aux->pre = NULL;
        aux->urm = NULL;

        TL2 p = a->mecanic;

        aux->urm = p;										// refac legaturile dintre elementele din lista originala si noul element care va fi introdus in stanga vagonului curent 
        aux->pre = p->pre;

        p->pre->urm = aux;
        p->pre = aux;

        a->mecanic = aux;									// voi muta mecanicul in noul vago creat
    }
}

// Vagon din Stanga
void MOVE_LEFT(TTren2 tren){
    if(tren->mecanic->pre == tren->santinela) {					// daca vagonul din stanga a mecanicului este santinela, atunci mut mecanicul in ultimul vagon din lista
        tren->mecanic = tren->santinela->pre;
    } else {
        tren->mecanic = tren->mecanic->pre;						// altfel, mut mecanicul in vagonul din stanga
    }
}

//Adaugare vagon + miscare spre dreapta
void MOVE_RIGHT(TTren2 tren){
    if(tren->mecanic->urm != tren->santinela) {						// daca vagonul din dreapta a mecanicului este diferita de santinela, atunci mut mecanicul in vagonul din dreapta
        tren->mecanic = tren->mecanic->urm;
    } else {

    TL2 aux = (TL2)malloc(sizeof(TVagon2));						// altfel, creez un nou vagon
    if(!aux) return;											// verific daca alocarea a esuat sau nu

    aux->info = '#';											// am initializat valorile din variabila aux
    aux->pre = NULL;
    aux->urm = NULL;

    TL2 p = tren->mecanic;											// fac legaturile din noul element si elementele din lista originala

    aux->urm = p->urm;
    aux->pre = p;
    p->urm->pre = aux;
    p->urm = aux;

    tren->mecanic = tren->mecanic->urm;								// mut mecanicul in ultimul vagon
    }
}

//Insereaza un nou vagon langa cel curent, muta si mecanicul
void INSERT_RIGHT(TTren2 tren, char x) {

    TL2 aux = (TL2)malloc(sizeof(TVagon2));						// aloc o zona de memorie pentru noul element din lista
    if(!aux) return;

    aux->info = '#';											// am initializat elementele din variabila aux
    aux->pre = NULL;
    aux->urm = NULL;

    TL2 p = tren->mecanic;

    aux->urm = p->urm;											// refac legaturile dintre elementele din lista originala si noul vagon
    aux->pre = p;												// aux se va insera in partea dreapta a vagonului in care se afla mecanicul
    p->urm->pre = aux;
    p->urm = aux;

    tren->mecanic = tren->mecanic->urm;							// mut mecanicul in vagonul din dreapta
    tren->mecanic->info = x;									// vagonul primeste caracterul salvat in variabila x
}

// Afiseaza informatia din vagonul curent in care se alfa mecanicul
void SHOW_CURRENT(TTren2 a, FILE *out){
    if(a->santinela == a->santinela->urm) {						// verific daca trenul contine doar santinela
        fprintf(out," \n");
    } else {
        fprintf(out,"%c\n", a->mecanic->info );					// altfel, voi afisa informatia din vagonul mecanicului
    }
}

//Afiseaza continut tren
void SHOW(TTren2 a, FILE *out){
    if(!a) return ;												// daca trenul este null, se iese din functie
    TL2 aux = a->santinela->urm;								// incep de la primul vagon

        for( ; aux != a->santinela; aux = aux->urm) {			// parcurg lista creata pana in acel moment
            if(aux == a->mecanic){
                fprintf(out,"|%c|", aux->info);					// daca ajung in vagonul mecanicului, afisez informatia din vagon sub formatul '|info|'
            } else {
                fprintf(out,"%c", aux->info);					// altfel, afisez informaia din vagonul curent
            }
        }
        fprintf(out,"\n");
}

// Functie auxiliara care imi afieaza coada creata pana in acel moment
void SHOW_COADA(TCoada *c) {
    if(!c || !c->inc || !c->sf) return ;	// daca coada este nulla, inchid executia functiei
    Tll aux = c->inc;

    printf("%s \n", aux->info.commd);
    if(aux->urm == NULL) {					// afisez prima comanda din lista apoi verific daca urmatorul element este NULL
        return ;
    }

    while(aux != c->sf) {					// atata timp cat auxiliarul este diferit de sfarsitul cozii, voi trece la urmatorul element din lista si il voi printa pe o linie
        aux = aux->urm;
        printf("%s \n", aux->info.commd);
    }
    printf("\n");
}

void CLEAR_CELL(TTren2 tren) {
    if( tren->santinela->urm == tren->santinela->pre ) {	// verific daca in lista am un singur vagon
        TL2 aux = tren->santinela->pre;

        tren->santinela->pre = tren->santinela;
        tren->santinela->urm = tren->santinela;
        tren->mecanic = NULL;

        aux->urm = NULL;									// in caz afirmativ, elimin toate legaturile dintre santinela si ultimul vagon ramas
        aux->pre = NULL;
        aux->info = 0;

        free(aux);											// eliberez zona de memorie ocupata de vagon
    } else if( tren->santinela->urm == tren->santinela ) {	// daca in structura trenului exista doar santinela

    } else {
        TL2 aux = tren->mecanic;							// altfel, rup legaturile dintre vagonul mecanicului si vagoanele alaturate

        tren->mecanic->pre->urm = tren->mecanic->urm;
        tren->mecanic->urm->pre = tren->mecanic->pre;

        if(aux->pre == tren->santinela) {					// verific daca vagonul din stanga este santinela
            tren->mecanic = tren->santinela->pre;				// daca da, mut mecanicul in ultimul vagon
        } else {
            tren->mecanic = tren->mecanic->pre;				// altfel, mut mecanicul in vagonul din stanga
        }

        free(aux);											// eliberez zona de memorie ocupata de vagon
    }
}

//Scot toate vagoanele - mai putin primul, transform trenul in starea originala
void CLEAR_ALL(TTren2 *a) {
    TL2 aux = (*a)->santinela->urm;							// aux -> puncteaza catre primul element din lista
    TL2 p = (*a)->santinela->urm->urm;						// p -> puncteaza catre vagonul aflat intre primul vagon si cel alaturat; la fiecare parcurgere voi elibera zona de memorie ocupate de element
    TL2 ult = p->urm;										// ult -> puncteaza catre vagonul din dreapta elementului p

    (*a)->mecanic = aux;									// mut mecanicul in primul vagon
    aux->info = '#';										// suprascriu informatia din vagon, il readuc in starea originala

    if(p == NULL) {											// daca nu exista cel putin doua vagoane -> am un tren cu un singur vagon
        return ;
    } else if (ult == NULL) {								// altfel, daca am doua vagoane in tren
        aux->urm = (*a)->santinela;							// refac legatura dintre vagoane
        free(p);											// eliberez zona ocupata de vagonul p
    } else {
        while(p != (*a)->santinela) {						// cat timp p este diferit de santinela
            aux->urm = ult;									// refac legaturile dinte vagoane
            ult->pre = aux;

            free(p);										// eliberez zona de memorie ocupata de vagonul p

            p = ult;										// parcurg mai departe lista
            ult = ult->urm;
        }
    }
}

// Cautare prima aparitie a unui sir de caractere in tren
void SEARCH(TTren2 a, char *cuv, FILE *out) {
    TL2 aux = a->mecanic;															//pornesc cautarea din vagonul mecanicului
    int len_c = strlen(cuv);														//salvez lungimea sirului de caractere primit ca parametru (cuv) in variabila len_c

    int count;																		//folosesc un contor care verifica daca am gasit sirul de caractere in lista sau nu
    if(aux->info == cuv[0]) {														//verific daca informatia din vagonul mecanicului se potriveste cu primul careacter din sir
        TL2 temp = aux->urm;														//folosesc un pointer care porneste de la urmatorul vagon;  
        if(aux->urm == a->santinela) {												//daca vagonul este santinela, voi sari peste santinela si ma mut pe primul element din lista
            temp = a->santinela->urm;        
        }
        count = 1;
        int i;
        for( i = 1; i < len_c && temp != a->mecanic; i++, temp = temp->urm ) {		//cat timp mai exista caractere in sir (cuv) si nu ajung in vagonul mecanicului, parcurg lista  
            if((temp->info == cuv[i])) {

            } else {																//daca un caracter nu se potriveste cu elementul din sir, contorul devine 0
                count = 0;
                break;																//ies din repetitie
            }
            if(temp->urm == a->santinela) {											//daca urmatorul vagon este santinela, ma voi muta pe primul vagon
                temp = temp->urm;
            }
        }
        if(i < len_c) {																//daca nu am citit tot sirul de caractere, contorul devine 0
            count = 0;
        }
        if(count == 1) {															//daca am gasit sirul de caractere, mecanicul se muta in vagonul aux
            a->mecanic = aux;														//se incheie executia
            return ;
        }
    }
    for(aux = a->mecanic->urm; aux != a->mecanic; aux = aux->urm ) {				//pornesc din vagonul vecin al mecanicului, parcurg lista pana cand ma intorc in vagonul mecanicului
        TL2 temp = aux;																//folosesc un pointer care porneste de la vagonul auxiliarului
        count = 1;																	//un contor care se reseteaza de fiecare data la 1
        int i;
        for( i = 0; i < len_c && temp != a->mecanic; i++, temp = temp->urm ) {		//cat timp mai exista caractere in sir (cuv) si nu ajung in vagonul mecanicului, parcurg lista
            if((temp->info == cuv[i])) {

            } else {
                count = 0;															//daca un caracter nu se potriveste cu elementul din sir, contorul devine 0
                break;																//ies din repetitie
            }
            if(temp->urm == a->santinela) {											//daca vagonul este santinela, voi sari peste santinela si ma mut pe primul element din lista
                temp = temp->urm;
            }
        }
        if(count == 1) {
            a->mecanic = aux;														//daca am gasit sirul de caractere, mecanicul se muta in vagonul aux
            return ;																//se incheie executia
        }
    }
    if(count == 0) {																//in cazul in care nu se gaseste sirul de caractere, se afiseaza mesajul "ERROR"
        fprintf(out, "ERROR\n");
        }
}

// Cauta de la mecanic in dreapta, pana cand ajunge la santinela, pentru a gasi un sir de caractere
void SEARCH_RIGHT(TTren2 a, char *cuv, FILE *out) {
   TL2 aux = a->mecanic;															//pornesc cautarea din vagonul mecanicului
    int lenc = strlen(cuv);															//salvez lungimea sirului de caractere primit ca parametru (cuv) in variabila len_c

    int count = 1;																	//folosesc un contor care verifica daca am gasit sirul de caractere in lista sau nu
    if(aux->info == cuv[0]) {														//verific daca informatia din vagonul mecanicului se potriveste cu primul careacter din sir
        TL2 temp = aux->urm;														//folosesc un pointer care porneste de la urmatorul vagon;
        count = 1;
        int i;
        for( i = 1; i < lenc && temp != a->santinela; i++, temp = temp->urm ) {		//cat timp mai exista caractere in sir (cuv) si nu ajung in santinela, parcurg lista de la stanga la dreapta 
            if((temp->info - cuv[i] == 0)) {

            } else {
                count = 0;															//daca un caracter nu se potriveste cu elementul din sir, contorul devine 0
                break;
            }
        }
        if(i < lenc) {																//daca nu am citit tot sirul de caractere, contorul devine 0
            count = 0;
        }
        if(count == 1) {															//daca am gasit sirul de caractere, mecanicul se muta in vagonul precedent (temp->pre)
                a->mecanic = temp->pre;
                return;
            }
    }
    if(a->mecanic->urm == a->santinela) {											//daca vagonul din dreapta mecanicului este santinela, contorul devine 0 si nu intra in structura repetitiva
        count = 0;
    }
    for(aux = a->mecanic->urm; aux != a->santinela; aux = aux->urm) {
        TL2 temp = aux;
        count = 1;
        int i;
        for ( i = 0; i < lenc && temp != a->santinela; temp = temp->urm, i++) {		//pornesc din vagonul vecin al mecanicului, parcurg lista pana cand intalnesc santinela
            if((temp->info - cuv[i] == 0)) {

            } else {																//daca un caracter nu se potriveste cu elementul din sir, contorul devine 0
                count = 0;
                break;
            }
        }
        if(i < lenc) {																//daca nu am citit tot sirul de caractere, contorul devine 0
            count = 0;
        }
        if(count == 1) {
            a->mecanic = temp->pre;													//daca am gasit sirul de caractere, mecanicul se muta in vagonul precedent (temp->pre)
            return ;
        }
    }
    if(count == 0) {																//in cazul in care nu se gaseste sirul de caractere, se afiseaza mesajul "ERROR"
        fprintf(out, "ERROR\n");
        }
}

// Cauta de la mecanic in stanga pentru a gasi un anumit sir de caractere
void SEARCH_LEFT(TTren2 a, char *cuv, FILE *out) {
    TL2 aux = a->mecanic;															//pornesc cautarea din vagonul mecanicului
    int lenc = strlen(cuv);															//salvez lungimea sirului de caractere primit ca parametru (cuv) in variabila len_c

    int count = 1;																	//folosesc un contor care verifica daca am gasit sirul de caractere in lista sau nu
    if(aux->info == cuv[0]) {														//verific daca informatia din vagonul mecanicului se potriveste cu primul careacter din sir
        TL2 temp = aux->pre;														//folosesc un pointer temporar care porneste de la vagon precedent;
        count = 1;
        int i;
        for( i = 1; i < lenc && temp != a->santinela; i++, temp = temp->pre ) {		//cat timp mai exista caractere in sir (cuv) si nu ajung in santinela, parcurg lista de la dreapta la stanga
            if((temp->info == cuv[i])) {

            } else {
                count = 0;															//daca un caracter nu se potriveste cu elementul din sir, contorul devine 0
                break;
            }
        } if (i < lenc) {															//daca nu am citit tot sirul de caractere, contorul devine 0
            count = 0;
        }
        if(count == 1) {
            a->mecanic = temp->urm;													//daca am gasit sirul de caractere, mecanicul se muta in vagonul din dreapta (temp->urm)
            return ;
        }
    }
    if(a->mecanic->pre == a->santinela) {											//daca vagonul din stanga mecanicului este santinela, contorul devine 0 si nu intra in structura repetitiva
        count = 0;
    }
    for(aux = a->mecanic->pre; aux != a->santinela; aux = aux->pre) {				//pornesc din vagonul vecin al mecanicului, parcurg lista pana auxiliarul devine santinela
        TL2 temp = aux;																//folosesc un pointer temporar care porneste de la vagon aux
        count = 1;
        int i;
        for (i = 0; i < lenc && temp != a->santinela; temp = temp->pre, i++) {		//cat timp mai exista caractere in sir (cuv) si nu ajung in santinela, parcurg lista de la dreapta la stanga
            if((temp->info == cuv[i])) {

            } else {
                count = 0;															//daca un caracter nu se potriveste cu elementul din sir, contorul devine 0
                break;
            }
        }
        if(i < lenc) {																//daca nu am citit tot sirul de caractere, contorul devine 0
            count = 0;
        }
        if(count == 1) {
            a->mecanic = temp->urm;													//daca am gasit sirul de caractere, mecanicul se muta in vagonul din dreapta (temp->urm)
            return ;
        }
    }
    if(count == 0) {																//in cazul in care nu se gaseste sirul de caractere, se afiseaza mesajul "ERROR"
        fprintf(out, "ERROR\n");
        }
} // 11

void SWITCH(TCoada *c) {
    if(c->inc == NULL || c->sf == NULL) {											//verific daca coada primita nu contine elemente/ comenzi
        return ;
    } else if (c->inc == c->sf) {													//verific daca in coada se afla doar o singura comanda
        return ;
    }

    Tll p = c->inc;																	//folosesc un auxiliar p care porneste de la inceputul cozii si se opreste cand se intalneste cu variabila u
    Tll u = c->sf;																	//folosesc un auxiliar u care porneste de la sfarsitul cozii si se opreste atunci cand se intalneste cu p

    char *aux;																		//folosesc un sir de caractere auxiliar care va fi alocat dinamic si il voi folosi pentru a interschimba comenzile

    while(p != u && p->pre != u) {													//parcurg lista pana cand p si u ajung la acelasi element / pana cand ajung la mijlocul cozii
        int p_len = strlen(p->info.commd);
        int u_len = strlen(u->info.commd);

        aux = (char*)malloc(sizeof(char) * p_len);									//realoc zona de memorie ocupata de fiecare sir de caractere si interschimb sirurile
        strcpy(aux, p->info.commd);

        p->info.commd = realloc(p->info.commd, u_len + 1);
        strcpy(p->info.commd, u->info.commd);

        u->info.commd = realloc(u->info.commd, p_len + 1);
        strcpy(u->info.commd, aux);

        free(aux);

        p = p->urm;
        u = u->pre;
    }

} //6

void EXECUTE(TCoada *c, TTren2 a, FILE *out) {
    if(c->inc == NULL) {										//verific daca coada este nulla
        return ;
    }

    Tll aux = c->inc;														//folosesc un auxiliar aux care retine prima comanda; zona de memorie ocupate de aux va fi eliberata

    char *cuv = (char*)malloc(sizeof(char) * 101);							//aloc o zona de memorie pentru auxiliarul cuv
    if(!cuv) {
        return;
    }
    strcpy(cuv, c->inc->info.commd);										//copiez sirul decaractere citit din fisierul de input in cuv
    int len_cuv = strlen(c->inc->info.commd);
    char *p;

    p = strtok(cuv, " ");													//auxiliarul p va retine doa primele caractere pana la spatiu -> echivalent cu numele comenzii
    int r = strlen(p);														//r primeste lungimea comenzii
    
    switch (r) {															//verific lungimea comenzii; folosesc un switch pentru a parcurge mai eficient fiecare caz
        case CINCI: ;														//variabila x primeste doar caracterul de la sfarsitul sirului
        char x;
        x = c->inc->info.commd[r + 1];
            WRITEC(a, x);
            break;

        case SASE: ;
            char *sir;
            sir = (char*)malloc(sizeof(char) * (len_cuv - r + 1));		//aloc o zona de memorie pentru sirul de caractere pe care il voi cauta in lista
            strcpy(sir, c->inc->info.commd + r + 1);
            SEARCH(a, sir, out);
            free(sir);															//eliberez zona de memorie ocupata
            break;

        case NOUA:
            if(strncmp(c->inc->info.commd, "CLEAR_ALL", 9) == 0) {				//verific daca comanda primita este "CLEAR_ALL"
                CLEAR_ALL(&a);													//in caz afirmativ, voi apela functia CLEAR_ALL
            } else {
                MOVE_LEFT(a);													//altfel, voi apela functia MOVE_LEFT
            }
            break;

        case ZECE:
            if(strncmp(c->inc->info.commd, "MOVE_RIGHT", 10) == 0) {			//verific daca sirul de caractere primit este MOVE_RIGHT
                MOVE_RIGHT(a);													//in caz afirmativ, apelez functia MOVE_RIGHT
            } else {
                CLEAR_CELL(a);													//altfel, apelez functia CLEAR_CELL
            }
            break;

        case UNSPR:
            if(strncmp(c->inc->info.commd, "SEARCH_LEFT", 11) == 0) {			//verific daca comanda este "SEARCH_LEFT"
                char *sir;
                sir = (char*)malloc(sizeof(char) * (len_cuv - r + 1));			//aloc o zona de memorie pentru sirul de caractere pe care il voi cauta in lista
                strcpy(sir, c->inc->info.commd + r + 1);
                SEARCH_LEFT(a, sir, out);
                free(sir);														//eliberez zona de memorie ocupata
            } else {
                x = c->inc->info.commd[r + 1];									//altfel, apelez functia INSERT_LEFT
                INSERT_LEFT(a, x, out);
            }
                break;

        case DOISPR:
            if(strncmp(c->inc->info.commd, "SEARCH_RIGHT", 12) == 0) {			//verific daca comanda este SEARCH_RIGHT
                char *sir;
                sir = (char*)malloc(sizeof(char) * (len_cuv - r + 1));	        //aloc o zona de memorie pentru sirul de caractere pe care il voi cauta in lista
                strcpy(sir, c->inc->info.commd + r + 1);
                SEARCH_RIGHT(a, sir, out);
                free(sir);														//eliberez zona de memorie ocupata
            } else {
                x = c->inc->info.commd[r + 1];									//altfel, apelez functia INSERT_RIGHT
                INSERT_RIGHT(a, x);
            }
                break;
    }

    free(cuv);																	//eliberez zona de memorie ocupata de cuv

    c->inc = c->inc->urm;														//c->inc puncteaza catre urmatoarea comanda
    if(c->inc == NULL) {
        return ;
    } else {
        c->inc->pre = NULL;
    }

    free(aux);																	//eliberez zona de memorie ocupata de aux

}

// Eliberez din memorie coada
void FREE_COADA(TCoada **c) {
    if(!(*c)) {																	//verific daca coada primita este nulla
        return ;
    }
        Tll aux = (*c)->inc;
    if((*c)->inc == NULL) {

    } else if((*c)->inc == (*c)->sf) {											//eliberez zona de memorie ocupata de ultima comanda din lista
        free(aux);
    } else {
        Tll p = aux->urm;														//folosesc un auxiliar p, pentru a nu pierde referinta la urmatorul element din lista
        while((*c)->inc != NULL && p != NULL) {
            (*c)->inc = p;

            free(aux);															//eliberez zona de memorie ocupata de aux

            aux = p;															//parcurg lista
            p = p->urm;
            }
        }
}