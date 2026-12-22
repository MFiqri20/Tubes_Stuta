#include <iostream>
#include "statistik.h"

almtStatistik createStatistik(const dataStatistik &data)
{
    almtStatistik as = new statistik;

    as->data = data;
    as->next = nullptr;
    as->prev = nullptr;

    return as;
};

bool insertLastStatistik(listStatistik &list, const dataStatistik &data)
{
    almtStatistik as = createStatistik(data);
    if (list.head == nullptr)
    {
        list.head = as;
        list.tail = as;
    }
    else
    {
        as->prev = list.tail;
        list.tail->next = as;
        list.tail = as;
    }
    return true;
};

almtStatistik searchStatistik(const listStatistik &list, int matches, int wins, int kills, int deaths)
{
    almtStatistik as = list.head;

    while (as != nullptr)
    {
        bool correctMatch = (matches == -1 || as->data.matches == matches);
        bool correctWins = (wins == -1 || as->data.wins == wins);
        bool correctKills = (kills == -1 || as->data.kills == kills);
        bool correctDeaths = (deaths == -1 || as->data.deaths == deaths);

        if (correctMatch && correctWins && correctKills && correctDeaths)
            return as;
        ;
        as = as->next;
    }

    return as;
}

bool deleteStatistik(listStatistik &LS)
{
    if (LS.head == nullptr)
        return false;
    almtStatistik target = LS.tail;
    if (LS.head == LS.tail)
    {
        LS.head = nullptr;
        LS.tail = nullptr;
    }
    else
    {
        LS.tail = target->prev;
        LS.tail->next = nullptr;
    }
    delete target;
    return true;
}

void clearStatistik(listStatistik &list)
{
    almtStatistik as = list.head;
    while (as != nullptr)
    {
        almtStatistik next = as->next;
        delete as;
        as = next;
    }
    list.head = nullptr;
    list.tail = nullptr;
}

void getAllStatistik(const listStatistik &list)
{
    if (list.head == nullptr)
    {
        std::cout << "  Belum ada statistik.\n";
        return;
    }
    int i = 1;
    for (almtStatistik as = list.head; as != nullptr; as = as->next)
    {
        std::cout << "  [" << i++ << "] "
                  << "Matches: " << as->data.matches
                  << " | Wins: " << as->data.wins
                  << " | Losses: " << as->data.losses
                  << " | Kills: " << as->data.kills
                  << " | Deaths: " << as->data.deaths << "\n";
    }
}

void updateStatistik(listStatistik &list, const dataStatistik &data)
{
    if (list.head == nullptr)
    {
        insertLastStatistik(list, data);
        return;
    }
    list.head->data.matches += data.matches;
    list.head->data.wins += data.wins;
    list.head->data.losses += data.losses;
    list.head->data.kills += data.kills;
    list.head->data.deaths += data.deaths;
}