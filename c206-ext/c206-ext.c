/*
 *  Předmět: Algoritmy (IAL) - FIT VUT v Brně
 *  Rozšíření pro příklad c206.c (Dvousměrně vázaný lineární seznam)
 *  Vytvořil: Daniel Dolejška, září 2024
 */

#include "c206-ext.h"

bool error_flag;
bool solved;

/**
 * Tato metoda simuluje příjem síťových paketů s určenou úrovní priority.
 * Přijaté pakety jsou zařazeny do odpovídajících front dle jejich priorit.
 * "Fronty" jsou v tomto cvičení reprezentovány dvousměrně vázanými seznamy
 * - ty totiž umožňují snazší úpravy pro již zařazené položky.
 *
 * Parametr `packetLists` obsahuje jednotlivé seznamy paketů (`QosPacketListPtr`).
 * Pokud fronta s odpovídající prioritou neexistuje, tato metoda ji alokuje
 * a inicializuje. Za jejich korektní uvolnení odpovídá volající.
 *
 * V případě, že by po zařazení paketu do seznamu počet prvků v cílovém seznamu
 * překročil stanovený MAX_PACKET_COUNT, dojde nejdříve k promazání položek seznamu.
 * V takovémto případě bude každá druhá položka ze seznamu zahozena nehledě
 * na její vlastní prioritu ovšem v pořadí přijetí.
 *
 * @param packetLists Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 * @param packet Ukazatel na strukturu přijatého paketu
 */
void receive_packet(DLList *packetLists, PacketPtr packet)
{
    if (packetLists == NULL)
    {
        return;
    }

    DLL_First(packetLists);
    while (DLL_IsActive(packetLists))
    {
        QosPacketListPtr curr_qos = (QosPacketListPtr)packetLists->activeElement->data;

        // jestli není stejná priorita, tak jdu na další prvek
        if (curr_qos->priority != packet->priority)
        {
            DLL_Next(packetLists);
            continue;
        }

        // jestli je list qos list plný, tak ho promažu
        if (curr_qos->list->currentLength >= MAX_PACKET_COUNT)
        {
            DLL_First(curr_qos->list);
            while (curr_qos->list->activeElement != NULL)
            {
                if (curr_qos->list->activeElement->nextElement != NULL)
                {
                    DLL_DeleteAfter(curr_qos->list);
                }
                else
                {
                    DLL_DeleteLast(curr_qos->list);
                }

                DLL_Next(curr_qos->list);
            }
        }

        // vložím packet do qos listu
        DLL_InsertLast(curr_qos->list, (long)packet);

        return;
    }

    // jestli se priorita nenašla, tak vytvořím nový qos list
    QosPacketListPtr new = (QosPacketListPtr)malloc(sizeof(QosPacketList));
    if (new == NULL)
    {
        return;
    }
    // nastavím prioritu
    new->priority = packet->priority;
    // vložím
    DLL_InsertLast(packetLists, (long)new);

    // a nový dllist
    new->list = malloc(sizeof(DLList));
    if (new->list == NULL)
    {
        return;
    }

    // inicializuju list
    DLL_Init(new->list);

    // vložím packet do qos listu
    DLL_InsertLast(new->list, (long)packet);
}

/**
 * Tato metoda simuluje výběr síťových paketů k odeslání. Výběr respektuje
 * relativní priority paketů mezi sebou, kde pakety s nejvyšší prioritou
 * jsou vždy odeslány nejdříve. Odesílání dále respektuje pořadí, ve kterém
 * byly pakety přijaty metodou `receive_packet`.
 *
 * Odeslané pakety jsou ze zdrojového seznamu při odeslání odstraněny.
 *
 * Parametr `packetLists` obsahuje ukazatele na jednotlivé seznamy paketů (`QosPacketListPtr`).
 * Parametr `outputPacketList` obsahuje ukazatele na odeslané pakety (`PacketPtr`).
 *
 * @param packetLists Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 * @param outputPacketList Ukazatel na seznam paketů k odeslání
 * @param maxPacketCount Maximální počet paketů k odeslání
 */
void send_packets(DLList *packetLists, DLList *outputPacketList, int maxPacketCount)
{
    solved = false; /* V případě řešení tohoto příkladu smažte tuto řádku! */
}
