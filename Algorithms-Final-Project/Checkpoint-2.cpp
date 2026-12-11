// Checkpoint 2 Initial Code
// Authors: Owen Dzurko & Cameron Black

#include <cctype>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

const int SALARY_STEP = 100;
const int MAX_CAP = 100000;
const int MAX_UNITS = MAX_CAP / SALARY_STEP;

struct Player {
    int id;
    std::string name;
    std::string pos;
    int salary;
    double points;
};

struct Cell {
    double points;
    std::vector<int> picks;
};

Cell dp[2][4][4][3][MAX_UNITS + 1];

int readInt() {
    int value;
    while (!(std::cin >> value)) {
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        std::cout << "Please enter a number: ";
    }
    return value;
}

double readDouble() {
    double value;
    while (!(std::cin >> value)) {
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        std::cout << "Please enter a number: ";
    }
    return value;
}

bool loadPlayers(std::string fileName, std::vector<Player>& players) {
    std::ifstream inFile(fileName);
    if (!inFile.is_open()) {
        return false;
    }

    std::string line;

    // 1. Skip the header row so stoi() doesn't try to parse column names
    getline(inFile, line);

    while (getline(inFile, line)) {
        if (line.empty()) { continue; }

        Player p;
        std::string temp = "";
        int field = 0;

        for (int i = 0; i <= line.length(); i++) {
            if (i == line.length() || line[i] == ',') {
                // Strip Windows carriage return '\r' if present
                if (!temp.empty() && temp.back() == '\r') {
                    temp.pop_back();
                }

                if (field == 0) {
                    p.id = stoi(temp);
                }
                else if (field == 1) {
                    p.name = temp;
                }
                else if (field == 2) {
                    p.pos = temp;
                }
                else if (field == 3) {
                    if (!temp.empty() && temp[0] == '$') temp = temp.substr(1);
                    p.salary = stoi(temp);
                }
                else if (field == 4) {
                    p.points = stod(temp);
                }

                temp = "";
                field++;
            }
            else {
                temp += line[i];
            }
        }

        if (p.pos == "QB" || p.pos == "RB" || p.pos == "WR" || p.pos == "TE") {
            players.push_back(p);
        }
    }
    inFile.close();
    return true;
}

void printPlayer(Player p) {
    std::cout << "ID: " << p.id
        << " | " << p.pos
        << " | " << p.name
        << " | Salary: $" << p.salary
        << " | Points: " << p.points << "\n";
}

void showPlayers(std::vector<Player>& players) {
    if (players.empty()) {
        std::cout << "No players loaded.\n";
        return;
    }

    std::string positions[4] = { "QB", "RB", "WR", "TE" };
    for (int k = 0; k < 4; k++) {
        std::cout << "\n--- " << positions[k] << " ---\n";
        for (int i = 0; i < players.size(); i++) {
            if (players[i].pos == positions[k]) {
                printPlayer(players[i]);
            }
        }
    }
}

void addPlayer(std::vector<Player>& players) {
    Player p;

    int nextId = 1;
    for (int i = 0; i < players.size(); i++) {
        if (players[i].id >= nextId) {
            nextId = players[i].id + 1;
        }
    }
    p.id = nextId;

    std::cout << "Name: ";
    std::cin >> p.name;

    std::cout << "Position (QB, RB, WR, TE): ";
    std::cin >> p.pos;
    for (int i = 0; i < p.pos.length(); i++) {
        p.pos[i] = toupper(p.pos[i]);
    }
    while (p.pos != "QB" && p.pos != "RB" && p.pos != "WR" && p.pos != "TE") {
        std::cout << "Position must be QB, RB, WR, or TE: ";
        std::cin >> p.pos;
        for (int i = 0; i < p.pos.length(); i++) {
            p.pos[i] = toupper(p.pos[i]);
        }
    }

    std::cout << "Salary: ";
    p.salary = readInt();
    while (p.salary < 0) {
        std::cout << "Salary cannot be negative: ";
        p.salary = readInt();
    }

    std::cout << "Projected points: ";
    p.points = readDouble();

    players.push_back(p);
    std::cout << "Added " << p.name << " with ID " << p.id << ".\n";
}

void removePlayer(std::vector<Player>& players) {
    std::cout << "Enter the ID of the player to remove: ";
    int id = readInt();

    for (int i = 0; i < players.size(); i++) {
        if (players[i].id == id) {
            std::cout << "Removed " << players[i].name << ".\n";
            players.erase(players.begin() + i);
            return;
        }
    }
    std::cout << "No player with that ID.\n";
}

void findBestLineup(std::vector<Player>& players, int salaryCap) {
    int capUnits = salaryCap / SALARY_STEP;

    for (int q = 0; q < 2; q++)
        for (int r = 0; r < 4; r++)
            for (int w = 0; w < 4; w++)
                for (int t = 0; t < 3; t++)
                    for (int s = 0; s <= MAX_UNITS; s++) {
                        dp[q][r][w][t][s].points = -1.0;
                        dp[q][r][w][t][s].picks.clear();
                    }

    dp[0][0][0][0][0].points = 0.0;

    for (int i = 0; i < players.size(); i++) {
        Player p = players[i];
        int cost = p.salary / SALARY_STEP;

        int dq = 0, dr = 0, dw = 0, dt = 0;
        if (p.pos == "QB") dq = 1;
        else if (p.pos == "RB") dr = 1;
        else if (p.pos == "WR") dw = 1;
        else if (p.pos == "TE") dt = 1;

        for (int q = 1; q >= dq; q--) {
            for (int r = 3; r >= dr; r--) {
                for (int w = 3; w >= dw; w--) {
                    for (int t = 2; t >= dt; t--) {
                        for (int s = capUnits; s >= cost; s--) {
                            Cell& before = dp[q - dq][r - dr][w - dw][t - dt][s - cost];
                            if (before.points < 0) {
                                continue;
                            }

                            double newPoints = before.points + p.points;
                            if (newPoints > dp[q][r][w][t][s].points) {
                                dp[q][r][w][t][s].points = newPoints;
                                dp[q][r][w][t][s].picks = before.picks;
                                dp[q][r][w][t][s].picks.push_back(i);
                            }
                        }
                    }
                }
            }
        }
    }

    std::vector<Player> bestLineup;
    double bestPoints = -1.0;
    int bestSalary = 0;

    for (int s = 0; s <= capUnits; s++) {
        for (int r = 2; r < 4; r++) {
            for (int w = 2; w < 4; w++) {
                for (int t = 1; t < 3; t++) {
                    if (r + w + t != 6) {
                        continue;
                    }

                    Cell& cell = dp[1][r][w][t][s];
                    if (cell.points > bestPoints) {
                        bestPoints = cell.points;
                        bestSalary = 0;
                        bestLineup.clear();
                        for (int k = 0; k < cell.picks.size(); k++) {
                            bestLineup.push_back(players[cell.picks[k]]);
                            bestSalary += players[cell.picks[k]].salary;
                        }
                    }
                }
            }
        }
    }

    if (bestLineup.empty()) {
        std::cout << "No valid lineup found under the salary cap.\n";
        std::cout << "A lineup needs 1 QB, 2 RB, 2 WR, 1 TE, and 1 more RB/WR/TE.\n";
        return;
    }

    std::cout << "\nOptimal Lineup:\n";
    std::string positions[4] = { "QB", "RB", "WR", "TE" };
    for (int k = 0; k < 4; k++) {
        for (int i = 0; i < bestLineup.size(); i++) {
            if (bestLineup[i].pos == positions[k]) {
                printPlayer(bestLineup[i]);
            }
        }
    }

    std::cout << "\nTotal Salary: $" << bestSalary;
    std::cout << "\nRemaining Cap: $" << (salaryCap - bestSalary);
    std::cout << "\nTotal Projected Points: " << bestPoints << "\n";
}

int main() {
    std::vector<Player> players;
    int salaryCap = 40000;

    if (!loadPlayers("baseline_data.csv", players)) {
        std::cout << "Could not open baseline_data.csv, starting with no players.\n";
    }

    int choice = 0;
    while (choice != 7) {
        std::cout << "\n===== Fantasy Football Lineup Optimizer =====\n";
        std::cout << "Players: " << players.size() << " | Salary Cap: $" << salaryCap << "\n";
        std::cout << "1. Show players\n";
        std::cout << "2. Add a player\n";
        std::cout << "3. Remove a player\n";
        std::cout << "4. Change salary cap\n";
        std::cout << "5. Load players from a file\n";
        std::cout << "6. Find best lineup\n";
        std::cout << "7. Quit\n";
        std::cout << "Choice: ";
        choice = readInt();

        if (choice == 1) {
            showPlayers(players);
        }
        else if (choice == 2) {
            addPlayer(players);
        }
        else if (choice == 3) {
            removePlayer(players);
        }
        else if (choice == 4) {
            std::cout << "New salary cap (up to $" << MAX_CAP << "): ";
            int newCap = readInt();
            if (newCap < 0 || newCap > MAX_CAP) {
                std::cout << "Salary cap must be between $0 and $" << MAX_CAP << ".\n";
            }
            else {
                salaryCap = newCap;
            }
        }
        else if (choice == 5) {
            std::cout << "File name: ";
            std::string fileName;
            std::cin >> fileName;
            std::vector<Player> newPlayers;
            if (loadPlayers(fileName, newPlayers)) {
                players = newPlayers;
                std::cout << "Loaded " << players.size() << " players.\n";
            }
            else {
                std::cout << "Could not open " << fileName << ".\n";
            }
        }
        else if (choice == 6) {
            findBestLineup(players, salaryCap);
        }
        else if (choice != 7) {
            std::cout << "Invalid choice.\n";
        }
    }

    std::cout << "Goodbye!\n";
    return 0;
}
