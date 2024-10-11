/* c201.c **********************************************************************
** Téma: Jednosměrný lineární seznam
**
**                     Návrh a referenční implementace: Petr Přikryl, říjen 1994
**                                          Úpravy: Andrea Němcová listopad 1996
**                                                   Petr Přikryl, listopad 1997
**                                Přepracované zadání: Petr Přikryl, březen 1998
**                                  Přepis do jazyka C: Martin Tuček, říjen 2004
**                                              Úpravy: Kamil Jeřábek, září 2020
**                                                    Daniel Dolejška, září 2021
**                                                    Daniel Dolejška, září 2022
**
** Implementujte abstraktní datový typ jednosměrný lineární seznam.
** Užitečným obsahem prvku seznamu je celé číslo typu int.
** Seznam bude jako datová abstrakce reprezentován proměnnou typu List.
** Definici konstant a typů naleznete v hlavičkovém souboru c201.h.
**
** Vaším úkolem je implementovat následující operace, které spolu s výše
** uvedenou datovou částí abstrakce tvoří abstraktní datový typ List:
**
**      List_Dispose ....... zrušení všech prvků seznamu,
**      List_Init .......... inicializace seznamu před prvním použitím,
**      List_InsertFirst ... vložení prvku na začátek seznamu,
**      List_First ......... nastavení aktivity na první prvek,
**      List_GetFirst ...... vrací hodnotu prvního prvku,
**      List_DeleteFirst ... zruší první prvek seznamu,
**      List_DeleteAfter ... ruší prvek za aktivním prvkem,
**      List_InsertAfter ... vloží nový prvek za aktivní prvek seznamu,
**      List_GetValue ...... vrací hodnotu aktivního prvku,
**      List_SetValue ...... přepíše obsah aktivního prvku novou hodnotou,
**      List_Next .......... posune aktivitu na další prvek seznamu,
**      List_IsActive ...... zjišťuje aktivitu seznamu.
**
** Nemusíte ošetřovat situaci, kdy místo legálního ukazatele na seznam předá
** někdo jako parametr hodnotu NULL.
**
** Svou implementaci vhodně komentujte!
**/

#include "c201.h"

#include <stdio.h>  // printf
#include <stdlib.h> // malloc, free

bool error_flag;
bool solved;

/**
 * Vytiskne upozornění na to, že došlo k chybě. Nastaví error_flag na logickou 1.
 * Tato funkce bude volána z některých dále implementovaných operací.
 */
void List_Error(void)
{
    printf("*ERROR* The program has performed an illegal operation.\n");
    error_flag = true;
}

/**
 * Provede inicializaci seznamu list před jeho prvním použitím (tzn. žádná
 * z následujících funkcí nebude volána nad neinicializovaným seznamem).
 * Tato inicializace se nikdy nebude provádět nad již inicializovaným
 * seznamem, a proto tuto možnost neošetřujte. Vždy předpokládejte,
 * že neinicializované proměnné mají nedefinovanou hodnotu.
 *
 * @param list Ukazatel na strukturu jednosměrně vázaného seznamu
 */
void List_Init(List *list)
{
    list->firstElement = NULL;
    list->activeElement = NULL;
    list->currentLength = 0;
}

/**
 * Zruší všechny prvky seznamu list a uvede seznam list do stavu, v jakém se nacházel
 * po inicializaci. Veškerá paměť používaná prvky seznamu list bude korektně
 * uvolněna voláním operace free.
 *
 * @param list Ukazatel na inicializovanou strukturu jednosměrně vázaného seznamu
 **/
void List_Dispose(List *list)
{
    // loopuju od prvního elementu a postupně je uvolňuju, dokud není následující element NULL 
    // nextElement = NULL znamená, že jsem na konci listu a už není co dalšího uvolňovat
    ListElementPtr curr = list->firstElement;

    while (curr != NULL)
    {
        ListElementPtr next = curr->nextElement;

        // zničím aktivní element z existence
        curr->nextElement = NULL;
        curr->data = 0;
        free(curr);

        curr = next;
    }

    // uvádíme list do stavu, ve kterém se nacházel po inicializaci.
    // mohl jsem tu zavolat List_Init, ale v pozdějším úkolu se píše, že nemám využívat implementované funkce,
    // tak jsem to radši nedělal
    list->firstElement = NULL;
    list->activeElement = NULL;
    list->currentLength = 0;
}

/**
 * Vloží prvek s hodnotou data na začátek seznamu list.
 * V případě, že není dostatek paměti pro nový prvek při operaci malloc,
 * volá funkci List_Error().
 *
 * @param list Ukazatel na inicializovanou strukturu jednosměrně vázaného seznamu
 * @param data Hodnota k vložení na začátek seznamu
 */
void List_InsertFirst(List *list, int data)
{
    // alokuju nový element
    ListElementPtr new = (ListElementPtr)malloc(sizeof(struct ListElement));
    if (new == NULL)
    {
        List_Error();
        return;
    }

    // nastavím hodnoty nového elementu
    new->data = data;
    new->nextElement = list->firstElement;
    // změním první element na můj nový element a přičtu velikost listu
    list->firstElement = new;
    list->currentLength++;
}

/**
 * Nastaví aktivitu seznamu list na jeho první prvek.
 * Funkci implementujte jako jediný příkaz, aniž byste testovali,
 * zda je seznam list prázdný.
 * @param list Ukazatel na inicializovanou strukturu jednosměrně vázaného seznamu
 */
void List_First(List *list)
{
    // nastavím aktivní element na první element
    list->activeElement = list->firstElement;
}

/**
 * Prostřednictvím parametru dataPtr vrátí hodnotu prvního prvku seznamu list.
 * Pokud je seznam list prázdný, volá funkci List_Error().
 *
 * @param list Ukazatel na inicializovanou strukturu jednosměrně vázaného seznamu
 * @param dataPtr Ukazatel na cílovou proměnnou
 */
void List_GetFirst(List *list, int *dataPtr)
{
    if (list->currentLength <= 0)
    {
        List_Error();
        return;
    }

    // hodnotu dataPtr nastavím na hodnotu prvního elementu
    *dataPtr = list->firstElement->data;
}

/**
 * Zruší první prvek seznamu list a uvolní jím používanou paměť.
 * Pokud byl rušený prvek aktivní, aktivita seznamu se ztrácí.
 * Pokud byl seznam list prázdný, nic se neděje.
 *
 * @param list Ukazatel na inicializovanou strukturu jednosměrně vázaného seznamu
 */
void List_DeleteFirst(List *list)
{
    if (list->currentLength <= 0)
    {
        return;
    }

    if (list->firstElement == list->activeElement)
    {
        list->activeElement = NULL;
    }

    // uložím si ukazatel na první element
    ListElementPtr tmp = list->firstElement;
    // nastavím první element na následující element
    list->firstElement = tmp->nextElement;
    // předchozí první element zničím a uvolním a zmenším velikost listu
    tmp->nextElement = NULL;
    tmp->data = 0;
    free(tmp);
    list->currentLength--;
}

/**
 * Zruší prvek seznamu list za aktivním prvkem a uvolní jím používanou paměť.
 * Pokud není seznam list aktivní nebo pokud je aktivní poslední prvek seznamu list,
 * nic se neděje.
 *
 * @param list Ukazatel na inicializovanou strukturu jednosměrně vázaného seznamu
 */
void List_DeleteAfter(List *list)
{
    if (list->activeElement == NULL || list->activeElement->nextElement == NULL)
    {
        return;
    }

    // uložím si ukazatel na element po aktivním elementu
    ListElementPtr tmp = list->activeElement->nextElement;
    // nastavím element po aktiviním elementu na následující element
    list->activeElement->nextElement = tmp->nextElement;
    // předchozí následující element zničím a uvolním a zmenším velikost listu
    tmp->nextElement = NULL;
    tmp->data = 0;
    free(tmp);
    list->currentLength--;
}

/**
 * Vloží prvek s hodnotou data za aktivní prvek seznamu list.
 * Pokud nebyl seznam list aktivní, nic se neděje!
 * V případě, že není dostatek paměti pro nový prvek při operaci malloc,
 * zavolá funkci List_Error().
 *
 * @param list Ukazatel na inicializovanou strukturu jednosměrně vázaného seznamu
 * @param data Hodnota k vložení do seznamu za právě aktivní prvek
 */
void List_InsertAfter(List *list, int data)
{
    if (list->activeElement == NULL)
    {
        return;
    }

    // alokuju nový prvek
    ListElementPtr new = (ListElementPtr)malloc(sizeof(struct ListElement));
    if (new == NULL)
    {
        List_Error();
        return;
    }

    // nastavím hodnoty nového prvku
    new->data = data;
    new->nextElement = list->activeElement->nextElement;
    // změním element po aktivním na můj nový element a přičtu velikost listu
    list->activeElement->nextElement = new;
    list->currentLength++;
}

/**
 * Prostřednictvím parametru dataPtr vrátí hodnotu aktivního prvku seznamu list.
 * Pokud seznam není aktivní, zavolá funkci List_Error().
 *
 * @param list Ukazatel na inicializovanou strukturu jednosměrně vázaného seznamu
 * @param dataPtr Ukazatel na cílovou proměnnou
 */
void List_GetValue(List *list, int *dataPtr)
{
    if (list->activeElement == NULL)
    {
        List_Error();
        return;
    }

    // hodnotu dataPtr nastavím na hodnotu aktivního elementu
    *dataPtr = list->activeElement->data;
}

/**
 * Přepíše data aktivního prvku seznamu list hodnotou data.
 * Pokud seznam list není aktivní, nedělá nic!
 *
 * @param list Ukazatel na inicializovanou strukturu jednosměrně vázaného seznamu
 * @param data Nová hodnota právě aktivního prvku
 */
void List_SetValue(List *list, int data)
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
 * Všimněte si, že touto operací se může aktivní seznam stát neaktivním.
 * Pokud není předaný seznam list aktivní, nedělá funkce nic.
 *
 * @param list Ukazatel na inicializovanou strukturu jednosměrně vázaného seznamu
 */
void List_Next(List *list)
{
    if (list->activeElement == NULL)
    {
        return;
    }

    // nastavím aktivní element na následující element po aktivním
    list->activeElement = list->activeElement->nextElement;
}

/**
 * Je-li seznam list aktivní, vrací nenulovou hodnotu, jinak vrací 0.
 * Tuto funkci je vhodné implementovat jedním příkazem return.
 *
 * @param list Ukazatel na inicializovanou strukturu jednosměrně vázaného seznamu
 */
int List_IsActive(List *list)
{
    return list->activeElement != NULL;
}

/* Konec c201.c */
