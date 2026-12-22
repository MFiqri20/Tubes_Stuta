#include <iostream>
#include <iomanip>
#include "agent.h"

almtAgent createAgent(const std::string &namaAgent, const std::string &role)
{
    almtAgent ag = new agent;

    ag->namaAgent = namaAgent;
    ag->role = role;
    ag->next = nullptr;
    ag->prev = nullptr;

    dataStatistik statAwal = {0,0,0,0};
    insertLastStatistik(ag->stat, statAwal);
    return ag;
};

void insertLastAgent(listAgent &list, const std::string &namaAgent, const std::string &role)
{
    almtAgent ag = createAgent(namaAgent, role);

    if (list.head == nullptr)
    {
        list.head = ag;
        list.tail = ag;
    }
    else
    {
        ag->prev = list.tail;
        list.tail->next = ag;
        list.tail = ag;
    }
};

void getAllAgent(const listAgent &list)
{
    if (list.head == nullptr)
    {
        std::cout << "Belum ada Agent yang di mainkan " << "\n";
        return;
    }

    int i = 1;
    for (almtAgent ag = list.head; ag != nullptr; ag = ag->next)
    {
        std::cout << i++ << "." << ag->namaAgent << " : " << "(" << ag->role << ")\n";
    }
};



void getAllAgentToPlayer(const listAgent &list) {
    if (list.head == nullptr)
    {
        std::cout << "Belum ada agent yang di mainkan\n";
        return;
    }
    for (almtAgent ag = list.head; ag != nullptr; ag = ag->next)
    {
        std::cout << "Agent : " << ag->namaAgent << "( " << ag->role << ")\n";
        getAllStatistik(ag->stat);
    }
    
    
};

almtAgent searchAgent(const listAgent &list, const std::string &namaAgent, const std::string &role)
{
    almtAgent ap = list.head;

    while (ap != nullptr)
    {
        bool correctAgent = (ap->namaAgent == namaAgent);
        bool correctRole = (role == "" || ap->role == role);

        if (correctAgent && correctRole) return ap;
        ap = ap->next;
        
    }
    return ap;
}

bool deleteAgent(listAgent &list, const std::string &namaAgent) {
    almtAgent ag = searchAgent(list, namaAgent);
    if (ag == nullptr ) return false;

    if (ag == list.head && ag == list.tail ) {
        list.head = nullptr;
        list.tail = nullptr;
    } else if (ag == list.head) {
        list.head = ag->next;
        list.head->prev = nullptr;
    } else if (ag == list.tail) {
        list.tail = ag->prev;
        list.tail->next = nullptr;
    } else {
        ag->prev->next = ag->next;
        ag->next->prev = ag->prev;
    }
    clearStatistik(ag->stat);
    delete ag;
    return true;
};