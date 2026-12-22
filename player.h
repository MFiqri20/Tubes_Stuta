#ifndef PLAYER_H
#define PLAYER_H

#include <string>
#include "agent.h"

struct player;
typedef player* almtPlayer;

struct relasi;
typedef relasi* almtRelasi;

// Node relasi : menunjuk ke agent di list A (bukan salinan)
struct relasi
{
    almtAgent child = nullptr;
    listStatistik stat;
    almtRelasi next = nullptr;
    almtRelasi prev = nullptr;
};

struct listRelasi
{
    almtRelasi head = nullptr;
    almtRelasi tail = nullptr;
};

struct player
{
    std::string namaPlayer;
    listRelasi daftarRelasi;
    almtPlayer next = nullptr;
    almtPlayer prev = nullptr;
};

struct listPlayer
{
    almtPlayer head = nullptr;
    almtPlayer tail = nullptr;
};

almtPlayer createPlayer(const std::string &namaPlayer);
void insertLastPlayer(listPlayer &list, const std::string &namaPlayer);
almtPlayer searchPlayer(const listPlayer &list, const std::string &namaPlayer);
bool deletePlayer(listPlayer &list, const std::string &namaPlayer);
void getAllPlayer(const listPlayer &list);
void createAgentUnik(listAgent &LA, const std::string &namaAgent, const std::string &role);
void createPlayerUnik(listPlayer &LP, const std::string &namaPlayer);
almtRelasi searchRelasi(almtPlayer ap, const std::string &namaAgent);
bool connectRelation(listAgent &LA, listPlayer &LP, const std::string &namaAgent, const std::string &namaPlayer);
bool disconnectRelation(listPlayer &LP, const std::string &namaPlayer, const std::string &namaAgent);
bool deleteAgentToPlayer(listPlayer &LP, const std::string &namaAgent);
bool deleteStatistikPlayer(listPlayer &LP, const std::string &namaPlayer, const std::string &namaAgent);
void getAllStatistikPlayer(listPlayer &LP, const std::string &namaPlayer);
void getAllAgentWithPlayer(const listAgent &LA, const listPlayer &LP);
void getPlayerByAgent(const listPlayer &LP, const std::string &namaAgent);
void countRelasiPlayer(const listPlayer &LP);
int countRelasiAgent(const listPlayer &LP, const std::string &namaAgent);
int countAgentTanpaRelasi(const listAgent &LA, const listPlayer &LP);
bool editRelasi(listAgent &LA, listPlayer &LP, const std::string &namaPlayer,
                const std::string &agentLama, const std::string &agentBaru);

#endif