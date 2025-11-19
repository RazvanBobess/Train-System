/*BOBES RAZVAN - 315CB*/
typedef struct info 
{
    char *commd; //sir de caractere = 0 comanda din coada
} TC2; // Structura TC2 o folosesc pentru a retine sirul de cracter, care va reprezenta comanda din coada, intr-o structura

typedef struct vagon
{
    char info; // informatia din vagonul curent
    struct vagon* urm; //urm puncteaza catre urmatorul vagon din lista
    struct vagon* pre; //pre puncteaza catre vagonul precedent din lista
} TVagon2, *TL2; // Structura unei liste dublu inlantuite de tip vagon

typedef struct tren
{
    TL2 santinela; // reprezinta structura unei liste dublu inlantuite circulare care contine o santinela
    TVagon2 *mecanic; // pointer care puncteaza catre vagonul mecanicului 
} *TTren2, TTren; // Structura unui tren cu santinela si un pointer mecanic care puncteaza catre vagonul in care se afla mecanicul

typedef struct lista
{
    TC2 info;
    struct lista *urm; // puncteaza catre urmatoarea comanda din lista de comenzi
    struct lista *pre; // puncteaza catre comanda precedenta din lista de comenzi
} TLista, *Tll;

typedef struct coada
{
    Tll sf; // puncteaza catre ultima comanda din lista de comenzi
    Tll inc; // puncteaza catre prima comanda din lista de comenzi
} TCoada;

TTren2 InitTs();
TCoada* InitQL();
void InitLComenzi(TCoada *c, char *cuv);
TTren2 InitTtot();

void SHOW_CURRENT(TTren2 a, FILE *out);
void SHOW(TTren2 a, FILE *out);
void SHOW_COADA(TCoada *c);

void INSERT_RIGHT(TTren2 a, char x);
void INSERT_LEFT(TTren2 a, char x, FILE *out);
void MOVE_RIGHT(TTren2 a);
void MOVE_LEFT(TTren2 a);
void WRITEC(TTren2 a, char x);

void CLEAR_CELL(TTren2 a);
void CLEAR_ALL(TTren2 *a);
void EXECUTE(TCoada *c, TTren2 a, FILE *out);

void SEARCH(TTren2 a, char *cuv, FILE *out);
void SEARCH_LEFT(TTren2 a, char *cuv, FILE *out);
void SEARCH_RIGHT(TTren2 a, char *cuv, FILE *out);
void SWITCH(TCoada *c);
void FREE_COADA(TCoada **c);