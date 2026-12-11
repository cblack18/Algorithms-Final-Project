// Checkpoint 2 Initial Code
// Authors: Owen Dzurko & Cameron Black

#include <fstream>
#include <iostream>
#include <string>
#include <vector>

const int SALARY_CAP = 40000;
const int SALARY_STEP = 100;
const int MAX_UNITS = SALARY_CAP / SALARY_STEP;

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

int main() {
    std::ifstream inFile("baseline_data.csv");
    if (!inFile.is_open()) {
        std::cout << "ERROR: COULD NOT OPEN FILE\n";
        return 1;
    }

    std::vector<Player> players;
    int qbCount = 0;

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

        if (p.pos == "QB") {
            players.push_back(p);
            qbCount++;
        }
        else if (p.pos == "RB" || p.pos == "WR" || p.pos == "TE") {
            players.push_back(p);
        }
    }
    inFile.close();

    if (qbCount == 0 || players.size() - qbCount < 6) {
        std::cout << "ERROR: NOT ENOUGH PLAYERS\n";
        return 1;
    }

    for (int q = 0; q < 2; q++)
        for (int r = 0; r < 4; r++)
            for (int w = 0; w < 4; w++)
                for (int t = 0; t < 3; t++)
                    for (int s = 0; s <= MAX_UNITS; s++)
                        dp[q][r][w][t][s].points = -1.0;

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
                        for (int s = MAX_UNITS; s >= cost; s--) {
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

    for (int s = 0; s <= MAX_UNITS; s++) {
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
        return 0;
    }

    std::cout << "Optimal Lineup:\n";
    for (int i = 0; i < bestLineup.size(); i++) {
        std::cout << "ID: " << bestLineup[i].id
            << " | " << bestLineup[i].pos
            << " | " << bestLineup[i].name
            << " | Salary: $" << bestLineup[i].salary
            << " | Points: " << bestLineup[i].points << "\n";
    }

    std::cout << "\nTotal Salary: $" << bestSalary;
    std::cout << "\nRemaining Cap: $" << (SALARY_CAP - bestSalary);
    std::cout << "\nTotal Projected Points: " << bestPoints << "\n";

    return 0;
}
