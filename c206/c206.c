/* ******************************* c206.c *********************************** */
/*  Předmět: Algoritmy (IAL) - FIT VUT v Brně                                 */
/*  Úkol: c206 - Dvousměrně vázaný lineární seznam                            */
/*  Návrh a referenční implementace: Bohuslav Křena, říjen 2001               */
/*  Vytvořil: Martin Tuček, říjen 2004                                        */
/*  Upravil: Kamil Jeřábek, září 2020                                         */
/*           Daniel Dolejška, září 2021                                       */
/*           Daniel Dolejška, září 2022                                       */
/* ************************************************************************** */
/*
** Implementujte abstraktní datový typ dvousměrně vázaný lineární seznam.
** Užitečným obsahem prvku seznamu je hodnota typu int. Seznam bude jako datová
** abstrakce reprezentován proměnnou typu DLList (DL znamená Doubly-Linked
** a slouží pro odlišení jmen konstant, typů a funkcí od jmen u jednosměrně
** vázaného lineárního seznamu). Definici konstant a typů naleznete
** v hlavičkovém souboru c206.h.
**
** Vaším úkolem je implementovat následující operace, které spolu s výše
** uvedenou datovou částí abstrakce tvoří abstraktní datový typ obousměrně
** vázaný lineární seznam:
**
**      DLL_Init ........... inicializace seznamu před prvním použitím,
**      DLL_Dispose ........ zrušení všech prvků seznamu,
**      DLL_InsertFirst .... vložení prvku na začátek seznamu,
**      DLL_InsertLast ..... vložení prvku na konec seznamu,
**      DLL_First .......... nastavení aktivity na první prvek,
**      DLL_Last ........... nastavení aktivity na poslední prvek,
**      DLL_GetFirst ....... vrací hodnotu prvního prvku,
**      DLL_GetLast ........ vrací hodnotu posledního prvku,
**      DLL_DeleteFirst .... zruší první prvek seznamu,
**      DLL_DeleteLast ..... zruší poslední prvek seznamu,
**      DLL_DeleteAfter .... ruší prvek za aktivním prvkem,
**      DLL_DeleteBefore ... ruší prvek před aktivním prvkem,
**      DLL_InsertAfter .... vloží nový prvek za aktivní prvek seznamu,
**      DLL_InsertBefore ... vloží nový prvek před aktivní prvek seznamu,
**      DLL_GetValue ....... vrací hodnotu aktivního prvku,
**      DLL_SetValue ....... přepíše obsah aktivního prvku novou hodnotou,
**      DLL_Previous ....... posune aktivitu na předchozí prvek seznamu,
**      DLL_Next ........... posune aktivitu na další prvek seznamu,
**      DLL_IsActive ....... zjišťuje aktivitu seznamu.
**
** Při implementaci jednotlivých funkcí nevolejte žádnou z funkcí
** implementovaných v rámci tohoto příkladu, není-li u funkce explicitně
** uvedeno něco jiného.
**
** Nemusíte ošetřovat situaci, kdy místo legálního ukazatele na seznam
** předá někdo jako parametr hodnotu NULL.
**
** Svou implementaci vhodně komentujte!
**
** Terminologická poznámka: Jazyk C nepoužívá pojem procedura.
** Proto zde používáme pojem funkce i pro operace, které by byly
** v algoritmickém jazyce Pascalovského typu implemenovány jako procedury
** (v jazyce C procedurám odpovídají funkce vracející typ void).
**
**/

#include "c206.h"

bool error_flag;
bool solved;

/**
 * Vytiskne upozornění na to, že došlo k chybě.
 * Tato funkce bude volána z některých dále implementovaných operací.
 */
void DLL_Error(void)
{
    printf("*ERROR* The program has performed an illegal operation.\n");
    error_flag = true;
}

/**
 * Provede inicializaci seznamu list před jeho prvním použitím (tzn. žádná
 * z následujících funkcí nebude volána nad neinicializovaným seznamem).
 * Tato inicializace se nikdy nebude provádět nad již inicializovaným seznamem,
 * a proto tuto možnost neošetřujte.
 * Vždy předpokládejte, že neinicializované proměnné mají nedefinovanou hodnotu.
 *
 * @param list Ukazatel na strukturu dvousměrně vázaného seznamu
 */
void DLL_Init(DLList *list)
{
    // nastavím ukazatele aby nikam neukazovaly
    list->firstElement = NULL;
    list->activeElement = NULL;
    list->lastElement = NULL;
    // nastavím velikost na 0
    list->currentLength = 0;
}

/**
 * Zruší všechny prvky seznamu list a uvede seznam do stavu, v jakém se nacházel
 * po inicializaci.
 * Rušené prvky seznamu budou korektně uvolněny voláním operace free.
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 */
void DLL_Dispose(DLList *list)
{
    // loopuju od prvního elementu a postupně uvolňuju elementy, dokud není následující element NULL
    // nextElement = NULL znamená, že jsem na konci listu a už není co dalšího uvolňovat
    DLLElementPtr curr = list->firstElement;

    while (curr != NULL)
    {
        DLLElementPtr next = curr->nextElement;

        curr->previousElement = NULL;
        curr->nextElement = NULL;
        curr->data = 0;
        free(curr);

        curr = next;
    }

    // uvádíme list do stavu, ve kterém se nacházel po inicializaci.
    // mohl jsem tu zavolat List_Init, ale píše se, že nemám využívat implementované funkce
    list->firstElement = NULL;
    list->activeElement = NULL;
    list->lastElement = NULL;
    list->currentLength = 0;
}

/**
 * Vloží nový prvek na začátek seznamu list.
 * V případě, že není dostatek paměti pro nový prvek při operaci malloc,
 * volá funkci DLL_Error().
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 * @param data Hodnota k vložení na začátek seznamu
 */
void DLL_InsertFirst(DLList *list, long data)
{
    // alokuju nový element
    DLLElementPtr new = (DLLElementPtr)malloc(sizeof(struct DLLElement));
    if (new == NULL)
    {
        DLL_Error();
        return;
    }

    // nastavím hodnoty nového elementu
    new->data = data;
    new->nextElement = list->firstElement;
    new->previousElement = NULL;

    // pokud má seznam první element, nastavím jeho předchůdce na nový element
    if (list->firstElement != NULL)
    {
        list->firstElement->previousElement = new;
    }

    // pokud seznam nemá poslední element nastavím ho na nový element
    if (list->lastElement == NULL)
    {
        list->lastElement = new;
    }

    // první element nastavím na nový element a přičtu velikost
    list->firstElement = new;
    list->currentLength++;
}

/**
 * Vloží nový prvek na konec seznamu list (symetrická operace k DLL_InsertFirst).
 * V případě, že není dostatek paměti pro nový prvek při operaci malloc,
 * volá funkci DLL_Error().
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 * @param data Hodnota k vložení na konec seznamu
 */
void DLL_InsertLast(DLList *list, long data)
{
    // alokuju nový element
    DLLElementPtr new = (DLLElementPtr)malloc(sizeof(struct DLLElement));
    if (new == NULL)
    {
        DLL_Error();
        return;
    }

    // nastavím hodnoty nového elementu
    new->data = data;
    new->nextElement = NULL;
    new->previousElement = list->lastElement;

    // pokud má seznam poslední element, nastavím jeho následníka na nový element
    if (list->lastElement != NULL)
    {
        list->lastElement->nextElement = new;
    }

    // pokud seznam nemá první element nastavím ho na nový element
    if (list->firstElement == NULL)
    {
        list->firstElement = new;
    }

    // poslední element nastavím na nový element a přičtu velikost
    list->lastElement = new;
    list->currentLength++;
}

/**
 * Nastaví první prvek seznamu list jako aktivní.
 * Funkci implementujte jako jediný příkaz, aniž byste testovali,
 * zda je seznam list prázdný.
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 */
void DLL_First(DLList *list)
{
    // nastavím aktivní element na první element
    list->activeElement = list->firstElement;
}

/**
 * Nastaví poslední prvek seznamu list jako aktivní.
 * Funkci implementujte jako jediný příkaz, aniž byste testovali,
 * zda je seznam list prázdný.
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 */
void DLL_Last(DLList *list)
{
    // nastavím aktivní element na poslední element
    list->activeElement = list->lastElement;
}

/**
 * Prostřednictvím parametru dataPtr vrátí hodnotu prvního prvku seznamu list.
 * Pokud je seznam list prázdný, volá funkci DLL_Error().
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 * @param dataPtr Ukazatel na cílovou proměnnou
 */
void DLL_GetFirst(DLList *list, long *dataPtr)
{
    if (list->currentLength <= 0)
    {
        DLL_Error();
        return;
    }

    // hodnotu dataPtr nastavím na hodnotu prvního elementu
    *dataPtr = list->firstElement->data;
}

/**
 * Prostřednictvím parametru dataPtr vrátí hodnotu posledního prvku seznamu list.
 * Pokud je seznam list prázdný, volá funkci DLL_Error().
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 * @param dataPtr Ukazatel na cílovou proměnnou
 */
void DLL_GetLast(DLList *list, long *dataPtr)
{
    if (list->currentLength <= 0)
    {
        DLL_Error();
        return;
    }

    // hodnotu dataPtr nastavím na hodnotu posledního elementu
    *dataPtr = list->lastElement->data;
}

/**
 * Zruší první prvek seznamu list.
 * Pokud byl první prvek aktivní, aktivita se ztrácí.
 * Pokud byl seznam list prázdný, nic se neděje.
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 */
void DLL_DeleteFirst(DLList *list)
{
    if (list->firstElement == list->activeElement)
    {
        list->activeElement = NULL;
    }

    if (list->currentLength <= 0)
    {
        return;
    }

    // uložím si ukazatel na první element
    DLLElementPtr tmp = list->firstElement;
    // nastavím první element na element na jeho následníka
    list->firstElement = tmp->nextElement;

    // jestli první element neexistuje, tak neexistuje ani poslední
    if (list->firstElement == NULL)
    {
        list->lastElement = NULL;
    }
    else // jestli existuje první element, tak jeho předchůdce nastavím na NULL
    {
        list->firstElement->previousElement = NULL;
    }

    // uvolním předchozí první element a zmenším velikost
    tmp->previousElement = NULL;
    tmp->nextElement = NULL;
    tmp->data = 0;
    free(tmp);
    list->currentLength--;
}

/**
 * Zruší poslední prvek seznamu list.
 * Pokud byl poslední prvek aktivní, aktivita seznamu se ztrácí.
 * Pokud byl seznam list prázdný, nic se neděje.
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 */
void DLL_DeleteLast(DLList *list)
{
    if (list->lastElement == list->activeElement)
    {
        list->activeElement = NULL;
    }

    if (list->currentLength <= 0)
    {
        return;
    }

    // uložím si ukazatel na poslední element
    DLLElementPtr tmp = list->lastElement;
    // nastavím poslední element na jeho předchůdce
    list->lastElement = tmp->previousElement;

    // jestli list nemá poslední element, tak nemá ani první element
    if (list->lastElement == NULL)
    {
        list->firstElement = NULL;
    }
    else // jestli existuje poslední element, tak jeho následující element nastavím na NULL
    {
        list->lastElement->nextElement = NULL;
    }

    // uvolním předchozí poslední element a zmenším velikost
    tmp->previousElement = NULL;
    tmp->nextElement = NULL;
    tmp->data = 0;
    free(tmp);
    list->currentLength--;
}

/**
 * Zruší prvek seznamu list za aktivním prvkem.
 * Pokud je seznam list neaktivní nebo pokud je aktivní prvek
 * posledním prvkem seznamu, nic se neděje.
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 */
void DLL_DeleteAfter(DLList *list)
{
    if (list->activeElement == NULL || list->activeElement == list->lastElement)
    {
        return;
    }

    // uložím si ukazatel na následníka aktivního elementu
    DLLElementPtr tmp = list->activeElement->nextElement;
    // nastavím následníka aktivního elementu na následníka předchozího následníka elementu po aktivním elementu
    list->activeElement->nextElement = tmp->nextElement;

    // pokud má aktivní element následníka tak nastavím následníkův předchozí element na aktivní element
    if (list->activeElement->nextElement != NULL)
    {
        list->activeElement->nextElement->previousElement = list->activeElement;
    }
    else // pokud nemá aktivní element následníka, tak je aktivní element poslední
    {
        list->lastElement = list->activeElement;
    }

    // uvolním předchozího následníka aktivního elementu a zmenším velikost
    tmp->previousElement = NULL;
    tmp->nextElement = NULL;
    tmp->data = 0;
    free(tmp);
    list->currentLength--;
}

/**
 * Zruší prvek před aktivním prvkem seznamu list .
 * Pokud je seznam list neaktivní nebo pokud je aktivní prvek
 * prvním prvkem seznamu, nic se neděje.
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 */
void DLL_DeleteBefore(DLList *list)
{
    if (list->activeElement == NULL || list->activeElement == list->firstElement)
    {
        return;
    }

    // uložím si ukazatel na předchůdce aktivního elementu
    DLLElementPtr tmp = list->activeElement->previousElement;
    // nastavím předchůdce aktivního elementu na předchůdce předchozího předchůdce elementu před aktivním elementem
    list->activeElement->previousElement = tmp->previousElement;

    // pokud má aktivní element předchůdce tak nastavím předchůdcův následující element na aktivní element
    if (list->activeElement->previousElement != NULL)
    {
        list->activeElement->previousElement->nextElement = list->activeElement;
    }
    else // pokud nemá aktivní element předchůdce, tak je aktivní element první
    {
        list->firstElement = list->activeElement;
    }

    // uvolním předchozího předchůdce aktivního elementu a zmenším velikost
    tmp->previousElement = NULL;
    tmp->nextElement = NULL;
    tmp->data = 0;
    free(tmp);
    list->currentLength--;
}

/**
 * Vloží prvek za aktivní prvek seznamu list.
 * Pokud nebyl seznam list aktivní, nic se neděje.
 * V případě, že není dostatek paměti pro nový prvek při operaci malloc,
 * volá funkci DLL_Error().
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 * @param data Hodnota k vložení do seznamu za právě aktivní prvek
 */
void DLL_InsertAfter(DLList *list, long data)
{
    if (list->activeElement == NULL)
    {
        return;
    }

    // alokuju nový element
    DLLElementPtr new = (DLLElementPtr)malloc(sizeof(struct DLLElement));
    if (new == NULL)
    {
        DLL_Error();
        return;
    }

    // nastavím data nového elementu
    new->data = data;
    new->previousElement = list->activeElement;
    new->nextElement = list->activeElement->nextElement;
    // pokud existuje následník aktivního elementu nastavím jeho předchozí element na nový element
    if (list->activeElement->nextElement != NULL)
    {
        list->activeElement->nextElement->previousElement = new;
    }
    else // pokud neexistuje, tak je nový element poslední element
    {
        list->lastElement = new;
    }

    // nastavím následníka aktivního elementu na nový element a zvýším velikost
    list->activeElement->nextElement = new;
    list->currentLength++;
}

/**
 * Vloží prvek před aktivní prvek seznamu list.
 * Pokud nebyl seznam list aktivní, nic se neděje.
 * V případě, že není dostatek paměti pro nový prvek při operaci malloc,
 * volá funkci DLL_Error().
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 * @param data Hodnota k vložení do seznamu před právě aktivní prvek
 */
void DLL_InsertBefore(DLList *list, long data)
{
    if (list->activeElement == NULL)
    {
        return;
    }

    // alokuju nový element
    DLLElementPtr new = (DLLElementPtr)malloc(sizeof(struct DLLElement));
    if (new == NULL)
    {
        DLL_Error();
        return;
    }

    // nastavím data nového elementu
    new->data = data;
    new->nextElement = list->activeElement;
    new->previousElement = list->activeElement->previousElement;

    // pokud existuje předchůdce aktivního elementu nastavím jeho následující element na nový element
    if (list->activeElement->previousElement != NULL)
    {
        list->activeElement->previousElement->nextElement = new;
    }
    else // pokud neexistuje, tak je nový element první element
    {
        list->firstElement = new;
    }

    // nastavím předchůdce aktivního elementu na nový element a zvýším velikost
    list->activeElement->previousElement = new;
    list->currentLength++;
}

/**
 * Prostřednictvím parametru dataPtr vrátí hodnotu aktivního prvku seznamu list.
 * Pokud seznam list není aktivní, volá funkci DLL_Error ().
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 * @param dataPtr Ukazatel na cílovou proměnnou
 */
void DLL_GetValue(DLList *list, long *dataPtr)
{
    if (list->activeElement == NULL)
    {
        DLL_Error();
        return;
    }

    // hodnotu dataPtr nastavím na hodnotu aktivního elementu
    *dataPtr = list->activeElement->data;
}

/**
 * Přepíše obsah aktivního prvku seznamu list.
 * Pokud seznam list není aktivní, nedělá nic.
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 * @param data Nová hodnota právě aktivního prvku
 */
void DLL_SetValue(DLList *list, long data)
{
    if (list->activeElement == NULL)
    {
        return;
    }

    // nastavím hodnotu aktivního elementu na data
    list->activeElement->data = data;
}

/**
 * Posune aktivitu na následující prvek seznamu list.
 * Není-li seznam aktivní, nedělá nic.
 * Všimněte si, že při aktivitě na posledním prvku se seznam stane neaktivním.
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 */
void DLL_Next(DLList *list)
{
    if (list->activeElement == NULL)
    {
        return;
    }

    // posunu aktivní element na následující element
    list->activeElement = list->activeElement->nextElement;
}

/**
 * Posune aktivitu na předchozí prvek seznamu list.
 * Není-li seznam aktivní, nedělá nic.
 * Všimněte si, že při aktivitě na prvním prvku se seznam stane neaktivním.
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 */
void DLL_Previous(DLList *list)
{
    if (list->activeElement == NULL)
    {
        return;
    }

    // posunu aktivní element na předchozí element
    list->activeElement = list->activeElement->previousElement;
}

/**
 * Je-li seznam list aktivní, vrací nenulovou hodnotu, jinak vrací 0.
 * Funkci je vhodné implementovat jedním příkazem return.
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 *
 * @returns Nenulovou hodnotu v případě aktivity prvku seznamu, jinak nulu
 */
bool DLL_IsActive(DLList *list)
{
    // vrátí 1 pokud aktivní element existuje, jinak 0
    return list->activeElement != NULL;
}

/* Konec c206.c */
