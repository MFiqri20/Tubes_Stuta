#include <iostream>
#include <string>
#include "player.h"

int main()
{
    listPlayer P;
    listAgent A;
    int choice1;

    do
    {
        std::cout << "\n=== LIST AGENT DAN STATISTIK DI VALORAN ===\n";
        std::cout << "Pilih Menu\n";
        std::cout << "1. Pilih Role\n";
        std::cout << "0. Keluar\n";
        std::cout << "Masukkan pilihan: ";
        std::cin >> choice1;

        switch (choice1)
        {
        case 1:
        {
            int choice2 = 0;
            do
            {
                std::cout << "\n==== PILIH ROLE ===\n";
                std::cout << "1. Admin\n";
                std::cout << "2. User\n";
                std::cout << "0. Kembali\n";
                std::cout << "Masukkan pilihan role: ";
                std::cin >> choice2;
                std::cout << "\n===================\n";

                switch (choice2)
                {
                case 1:
                {
                    int adminChoice = 0;
                    do
                    {
                        std::cout << "\n==== MENU ADMIN ====\n"; //ADMIN MENU
                        std::cout << "1. Tambah Agent\n";
                        std::cout << "2. Delete Agent\n";
                        std::cout << "3. Tambah Player\n";
                        std::cout << "4. Delete Player\n";
                        std::cout << "5. Tambah Statistik\n";
                        std::cout << "6. Delete Statistik\n";
                        std::cout << "7. Lihat Semua Agent\n";
                        std::cout << "8. Lihat Semua User\n";
                        std::cout << "9. Lihat Statistik\n";
                        std::cout << "10. Tambah Relasi\n";
                        std::cout << "11. Delete Relasi\n";
                        std::cout << "12. Cari Player\n";
                        std::cout << "13. Cari Relasi\n";
                        std::cout << "14. Lihat Agent beserta Player\n";
                        std::cout << "15. Lihat Player dari Agent\n";
                        std::cout << "16. Hitung Relasi tiap Player\n";
                        std::cout << "17. Hitung Relasi Agent\n";
                        std::cout << "18. Hitung Agent tanpa Relasi\n";
                        std::cout << "19. Edit Relasi\n";
                        std::cout << "0. Kembali\n";
                        std::cout << "Masukkan pilihan: ";
                        std::cin >> adminChoice;
                        std::cout << "\n===================\n";

                        switch (adminChoice)
                        {
                        case 1:
                        {
                            std::cout << "\n==== TAMBAH AGENT ====\n";
                            std::string namaAgent, roleAgent;
                            std::cout << "Masukan Nama Agent : ";
                            std::cin >> namaAgent;
                            std::cout << "Masukan Role Agent : ";
                            std::cin >> roleAgent;
                            std::cout << "\n======================\n";
                            createAgentUnik(A, namaAgent, roleAgent);
                            break;
                        }
                        case 2:
                        {
                            std::string namaAgent;
                            std::cout << "\n==== DELETE AGENT ====\n";
                            std::cout << "Cari Agent yang ingin anda hapus : ";
                            std::cin >> namaAgent;

                            bool deleteToPlayer = deleteAgentToPlayer(P, namaAgent);
                            bool deleteMaster = deleteAgent(A, namaAgent);

                            if (deleteMaster || deleteToPlayer)
                            {
                                std::cout << "\nAgent " << namaAgent << " Berhasil di hapus\n";
                            }
                            else
                            {
                                std::cout << "\nAgent " << namaAgent << " Tidak di temukan\n";
                            }
                            std::cout << "\n======================\n";
                            break;
                        }
                        case 3:
                        {
                            std::string username;
                            std::cout << "\n==== Tambah Player ====\n";
                            std::cout << "Masukan Username : ";
                            std::cin >> username;
                            createPlayerUnik(P, username);
                            break;
                        }
                        case 4:
                        {
                            std::string namaPlayer;
                            std::cout << "\n==== DELETE PLAYER ====\n";
                            std::cout << "Cari Player yang ingin anda hapus : ";
                            std::cin >> namaPlayer;
                            if (deletePlayer(P, namaPlayer))
                            {
                                std::cout << "\nPlayer " << namaPlayer << " Berhasil di hapus\n";
                            }
                            else
                            {
                                std::cout << "\nPlayer " << namaPlayer << " Tidak di temukan\n";
                            }
                            std::cout << "\n======================\n";
                            break;
                        }
                        case 5:
                        {
                            std::string namaPlayer, namaAgent;
                            std::cout << "\n==== TAMBAH STATISTIK ====\n";
                            std::cout << "Masukan Nama Player : ";
                            std::cin >> namaPlayer;

                            almtPlayer ap = searchPlayer(P, namaPlayer);
                            if (ap == nullptr)
                            {
                                std::cout << "Player Tidak ditemukan\n";
                                break;
                            }

                            std::cout << "Masukan Agent : ";
                            std::cin >> namaAgent;

                            almtRelasi r = searchRelasi(ap, namaAgent);
                            if (r == nullptr)
                            {
                                std::cout << "Relasi Tidak ditemukan, tambah relasi dulu (menu 10)\n";
                                break;
                            }

                            dataStatistik input;
                            std::cout << "Matches : ";
                            std::cin >> input.matches;
                            std::cout << "Wins    : ";
                            std::cin >> input.wins;
                            std::cout << "Losses  : ";
                            std::cin >> input.losses;
                            std::cout << "Kills   : ";
                            std::cin >> input.kills;
                            std::cout << "Deaths  : ";
                            std::cin >> input.deaths;

                            updateStatistik(r->stat, input);
                            std::cout << "Statistik Berhasil ditambah\n";
                            break;
                        }
                        case 6:
                        {
                            std::string namaPlayer, namaAgent;
                            std::cout << "\n==== DELETE STATISTIK ====\n";
                            std::cout << "Masukan Username Player : ";
                            std::cin >> namaPlayer;
                            std::cout << "Masukan Agent           : ";
                            std::cin >> namaAgent;

                            std::cout << (deleteStatistikPlayer(P, namaPlayer, namaAgent) ? "Statistik Berhasil dihapus" : "Gagal Menghapus Statistik");
                            break;
                        }
                        case 7:
                            std::cout << "\n==== LIST SEMUA AGENT ====\n";
                            getAllAgent(A);
                            std::cout << "\n=========================\n";
                            break;
                        case 8:
                            std::cout << "\n==== LIST SEMUA PLAYER ====\n";
                            getAllPlayer(P);
                            std::cout << "\n=========================\n";
                            break;
                        case 9:
                        {
                            std::string namaPlayer;
                            std::cout << "\n==== LIST SEMUA STATISTIK ====\n";
                            std::cout << "Masukan Username Player : ";
                            std::cin >> namaPlayer;
                            getAllStatistikPlayer(P, namaPlayer);
                            std::cout << "\n=========================\n";
                            break;
                        }
                        case 10:
                        {
                            std::string namaPlayer, namaAgent;
                            std::cout << "Masukan Username Player : ";
                            std::cin >> namaPlayer;
                            std::cout << "Masukan Nama Agent : ";
                            std::cin >> namaAgent;
                            std::cout << (connectRelation(A, P, namaAgent, namaPlayer) ? "Relasi Berhasil ditambah\n" : "Gagal: data tidak ada atau relasi sudah ada\n");
                            break;
                        }
                        case 11:
                        {
                            std::string namaPlayer, namaAgent;
                            std::cout << "Masukan Username Player : ";
                            std::cin >> namaPlayer;
                            std::cout << "Masukan Nama Agent : ";
                            std::cin >> namaAgent;
                            std::cout << (disconnectRelation(P, namaPlayer, namaAgent) ? "Relasi Berhasil dihapus\n" : "Relasi Tidak ditemukan\n");
                            break;
                        }
                        case 12:
                        {
                            std::string namaPlayer;
                            std::cout << "Masukan Username Player : ";
                            std::cin >> namaPlayer;
                            std::cout << (searchPlayer(P, namaPlayer) != nullptr ? "Player ditemukan\n" : "Player Tidak ditemukan\n");
                            break;
                        }
                        case 13:
                        {
                            std::string namaPlayer, namaAgent;
                            std::cout << "Masukan Username Player : ";
                            std::cin >> namaPlayer;
                            std::cout << "Masukan Nama Agent : ";
                            std::cin >> namaAgent;
                            almtPlayer ap = searchPlayer(P, namaPlayer);
                            bool ada = ap != nullptr && searchRelasi(ap, namaAgent) != nullptr;
                            std::cout << (ada ? "Relasi ditemukan\n" : "Relasi Tidak ditemukan\n");
                            break;
                        }
                        case 14:
                        {
                            getAllAgentWithPlayer(A, P);
                            break;
                        }
                        case 15:
                        {
                            std::string namaAgent;
                            std::cout << "Masukan Nama Agent : ";
                            std::cin >> namaAgent;
                            getPlayerByAgent(P, namaAgent);
                            break;
                        }
                        case 16:
                        {
                            countRelasiPlayer(P);
                            break;
                        }
                        case 17:
                        {
                            std::string namaAgent;
                            std::cout << "Masukan Nama Agent : ";
                            std::cin >> namaAgent;
                            if (searchAgent(A, namaAgent) == nullptr)
                                std::cout << "Agent Tidak ditemukan\n";
                            else
                                std::cout << "Jumlah relasi : " << countRelasiAgent(P, namaAgent) << "\n";
                            break;
                        }
                        case 18:
                        {
                            std::cout << "Agent tanpa relasi : " << countAgentTanpaRelasi(A, P) << "\n";
                            break;
                        }
                        case 19:
                        {
                            std::string namaPlayer, namaAgent, agentBaru;
                            std::cout << "Masukan Username Player : ";
                            std::cin >> namaPlayer;
                            std::cout << "Masukan Agent Lama : ";
                            std::cin >> namaAgent;
                            std::cout << "Masukan Agent Baru : ";
                            std::cin >> agentBaru;
                            std::cout << (editRelasi(A, P, namaPlayer, namaAgent, agentBaru) ? "Relasi Berhasil diubah\n" : "Gagal mengubah relasi\n");
                            break;
                        }
                        case 0:
                            std::cout << "Kembali ke pemilihan role...\n";
                            break;
                        default:
                            std::cout << "Pilihan Menu Tidak Valid.\n";
                            break;
                        }
                    } while (adminChoice != 0);
                    break;
                }
                case 2:
                {
                    int userChoice = 0;

                    do
                    {
                        std::cout << "\n=== MENU USER ===\n";
                        std::cout << "1. Lihat Semua Agent\n";
                        std::cout << "2. Search Agent\n";
                        std::cout << "0. Kembali\n";
                        std::cout << "Masukkan pilihan: ";
                        std::cin >> userChoice;

                        switch (userChoice)
                        {
                        case 1:
                        {
                            int agentChoice = 0;
                            do
                            {
                                std::cout << "\n=== SEMUA AGENT ===\n";
                                std::cout << "\n";
                                getAllAgent(A);
                                std::cout << "\n";
                                std::cout << "0. Kembali\n";
                                std::cout << "Pilih No Agent : ";
                                std::cin >> agentChoice;
                                std::cout << "\n===================\n";

                                if (agentChoice > 0)
                                {
                                    almtAgent ag = A.head;
                                    int idx = 1;
                                    while (ag != nullptr && idx < agentChoice)
                                    {
                                        ag = ag->next;
                                        idx++;
                                    }

                                    if (ag != nullptr)
                                    {
                                        std::cout << "Agent terpilih: " << ag->namaAgent << " (" << ag->role << ")\n";
                                        getAllStatistik(ag->stat);
                                        std::cout << "\n=====================================================\n";
                                    }
                                    else
                                    {
                                        std::cout << "Pilihan tidak valid.\n";
                                    }
                                }
                                else if (agentChoice == 0)
                                {
                                    std::cout << "Kembali ke Menu User...\n";
                                }
                                else
                                {
                                    std::cout << "Pilihan tidak valid.\n";
                                }
                            } while (agentChoice != 0);
                            break;
                        }
                        case 2:
                        {
                            std::string namaAgent;
                            std::cout << "\n=== SEARCH AGENT ===\n";
                            std::cout << "Masukan Nama Agent : ";
                            std::cin >> namaAgent;

                            almtAgent ag = searchAgent(A, namaAgent);
                            if (ag == nullptr)
                            {
                                std::cout << "Agent Tidak ditemukan\n";
                                break;
                            }
                            else
                            {
                                std::cout << "Agent ditemukan : " << ag->namaAgent << " (" << ag->role << ")\n";
                                getAllStatistik(ag->stat);
                            }

                            break;
                        }
                        case 0:
                            std::cout << "Kembali ke pemilihan role...\n";
                            break;
                        default:
                            std::cout << "Pilihan Menu Tidak Valid.\n";
                            break;
                        }
                    } while (userChoice != 0);
                    break;
                }
                case 0:
                    std::cout << "Kembali ke menu utama...\n";
                    break;
                default:
                    std::cout << "Pilihan Menu Tidak Valid.\n";
                    break;
                }
            } while (choice2 != 0);
            break;
        }
        case 2:
        {
            std::string userChoice;
            break;
        }
        case 0:
            std::cout << "Terimakasih...\n";
            choice1 = 0;
            break;
        default:
            std::cout << "Pilihan Menu Tidak Valid.\n";
            break;
        }
    } while (choice1 != 0);

    return 0;
};