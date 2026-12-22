#ifndef AGENT_H
#define AGENT_H

#include <string>
#include "statistik.h"

struct agent;
typedef agent* almtAgent;

struct agent
{
    std::string namaAgent;
    std::string role;
    listStatistik stat;
    almtAgent next = nullptr;
    almtAgent prev = nullptr;
};

struct listAgent
{
    almtAgent head = nullptr;
    almtAgent tail = nullptr;
};

almtAgent createAgent(const std::string &namaAgent, const std::string &role);
void insertLastAgent(listAgent &list, const std::string &namaAgent, const std::string &role = "");
almtAgent searchAgent(const listAgent &list, const std::string &namaAgent, const std::string &role = "");
bool deleteAgent(listAgent &list, const std::string &namaAgent);
void getAllAgent(const listAgent &list);
// dataStatistik stat = {0, 0, 0, 0};
void getAllAgentToPlayer(const listAgent &list);

#endif