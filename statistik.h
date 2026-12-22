#ifndef STATISTIK_H
#define STATISTIK_H

struct statistik;
typedef statistik *almtStatistik;

struct dataStatistik
{
    int matches;
    int wins;
    int losses;
    int kills;
    int deaths;
};

struct statistik
{
    dataStatistik data;
    almtStatistik next = nullptr;
    almtStatistik prev = nullptr;
};

struct listStatistik
{
    almtStatistik head = nullptr;
    almtStatistik tail = nullptr;
};

almtStatistik createStatistik(const dataStatistik &data);
bool insertLastStatistik(listStatistik &list, const dataStatistik &data);
void getAllStatistik(const listStatistik &list);
bool deleteStatistik(listStatistik &list);
almtStatistik searchStatistik(const listStatistik &list,
                              int matches = -1, int wins = -1,
                              int kills = -1, int deaths = -1);
void clearStatistik(listStatistik &list);
void updateStatistik(listStatistik &list, const dataStatistik &data);

#endif