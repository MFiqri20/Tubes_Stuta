#include <iostream>
#include "player.h"
#include <iomanip>

almtPlayer createPlayer(const std::string &namaPlayer)
{
    almtPlayer ap = new player;

    ap->namaPlayer = namaPlayer;
    ap->next = nullptr;
    ap->prev = nullptr;

    return ap;
};

void insertLastPlayer(listPlayer &list, const std::string &namaPlayer)
{
    almtPlayer ap = createPlayer(namaPlayer);

    if (list.head == nullptr)
    {
        list.head = ap;
        list.tail = ap;
    }
    else
    {
        ap->prev = list.tail;
        list.tail->next = ap;
        list.tail = ap;
    }
};

almtPlayer searchPlayer(const listPlayer &list, const std::string &namaPlayer)
{
    almtPlayer ap = list.head;

    while (ap != nullptr && ap->namaPlayer != namaPlayer)
    {
        ap = ap->next;
    }
    return ap;
}

almtRelasi searchRelasi(almtPlayer ap, const std::string &namaAgent)
{
    almtRelasi r = ap->daftarRelasi.head;

    while (r != nullptr && r->child->namaAgent != namaAgent)
    {
        r = r->next;
    }
    return r;
}

static void deleteRelasi(almtPlayer ap, almtRelasi r)
{
    listRelasi &list = ap->daftarRelasi;

    if (r == list.head && r == list.tail)
    {
        list.head = nullptr;
        list.tail = nullptr;
    }
    else if (r == list.head)
    {
        list.head = r->next;
        list.head->prev = nullptr;
    }
    else if (r == list.tail)
    {
        list.tail = r->prev;
        list.tail->next = nullptr;
    }
    else
    {
        r->prev->next = r->next;
        r->next->prev = r->prev;
    }
    clearStatistik(r->stat);
    delete r;
}

static void getAllRelasi(almtPlayer ap)
{
    if (ap->daftarRelasi.head == nullptr)
    {
        std::cout << "Belum ada agent yang di mainkan\n";
        return;
    }
    for (almtRelasi r = ap->daftarRelasi.head; r != nullptr; r = r->next)
    {
        std::cout << "Agent : " << r->child->namaAgent << " (" << r->child->role << ")\n";
        getAllStatistik(r->stat);
    }
}

void getAllPlayer(const listPlayer &list)
{
    for (almtPlayer ap = list.head; ap != nullptr; ap = ap->next)
    {
        std::cout << "Player : " << ap->namaPlayer << "\n";
        getAllRelasi(ap);
        std::cout << "\n";
    }
};

void createAgentUnik(listAgent &LA, const std::string &namaAgent, const std::string &role)
{
    if (searchAgent(LA, namaAgent) != nullptr)
    {
        std::cout << "Agent " << namaAgent << " sudah ada\n";
        return;
    }
    insertLastAgent(LA, namaAgent, role);
    std::cout << "Agent berhasil ditambah\n";
}

void createPlayerUnik(listPlayer &LP, const std::string &namaPlayer)
{
    if (searchPlayer(LP, namaPlayer) != nullptr)
    {
        std::cout << "Player " << namaPlayer << " sudah ada\n";
        return;
    }
    insertLastPlayer(LP, namaPlayer);
    std::cout << "Player berhasil ditambah\n";
}

bool connectRelation(listAgent &LA, listPlayer &LP, const std::string &namaAgent, const std::string &namaPlayer)
{
    almtPlayer ap = searchPlayer(LP, namaPlayer);
    almtAgent ag = searchAgent(LA, namaAgent);
    if (ap == nullptr || ag == nullptr || searchRelasi(ap, namaAgent) != nullptr) return false;

    almtRelasi r = new relasi;
    r->child = ag;
    insertLastStatistik(r->stat, {0, 0, 0, 0, 0});

    if (ap->daftarRelasi.head == nullptr)
    {
        ap->daftarRelasi.head = r;
        ap->daftarRelasi.tail = r;
    }
    else
    {
        r->prev = ap->daftarRelasi.tail;
        ap->daftarRelasi.tail->next = r;
        ap->daftarRelasi.tail = r;
    }
    return true;
}

bool disconnectRelation(listPlayer &LP, const std::string &namaPlayer, const std::string &namaAgent)
{
    almtPlayer ap = searchPlayer(LP, namaPlayer);
    if (ap == nullptr) return false;

    almtRelasi r = searchRelasi(ap, namaAgent);
    if (r == nullptr) return false;

    deleteRelasi(ap, r);
    return true;
}

// Harus dipanggil SEBELUM agent dihapus dari list A
bool deleteAgentToPlayer(listPlayer &LP, const std::string &namaAgent)
{
    bool terhapusDiPlayer = false;
    for (almtPlayer ap = LP.head; ap != nullptr; ap = ap->next)
    {
        almtRelasi r = searchRelasi(ap, namaAgent);
        if (r != nullptr)
        {
            deleteRelasi(ap, r);
            terhapusDiPlayer = true;
        }
    }
    return terhapusDiPlayer;
}

bool deletePlayer(listPlayer &list, const std::string &namaPlayer)
{
    almtPlayer ap = searchPlayer(list, namaPlayer);
    if (ap == nullptr) return false;
    if (ap == list.head && ap == list.tail)
    {
        list.head = nullptr;
        list.tail = nullptr;
    }
    else if (ap == list.head)
    {
        list.head = ap->next;
        list.head->prev = nullptr;
    }
    else if (ap == list.tail)
    {
        list.tail = ap->prev;
        list.tail->next = nullptr;
    }
    else
    {
        ap->prev->next = ap->next;
        ap->next->prev = ap->prev;
    }
    while (ap->daftarRelasi.head != nullptr)
    {
        deleteRelasi(ap, ap->daftarRelasi.head);
    }
    delete ap;
    return true;
}

bool deleteStatistikPlayer(listPlayer &LP, const std::string &namaPlayer, const std::string &namaAgent)
{
    almtPlayer ap = searchPlayer(LP, namaPlayer);
    if (ap == nullptr)
    {
        std::cout << "Player Tidak ditemukan\n";
        return false;
    }

    almtRelasi r = searchRelasi(ap, namaAgent);
    if (r == nullptr)
    {
        std::cout << "Relasi Tidak ditemukan\n";
        return false;
    }

    if (!deleteStatistik(r->stat))
    {
        std::cout << "Statistik Masih Kosong\n";
        return false;
    }
    return true;
}

void getAllStatistikPlayer(listPlayer &LP, const std::string &namaPlayer)
{
    almtPlayer ap = searchPlayer(LP, namaPlayer);
    if (ap == nullptr)
    {
        std::cout << "Username Tidak ditemukan\n";
        return;
    }

    std::cout << "Player : " << ap->namaPlayer << "\n";
    getAllRelasi(ap);
}

void getPlayerByAgent(const listPlayer &LP, const std::string &namaAgent)
{
    bool ada = false;
    for (almtPlayer ap = LP.head; ap != nullptr; ap = ap->next)
    {
        if (searchRelasi(ap, namaAgent) != nullptr)
        {
            std::cout << "  - " << ap->namaPlayer << "\n";
            ada = true;
        }
    }
    if (!ada) std::cout << "  Belum ada player\n";
}

void getAllAgentWithPlayer(const listAgent &LA, const listPlayer &LP)
{
    if (LA.head == nullptr)
    {
        std::cout << "Belum ada Agent\n";
        return;
    }
    for (almtAgent ag = LA.head; ag != nullptr; ag = ag->next)
    {
        std::cout << "Agent : " << ag->namaAgent << " (" << ag->role << ")\n";
        getPlayerByAgent(LP, ag->namaAgent);
    }
}

void countRelasiPlayer(const listPlayer &LP)
{
    if (LP.head == nullptr)
    {
        std::cout << "Belum ada Player\n";
        return;
    }
    for (almtPlayer ap = LP.head; ap != nullptr; ap = ap->next)
    {
        int jumlah = 0;
        for (almtRelasi r = ap->daftarRelasi.head; r != nullptr; r = r->next) jumlah++;
        std::cout << ap->namaPlayer << " : " << jumlah << " relasi\n";
    }
}

int countRelasiAgent(const listPlayer &LP, const std::string &namaAgent)
{
    int jumlah = 0;
    for (almtPlayer ap = LP.head; ap != nullptr; ap = ap->next)
    {
        if (searchRelasi(ap, namaAgent) != nullptr) jumlah++;
    }
    return jumlah;
}

int countAgentTanpaRelasi(const listAgent &LA, const listPlayer &LP)
{
    int jumlah = 0;
    for (almtAgent ag = LA.head; ag != nullptr; ag = ag->next)
    {
        if (countRelasiAgent(LP, ag->namaAgent) == 0) jumlah++;
    }
    return jumlah;
}

bool editRelasi(listAgent &LA, listPlayer &LP, const std::string &namaPlayer,
                const std::string &agentLama, const std::string &agentBaru)
{
    almtPlayer ap = searchPlayer(LP, namaPlayer);
    almtAgent baru = searchAgent(LA, agentBaru);
    if (ap == nullptr || baru == nullptr || searchRelasi(ap, agentBaru) != nullptr) return false;

    almtRelasi r = searchRelasi(ap, agentLama);
    if (r == nullptr) return false;

    r->child = baru;
    // statistik milik pasangan player-agent, jadi diulang dari 0
    clearStatistik(r->stat);
    insertLastStatistik(r->stat, {0, 0, 0, 0, 0});
    return true;
}
