#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <cctype>
#include <iomanip>
#include <algorithm>
#include <sstream>
using namespace std;

int getIntegerInput()
{
    string input;
    while (true)
    {
        if (!getline(cin, input)) exit(0);
        try
        {
            size_t position;
            int number = stoi(input, &position);
            while (position < input.length() &&
                   isspace(static_cast<unsigned char>(input[position])))
                position++;
            if (position == input.length()) return number;
        }
        catch (...) {}
        cout << "Invalid input. Please enter a whole number: ";
    }
}

struct Player
{
    string name;
    string position;
    int overall;
    int shooting;
    int passing;
    int defending;
    int physicality;
    int value;
    int appearances = 0;
    int goals = 0;
    int assists = 0;
    int cleanSheets = 0;
};

struct Team
{
    string name;
    string formation;
    int budget = 0;
    string difficulty = "Normal";
    int rewardRate = 100;
    int transferSpent = 0;
    int transferIncome = 0;
    int matchIncome = 0;
    int prizeIncome = 0;
    vector<Player> squad;
    vector<Player> startingXI;
};

struct LeagueTeam
{
    string name;
    int rating;
    int played = 0;
    int wins = 0;
    int draws = 0;
    int losses = 0;
    int goalsFor = 0;
    int goalsAgainst = 0;
    int points = 0;
};

struct Season
{
    vector<LeagueTeam> teams;
    int currentRound = 0;
    bool prizePaid = false;
    int number = 1;
    vector<LeagueTeam> history;
};

void displayPlayers(const vector<Player>& players)
{
    cout << "\n===== PLAYER DATABASE =====\n";
    for (int i = 0; i < static_cast<int>(players.size()); i++)
    {
        cout << "\nPlayer #" << i + 1 << "\n"
             << "Name: " << players[i].name << "\n"
             << "Position: " << players[i].position << "\n"
             << "Overall: " << players[i].overall << "\n"
             << "Shooting: " << players[i].shooting << "\n"
             << "Passing: " << players[i].passing << "\n"
             << "Defending: " << players[i].defending << "\n"
             << "Physicality: " << players[i].physicality << "\n"
             << "Value: $" << players[i].value << "M\n";
    }
}

bool canPlayPosition(const string& playerPosition, const string& requiredPosition)
{
    if (requiredPosition == "MID")
        return playerPosition == "CM" || playerPosition == "CAM" ||
               playerPosition == "CDM";
    return playerPosition == requiredPosition;
}

void chooseDifficulty(Team& myTeam)
{
    int choice;
    cout << "\n===== CHOOSE CAREER DIFFICULTY =====\n"
         << "1. Easy - $1,500M starting budget\n"
         << "2. Normal - $1,000M starting budget\n"
         << "3. Hard - $750M starting budget (85% match rewards)\n"
         << "4. Ultimate - $500M starting budget (70% match rewards)\n";
    while (true)
    {
        cout << "Choose difficulty (1-4): ";
        choice = getIntegerInput();
        if (choice >= 1 && choice <= 4) break;
        cout << "Please choose a number from 1 to 4.\n";
    }

    switch (choice)
    {
        case 1: myTeam.difficulty = "Easy"; myTeam.budget = 1500; myTeam.rewardRate = 100; break;
        case 2: myTeam.difficulty = "Normal"; myTeam.budget = 1000; myTeam.rewardRate = 100; break;
        case 3: myTeam.difficulty = "Hard"; myTeam.budget = 750; myTeam.rewardRate = 85; break;
        case 4: myTeam.difficulty = "Ultimate"; myTeam.budget = 500; myTeam.rewardRate = 70; break;
    }
    cout << myTeam.difficulty << " difficulty selected. Starting budget: $"
         << myTeam.budget << "M\n";
}

void chooseFormation(Team& myTeam)
{
    int choice;
    while (true)
    {
        cout << "\nChoose a formation:\n"
             << "1. 4-3-3\n2. 4-4-2\n3. 3-5-2\n4. 4-2-3-1\n"
             << "Enter your choice (1-4): ";
        choice = getIntegerInput();
        if (choice >= 1 && choice <= 4) break;
        cout << "Invalid choice. Please enter a number from 1 to 4.\n";
    }

    switch (choice)
    {
        case 1: myTeam.formation = "4-3-3"; break;
        case 2: myTeam.formation = "4-4-2"; break;
        case 3: myTeam.formation = "3-5-2"; break;
        case 4: myTeam.formation = "4-2-3-1"; break;
    }
    cout << "Formation selected: " << myTeam.formation << "\n";
}

vector<string> getRequiredPositions(const string& formation)
{
    if (formation == "4-3-3")
        return {"GK", "LB", "CB", "CB", "RB", "MID", "MID", "MID", "LW", "RW", "ST"};
    if (formation == "4-4-2")
        return {"GK", "LB", "CB", "CB", "RB", "MID", "MID", "MID", "MID", "ST", "ST"};
    if (formation == "3-5-2")
        return {"GK", "CB", "CB", "CB", "CDM", "CDM", "CAM", "LW", "RW", "ST", "ST"};
    return {"GK", "LB", "CB", "CB", "RB", "CDM", "CDM", "CAM", "LW", "RW", "ST"};
}

// Reserve enough money to fill every remaining position.
int minimumLineupCost(const vector<Player>& players, vector<string> positions,
                      const vector<Player>& selected)
{
    stable_sort(positions.begin(), positions.end(), [](const string& a, const string& b)
    { return a != "MID" && b == "MID"; });
    vector<string> used;
    for (const Player& p : selected) used.push_back(p.name);
    int total = 0;
    for (const string& position : positions)
    {
        const Player* cheapest = nullptr;
        for (const Player& p : players)
            if (canPlayPosition(p.position, position) &&
                find(used.begin(), used.end(), p.name) == used.end() &&
                (!cheapest || p.value < cheapest->value)) cheapest = &p;
        if (!cheapest) return 1000000000;
        total += cheapest->value;
        used.push_back(cheapest->name);
    }
    return total;
}

void selectStartingXI(const vector<Player>& availablePlayers, Team& myTeam)
{
    cout << "\n===== SELECT YOUR STARTING XI =====\n";
    vector<string> requiredPositions = getRequiredPositions(myTeam.formation);
    displayPlayers(availablePlayers);

    for (int i = 0; i < 11; i++)
    {
        cout << "\nSelect player #" << i + 1 << ": ";
        int choice = getIntegerInput();
        int index = choice > 0 ? choice - 1 : -1;

        if (index < 0 || index >= static_cast<int>(availablePlayers.size()))
        {
            cout << "Invalid player number. Try again.\n";
            i--;
            continue;
        }

        bool alreadySelected = false;
        for (const Player& selected : myTeam.startingXI)
        {
            if (selected.name == availablePlayers[index].name)
            {
                alreadySelected = true;
                break;
            }
        }
        if (alreadySelected)
        {
            cout << "That player is already selected. Choose another player.\n";
            i--;
            continue;
        }

        int positionIndex = -1;
        for (int j = 0; j < static_cast<int>(requiredPositions.size()); j++)
        {
            if (canPlayPosition(availablePlayers[index].position, requiredPositions[j]))
            {
                positionIndex = j;
                break;
            }
        }
        if (positionIndex == -1)
        {
            cout << "That player does not fit the selected formation.\n";
            i--;
            continue;
        }

        if (availablePlayers[index].value > myTeam.budget)
        {
            cout << "You cannot afford " << availablePlayers[index].name
                 << ". Their value is $" << availablePlayers[index].value
                 << "M, but you only have $" << myTeam.budget << "M left.\n";
            i--;
            continue;
        }

        vector<string> remaining = requiredPositions;
        remaining.erase(remaining.begin() + positionIndex);
        vector<Player> selected = myTeam.startingXI;
        selected.push_back(availablePlayers[index]);
        if (minimumLineupCost(availablePlayers, remaining, selected) >
            myTeam.budget - availablePlayers[index].value)
        {
            cout << "This signing would leave too little money to complete your XI.\n";
            i--;
            continue;
        }

        myTeam.budget -= availablePlayers[index].value;
        myTeam.transferSpent += availablePlayers[index].value;
        myTeam.startingXI.push_back(availablePlayers[index]);
        myTeam.squad.push_back(availablePlayers[index]);
        requiredPositions.erase(requiredPositions.begin() + positionIndex);
        cout << availablePlayers[index].name << " signed for $"
             << availablePlayers[index].value << "M and added to your starting XI!\n"
             << "Remaining budget: $" << myTeam.budget << "M\n";
    }
}

bool isOwned(const Team& myTeam, const string& playerName)
{
    for (const Player& player : myTeam.squad)
        if (player.name == playerName) return true;
    return false;
}

void displaySquad(const Team& myTeam)
{
    cout << "\n===== " << myTeam.name << " SQUAD =====\n";
    cout << "Transfer budget: $" << myTeam.budget << "M\n";
    for (int i = 0; i < static_cast<int>(myTeam.squad.size()); i++)
    {
        bool starter = false;
        for (const Player& firstTeamPlayer : myTeam.startingXI)
            if (firstTeamPlayer.name == myTeam.squad[i].name) starter = true;

        cout << i + 1 << ". " << myTeam.squad[i].name
             << " (" << myTeam.squad[i].position << ", "
             << myTeam.squad[i].overall << " OVR, $"
             << myTeam.squad[i].value << "M)";
        if (starter) cout << " - STARTING XI";
        else cout << " - SUBSTITUTE";
        cout << "\n";
    }
}

void viewTransferMarket(const vector<Player>& players, const Team& myTeam)
{
    cout << "\n===== TRANSFER MARKET =====\n";
    cout << "Your budget: $" << myTeam.budget << "M\n";
    int shown = 0;
    for (int i = 0; i < static_cast<int>(players.size()); i++)
    {
        if (!isOwned(myTeam, players[i].name))
        {
            cout << i + 1 << ". " << players[i].name
                 << " | " << players[i].position
                 << " | OVR " << players[i].overall
                 << " | $" << players[i].value << "M\n";
            shown++;
        }
    }
    if (shown == 0) cout << "No players are currently available.\n";
}

void buyPlayer(const vector<Player>& players, Team& myTeam)
{
    viewTransferMarket(players, myTeam);
    cout << "\nEnter the player number to buy (0 to cancel): ";
    int choice = getIntegerInput();
    if (choice == 0) return;

    int index = choice > 0 ? choice - 1 : -1;
    if (index < 0 || index >= static_cast<int>(players.size()))
    {
        cout << "Invalid player number.\n";
        return;
    }
    if (isOwned(myTeam, players[index].name))
    {
        cout << "You already own that player.\n";
        return;
    }
    if (players[index].value > myTeam.budget)
    {
        cout << "You cannot afford that player.\n";
        return;
    }

    myTeam.budget -= players[index].value;
    myTeam.transferSpent += players[index].value;
    myTeam.squad.push_back(players[index]);
    cout << "You signed " << players[index].name << " for $"
         << players[index].value << "M!\n";
    cout << "Remaining budget: $" << myTeam.budget << "M\n";
}

void sellPlayer(Team& myTeam)
{
    displaySquad(myTeam);
    cout << "\nEnter the squad number to sell (0 to cancel): ";
    int choice = getIntegerInput();
    if (choice == 0) return;

    int index = choice > 0 ? choice - 1 : -1;
    if (index < 0 || index >= static_cast<int>(myTeam.squad.size()))
    {
        cout << "Invalid squad number.\n";
        return;
    }

    for (const Player& starter : myTeam.startingXI)
    {
        if (starter.name == myTeam.squad[index].name)
        {
            cout << "You cannot sell a starting XI player. Replace them first.\n";
            return;
        }
    }

    Player soldPlayer = myTeam.squad[index];
    int salePrice = soldPlayer.value * 9 / 10;
    myTeam.budget += salePrice;
    myTeam.transferIncome += salePrice;
    myTeam.squad.erase(myTeam.squad.begin() + index);
    cout << "You sold " << soldPlayer.name << " for $" << salePrice << "M.\n";
    cout << "Remaining budget: $" << myTeam.budget << "M\n";
}

void editStartingXI(Team& myTeam)
{
    cout << "\n===== EDIT STARTING XI =====\n";
    for (int i = 0; i < static_cast<int>(myTeam.startingXI.size()); i++)
        cout << i + 1 << ". " << myTeam.startingXI[i].name
             << " (" << myTeam.startingXI[i].position << ")\n";

    cout << "Choose the starting XI spot to replace (0 to cancel): ";
    int slot = getIntegerInput();
    if (slot == 0) return;
    if (slot < 1 || slot > static_cast<int>(myTeam.startingXI.size()))
    {
        cout << "Invalid lineup spot.\n";
        return;
    }

    int requiredIndex = slot - 1;
    cout << "\nYour available substitutes:\n";
    vector<int> substituteIndexes;
    for (int i = 0; i < static_cast<int>(myTeam.squad.size()); i++)
    {
        bool starter = false;
        for (const Player& p : myTeam.startingXI)
            if (p.name == myTeam.squad[i].name) starter = true;
        if (!starter)
        {
            substituteIndexes.push_back(i);
            cout << substituteIndexes.size() << ". " << myTeam.squad[i].name
                 << " (" << myTeam.squad[i].position << ", OVR "
                 << myTeam.squad[i].overall << ")\n";
        }
    }
    if (substituteIndexes.empty())
    {
        cout << "You do not have any substitutes. Buy players first.\n";
        return;
    }

    cout << "Choose a substitute (0 to cancel): ";
    int choice = getIntegerInput();
    if (choice == 0) return;
    if (choice < 1 || choice > static_cast<int>(substituteIndexes.size()))
    {
        cout << "Invalid substitute number.\n";
        return;
    }

    Player replacement = myTeam.squad[substituteIndexes[choice - 1]];
    if (!canPlayPosition(replacement.position, myTeam.startingXI[requiredIndex].position) &&
        !(myTeam.formation == "4-3-3" || myTeam.formation == "4-4-2" ?
          canPlayPosition(replacement.position, "MID") && canPlayPosition(myTeam.startingXI[requiredIndex].position, "MID") : false))
    {
        cout << "That substitute does not fit the position required by your formation.\n";
        return;
    }

    string outgoingName = myTeam.startingXI[requiredIndex].name;
    myTeam.startingXI[requiredIndex] = replacement;
    cout << replacement.name << " replaces " << outgoingName
         << " in your starting XI!\n";
}

void viewPlayerStats(const Team& myTeam)
{
    cout << "\n===== PLAYER STATISTICS =====\n";
    for (const Player& p : myTeam.squad)
        cout << p.name << " | Apps: " << p.appearances
             << " | Goals: " << p.goals
             << " | Assists: " << p.assists
             << " | Clean Sheets: " << p.cleanSheets << "\n";
}


int applyRewardRate(const Team& myTeam, int baseReward)
{
    return baseReward * myTeam.rewardRate / 100;
}

void awardMatchIncome(Team& myTeam, int goalsFor, int goalsAgainst)
{
    int reward = 0;
    if (goalsFor > goalsAgainst) reward += 15;
    else if (goalsFor == goalsAgainst) reward += 5;
    if (goalsFor >= 3) reward += 5;
    if (goalsAgainst == 0) reward += 3;

    reward = applyRewardRate(myTeam, reward);
    myTeam.budget += reward;
    myTeam.matchIncome += reward;
    cout << "Club match earnings: +$" << reward << "M\n"
         << "Updated transfer budget: $" << myTeam.budget << "M\n";
}

void viewClubFinances(const Team& myTeam)
{
    cout << "\n========== CLUB FINANCES ==========\n"
         << "Difficulty: " << myTeam.difficulty << "\n"
         << "Current transfer budget: $" << myTeam.budget << "M\n"
         << "Initial squad/transfer spending: $" << myTeam.transferSpent << "M\n"
         << "Income from player sales: $" << myTeam.transferIncome << "M\n"
         << "Match rewards earned: $" << myTeam.matchIncome << "M\n"
         << "Competition prizes and season funding: $" << myTeam.prizeIncome << "M\n"
         << "===================================\n";
}

void saveTeam(const Team& myTeam)
{
    ofstream out("saved_team.txt");
    if (!out)
    {
        cout << "Could not save your team.\n";
        return;
    }
    out << "SOCCER_MANAGER_SAVE_V2\n";
    out << quoted(myTeam.name) << "\n" << quoted(myTeam.formation) << "\n"
        << quoted(myTeam.difficulty) << "\n" << myTeam.rewardRate << "\n"
        << myTeam.budget << "\n" << myTeam.transferSpent << " "
        << myTeam.transferIncome << " " << myTeam.matchIncome << " "
        << myTeam.prizeIncome << "\n" << myTeam.squad.size() << "\n";
    for (const Player& p : myTeam.squad)
        out << quoted(p.name) << " " << quoted(p.position) << " "
            << p.overall << " " << p.shooting << " " << p.passing << " "
            << p.defending << " " << p.physicality << " " << p.value << " "
            << p.appearances << " " << p.goals << " " << p.assists << " "
            << p.cleanSheets << "\n";
    out << myTeam.startingXI.size() << "\n";
    for (const Player& p : myTeam.startingXI)
        out << quoted(p.name) << "\n";
    cout << "Team and club finances saved to saved_team.txt!\n";
}

void loadTeam(Team& myTeam)
{
    ifstream in("saved_team.txt");
    if (!in)
    {
        cout << "No saved_team.txt file found. Save your team first.\n";
        return;
    }

    Team loaded;
    string firstLine;
    getline(in, firstLine);
    bool version2 = (firstLine == "SOCCER_MANAGER_SAVE_V2");
    size_t squadSize = 0;

    if (version2)
    {
        if (!(in >> quoted(loaded.name) >> quoted(loaded.formation)
                 >> quoted(loaded.difficulty) >> loaded.rewardRate
                 >> loaded.budget >> loaded.transferSpent
                 >> loaded.transferIncome >> loaded.matchIncome
                 >> loaded.prizeIncome >> squadSize))
        {
            cout << "Save file is damaged or incomplete.\n";
            return;
        }
    }
    else
    {
        istringstream oldHeader(firstLine);
        if (!(oldHeader >> quoted(loaded.name)) ||
            !(in >> quoted(loaded.formation) >> loaded.budget >> squadSize))
        {
            cout << "Save file is damaged or incomplete.\n";
            return;
        }
        loaded.difficulty = "Normal (legacy save)";
        loaded.rewardRate = 100;
    }

    if (squadSize < 11 || squadSize > 10000) { cout << "Invalid squad size.\n"; return; }
    for (size_t i = 0; i < squadSize; i++)
    {
        Player p;
        if (!(in >> quoted(p.name) >> quoted(p.position)
                  >> p.overall >> p.shooting >> p.passing
                  >> p.defending >> p.physicality >> p.value
                  >> p.appearances >> p.goals >> p.assists >> p.cleanSheets))
        {
            cout << "Save file is damaged or incomplete.\n";
            return;
        }
        loaded.squad.push_back(p);
    }

    size_t lineupSize;
    if (!(in >> lineupSize) || lineupSize != 11)
    {
        cout << "Save file has an invalid starting lineup.\n";
        return;
    }
    for (size_t i = 0; i < lineupSize; i++)
    {
        string playerName;
        if (!(in >> quoted(playerName)))
        {
            cout << "Save file is damaged or incomplete.\n";
            return;
        }
        bool found = false;
        for (const Player& p : loaded.squad)
            if (p.name == playerName)
            {
                loaded.startingXI.push_back(p);
                found = true;
                break;
            }
        if (!found)
        {
            cout << "Save file references a player who is not in the squad.\n";
            return;
        }
    }
    myTeam = loaded;
    cout << "Team loaded successfully! Welcome back, " << myTeam.name
         << ". Budget: $" << myTeam.budget << "M.\n";
}

void transferMarket(const vector<Player>& players, Team& myTeam)
{
    int choice;
    do
    {
        cout << "\n===== TRANSFER MARKET MENU =====\n"
             << "1. View available players\n"
             << "2. Buy a player\n"
             << "3. Sell a player\n"
             << "4. View your squad and budget\n"
             << "5. Edit starting XI\n"
             << "0. Return to main menu\n"
             << "Choose an option: ";
        choice = getIntegerInput();

        switch (choice)
        {
            case 1: viewTransferMarket(players, myTeam); break;
            case 2: buyPlayer(players, myTeam); break;
            case 3: sellPlayer(myTeam); break;
            case 4: displaySquad(myTeam); break;
            case 5: editStartingXI(myTeam); break;
            case 0: break;
            default: cout << "Invalid option.\n";
        }
    } while (choice != 0);
}

int calculateDefenseRating(const Team& myTeam)
{
    int total = 0, count = 0;
    for (const Player& p : myTeam.startingXI)
    {
        if (p.position == "GK" || p.position == "LB" ||
            p.position == "CB" || p.position == "RB")
        {
            total += p.overall + p.passing + p.defending + p.physicality;
            count++;
        }
    }
    return count == 0 ? 0 : total / (count * 4);
}

int calculateMidfieldRating(const Team& myTeam)
{
    int total = 0, count = 0;
    for (const Player& p : myTeam.startingXI)
    {
        if (p.position == "CDM" || p.position == "CM" || p.position == "CAM")
        {
            total += p.overall + p.shooting + p.passing + p.defending + p.physicality;
            count++;
        }
    }
    return count == 0 ? 0 : total / (count * 5);
}

int calculateAttackRating(const Team& myTeam)
{
    int total = 0, count = 0;
    for (const Player& p : myTeam.startingXI)
    {
        if (p.position == "LW" || p.position == "RW" || p.position == "ST")
        {
            total += p.overall + p.shooting + p.passing + p.physicality;
            count++;
        }
    }
    return count == 0 ? 0 : total / (count * 4);
}

int calculateTeamOverall(const Team& myTeam)
{
    return (calculateDefenseRating(myTeam) +
            calculateMidfieldRating(myTeam) +
            calculateAttackRating(myTeam)) / 3;
}

int getOpponentRating()
{
    while (true)
    {
        cout << "\nEnter opponent team rating (1-99): ";
        int rating = getIntegerInput();
        if (rating >= 1 && rating <= 99) return rating;
        cout << "Please enter a rating between 1 and 99.\n";
    }
}

void simulateMatch(Team& myTeam, int opponentRating)
{
    int teamOverall = calculateTeamOverall(myTeam);
    int attackRating = calculateAttackRating(myTeam);
    int defenseRating = calculateDefenseRating(myTeam);
    int yourPossession = 50 + ((teamOverall - opponentRating) / 2);
    if (yourPossession < 0) yourPossession = 0;
    if (yourPossession > 100) yourPossession = 100;
    int opponentPossession = 100 - yourPossession;

    int yourYellowCards = rand() % 5;
    int opponentYellowCards = rand() % 5;
    int yourRedCards = rand() % 2;
    int opponentRedCards = rand() % 2;
    int yourEffectiveRating = teamOverall - (yourRedCards ? 10 : 0);
    int opponentEffectiveRating = opponentRating - (opponentRedCards ? 10 : 0);
    int yourShots = (yourEffectiveRating / 10) + (rand() % 6);
    int opponentShots = (opponentEffectiveRating / 10) + (rand() % 6);

    int yourGoals = 0, opponentGoals = 0;
    vector<int> scorers;
    vector<int> assists;
    vector<int> attackers;
    for (int i = 0; i < static_cast<int>(myTeam.startingXI.size()); i++)
        if (myTeam.startingXI[i].position == "ST" ||
            myTeam.startingXI[i].position == "LW" ||
            myTeam.startingXI[i].position == "RW" ||
            myTeam.startingXI[i].position == "CAM") attackers.push_back(i);
    if (attackers.empty())
        for (int i = 0; i < static_cast<int>(myTeam.startingXI.size()); i++) attackers.push_back(i);

    for (int i = 0; i < yourShots; i++)
    {
        if (rand() % 100 < (8 + attackRating / 10))
        {
            yourGoals++;
            int scorer = attackers[rand() % attackers.size()];
            scorers.push_back(scorer);
            int assister = -1;
            if (myTeam.startingXI.size() > 1 && rand() % 100 < 70)
            {
                do { assister = rand() % myTeam.startingXI.size(); }
                while (assister == scorer);
                assists.push_back(assister);
            }
            else assists.push_back(-1);
        }
    }

    int opponentChance = 8 + opponentEffectiveRating / 10 - defenseRating / 20;
    if (opponentChance < 5) opponentChance = 5;
    if (opponentChance > 20) opponentChance = 20;
    for (int i = 0; i < opponentShots; i++)
        if (rand() % 100 < opponentChance) opponentGoals++;

    for (Player& p : myTeam.startingXI) p.appearances++;
    for (int i = 0; i < static_cast<int>(scorers.size()); i++)
    {
        myTeam.startingXI[scorers[i]].goals++;
        if (assists[i] != -1) myTeam.startingXI[assists[i]].assists++;
    }
    if (opponentGoals == 0)
        for (Player& p : myTeam.startingXI)
            if (p.position == "GK" || p.position == "CB" ||
                p.position == "LB" || p.position == "RB") p.cleanSheets++;

    // Copy updated statistics from the starting lineup back into the squad.
    for (Player& squadPlayer : myTeam.squad)
        for (const Player& starter : myTeam.startingXI)
            if (squadPlayer.name == starter.name) squadPlayer = starter;

    cout << "\n===== MATCH RESULT =====\n"
         << myTeam.name << " " << yourGoals << " - " << opponentGoals << " Opponent\n"
         << "Shots: " << yourShots << " - " << opponentShots << "\n"
         << "Possession: " << yourPossession << "% - " << opponentPossession << "%\n"
         << "Yellow Cards: " << yourYellowCards << " - " << opponentYellowCards << "\n"
         << "Red Cards: " << yourRedCards << " - " << opponentRedCards << "\n";
    if (scorers.empty()) cout << "Your team did not score.\n";
    else
    {
        cout << "\nGoal scorers:\n";
        for (int i = 0; i < static_cast<int>(scorers.size()); i++)
        {
            cout << myTeam.startingXI[scorers[i]].name;
            if (assists[i] != -1)
                cout << " (assist: " << myTeam.startingXI[assists[i]].name << ")";
            cout << "\n";
        }
    }
    cout << "Player statistics updated!\n";
    awardMatchIncome(myTeam, yourGoals, opponentGoals);
}


void initializeSeason(Season& season, const Team& myTeam)
{
    season.teams.clear();
    season.currentRound = 0;
    season.prizePaid = false;
    LeagueTeam userTeam;
    userTeam.name = myTeam.name;
    userTeam.rating = calculateTeamOverall(myTeam);
    season.teams.push_back(userTeam);

    const string rivalNames[] = {
        "Arsenal", "Liverpool", "Chelsea", "Manchester_United"
    };
    const int rivalRatings[] = {86, 87, 82, 80};
    for (int i = 0; i < 4; i++)
    {
        LeagueTeam rival;
        rival.name = rivalNames[i];
        rival.rating = rivalRatings[i];
        season.teams.push_back(rival);
    }
}

int generateSeasonGoals(int teamRating, int opponentRating)
{
    int goals = rand() % 3;
    int difference = teamRating - opponentRating;
    if (difference >= 8 && rand() % 100 < difference * 2)
        goals++;
    else if (difference <= -8 && goals > 0 &&
             rand() % 100 < (-difference) * 2)
        goals--;
    if (goals > 5) goals = 5;
    return goals;
}

void updateLeagueResult(LeagueTeam& a, LeagueTeam& b,
                        int goalsA, int goalsB)
{
    a.played++;
    b.played++;
    a.goalsFor += goalsA;
    a.goalsAgainst += goalsB;
    b.goalsFor += goalsB;
    b.goalsAgainst += goalsA;
    if (goalsA > goalsB)
    {
        a.wins++;
        a.points += 3;
        b.losses++;
    }
    else if (goalsA < goalsB)
    {
        b.wins++;
        b.points += 3;
        a.losses++;
    }
    else
    {
        a.draws++;
        b.draws++;
        a.points++;
        b.points++;
    }
}

void updateUserSeasonPlayerStats(Team& myTeam, int goalsScored,
                                 int goalsConceded)
{
    for (Player& p : myTeam.startingXI)
        p.appearances++;

    vector<int> attackers;
    for (int i = 0; i < static_cast<int>(myTeam.startingXI.size()); i++)
    {
        const string& pos = myTeam.startingXI[i].position;
        if (pos == "ST" || pos == "LW" || pos == "RW" || pos == "CAM")
            attackers.push_back(i);
    }
    for (int i = 0; i < goalsScored && !attackers.empty(); i++)
    {
        int scorer = attackers[rand() % attackers.size()];
        myTeam.startingXI[scorer].goals++;
        if (myTeam.startingXI.size() > 1 && rand() % 100 < 65)
        {
            int assister;
            do { assister = rand() % myTeam.startingXI.size(); }
            while (assister == scorer);
            myTeam.startingXI[assister].assists++;
        }
    }
    if (goalsConceded == 0)
        for (Player& p : myTeam.startingXI)
            if (p.position == "GK" || p.position == "CB" ||
                p.position == "LB" || p.position == "RB")
                p.cleanSheets++;

    for (Player& squadPlayer : myTeam.squad)
        for (const Player& starter : myTeam.startingXI)
            if (squadPlayer.name == starter.name)
                squadPlayer = starter;
}

void displayLeagueTable(const Season& season)
{
    vector<LeagueTeam> table = season.teams;
    sort(table.begin(), table.end(),
         [](const LeagueTeam& a, const LeagueTeam& b)
         {
             if (a.points != b.points) return a.points > b.points;
             int gdA = a.goalsFor - a.goalsAgainst;
             int gdB = b.goalsFor - b.goalsAgainst;
             if (gdA != gdB) return gdA > gdB;
             if (a.goalsFor != b.goalsFor) return a.goalsFor > b.goalsFor;
             return a.name < b.name;
         });

    cout << "\n================ LEAGUE TABLE ================\n";
    cout << left << setw(24) << "TEAM" << right << setw(4) << "P"
         << setw(4) << "W" << setw(4) << "D" << setw(4) << "L"
         << setw(5) << "GF" << setw(5) << "GA" << setw(5) << "GD"
         << setw(6) << "PTS" << "\n";
    for (const LeagueTeam& team : table)
        cout << left << setw(24) << team.name
             << right << setw(4) << team.played << setw(4) << team.wins
             << setw(4) << team.draws << setw(4) << team.losses
             << setw(5) << team.goalsFor << setw(5) << team.goalsAgainst
             << setw(5) << team.goalsFor - team.goalsAgainst
             << setw(6) << team.points << "\n";
    cout << "===============================================\n";
}

void playNextMatchday(Team& myTeam, Season& season)
{
    if (season.teams.size() != 5)
    {
        initializeSeason(season, myTeam);
        cout << "A new five-team league season has been created.\n";
    }
    if (season.currentRound >= 10)
    {
        cout << "The season is already complete!\n";
        displayLeagueTable(season);
        return;
    }

    // Six slots allow one team to have a bye each matchday.
    vector<int> slots = {0, 1, 2, 3, 4, -1};
    int scheduleRound = season.currentRound % 5;
    bool returnLeg = season.currentRound >= 5;
    for (int round = 0; round < scheduleRound; round++)
    {
        int last = slots.back();
        for (int i = 5; i > 1; i--)
            slots[i] = slots[i - 1];
        slots[1] = last;
    }

    cout << "\n========== MATCHDAY " << season.currentRound + 1
         << " ==========\n";
    for (int i = 0; i < 3; i++)
    {
        int first = slots[i];
        int second = slots[5 - i];
        if (first == -1 || second == -1)
        {
            int resting = (first == -1) ? second : first;
            cout << season.teams[resting].name
                 << " has a bye this matchday.\n";
            continue;
        }

        // The second half repeats every fixture with home and away reversed.
        if (returnLeg) swap(first, second);

        LeagueTeam& home = season.teams[first];
        LeagueTeam& away = season.teams[second];
        int homeRating = (first == 0) ? calculateTeamOverall(myTeam) : home.rating;
        int awayRating = (second == 0) ? calculateTeamOverall(myTeam) : away.rating;
        int homeGoals = generateSeasonGoals(homeRating, awayRating);
        int awayGoals = generateSeasonGoals(awayRating, homeRating);

        cout << home.name << " " << homeGoals << " - "
             << awayGoals << " " << away.name << "\n";
        updateLeagueResult(home, away, homeGoals, awayGoals);
        if (first == 0)
        {
            updateUserSeasonPlayerStats(myTeam, homeGoals, awayGoals);
            awardMatchIncome(myTeam, homeGoals, awayGoals);
        }
        else if (second == 0)
        {
            updateUserSeasonPlayerStats(myTeam, awayGoals, homeGoals);
            awardMatchIncome(myTeam, awayGoals, homeGoals);
        }
    }

    season.currentRound++;
    displayLeagueTable(season);
    if (season.currentRound == 10)
    {
        vector<LeagueTeam> finalTable = season.teams;
        sort(finalTable.begin(), finalTable.end(),
             [](const LeagueTeam& a, const LeagueTeam& b)
             {
                 if (a.points != b.points) return a.points > b.points;
                 int gdA = a.goalsFor - a.goalsAgainst;
                 int gdB = b.goalsFor - b.goalsAgainst;
                 if (gdA != gdB) return gdA > gdB;
                 if (a.goalsFor != b.goalsFor) return a.goalsFor > b.goalsFor;
                 return a.name < b.name;
             });
        cout << "\nSEASON COMPLETE! CHAMPIONS: "
             << finalTable[0].name << "!\n";

        if (!season.prizePaid)
        {
            int position = 0;
            for (int i = 0; i < static_cast<int>(finalTable.size()); i++)
                if (finalTable[i].name == myTeam.name) position = i + 1;

            if (position < 1 || position > 5) { cout << "Invalid league team.\n"; return; }
            const int prizes[] = {100, 60, 35, 15, 5};
            LeagueTeam record = season.teams[0];
            record.rating = position;
            season.history.push_back(record);
            int prize = applyRewardRate(myTeam, prizes[position - 1]);
            myTeam.budget += prize;
            myTeam.prizeIncome += prize;
            season.prizePaid = true;
            cout << myTeam.name << " finished " << position
                 << (position == 1 ? "st" : position == 2 ? "nd" : position == 3 ? "rd" : "th")
                 << " and earned $" << prize << "M in prize money!\n"
                 << "New transfer budget: $" << myTeam.budget << "M\n";
        }
    }
}

void saveSeason(const Season& season, const Team& myTeam)
{
    if (season.teams.empty())
    {
        cout << "There is no season to save yet. Start a season first.\n";
        return;
    }
    ofstream out("saved_season.txt");
    if (!out)
    {
        cout << "Could not save the season.\n";
        return;
    }
    out << "SOCCER_SEASON_V5\n" << season.currentRound << "\n"
        << season.teams.size() << "\n" << (season.prizePaid ? 1 : 0) << "\n"
        << quoted(myTeam.difficulty) << "\n" << myTeam.rewardRate << "\n"
        << myTeam.budget << "\n" << myTeam.transferSpent << " "
        << myTeam.transferIncome << " " << myTeam.matchIncome << " "
        << myTeam.prizeIncome << "\n";
    for (const LeagueTeam& team : season.teams)
        out << quoted(team.name) << " " << team.rating << " "
            << team.played << " " << team.wins << " " << team.draws << " "
            << team.losses << " " << team.goalsFor << " "
            << team.goalsAgainst << " " << team.points << "\n";
    out << season.number << "\n" << season.history.size() << "\n";
    for (const LeagueTeam& t : season.history)
        out << quoted(t.name) << " " << t.rating << " " << t.played << " "
            << t.wins << " " << t.draws << " " << t.losses << " "
            << t.goalsFor << " " << t.goalsAgainst << " " << t.points << "\n";
    out << quoted(myTeam.name) << " " << quoted(myTeam.formation) << " " << myTeam.squad.size() << "\n";
    for (const Player& p : myTeam.squad)
        out << quoted(p.name) << " " << quoted(p.position) << " " << p.overall << " "
            << p.shooting << " " << p.passing << " " << p.defending << " " << p.physicality << " "
            << p.value << " " << p.appearances << " " << p.goals << " " << p.assists << " " << p.cleanSheets << "\n";
    for (const Player& p : myTeam.startingXI) out << quoted(p.name) << "\n";
    cout << "Season progress and current club budget saved to saved_season.txt!\n";
}

void loadSeason(Season& season, Team& myTeam)
{
    ifstream in("saved_season.txt");
    if (!in)
    {
        cout << "No saved_season.txt file found.\n";
        return;
    }

    Season loaded;
    Team restored = myTeam;
    bool version5 = false;
    string firstLine;
    getline(in, firstLine);
    version5 = (firstLine == "SOCCER_SEASON_V5");
    bool version4 = (firstLine == "SOCCER_SEASON_V4");
    bool version3 = (firstLine == "SOCCER_SEASON_V3");
    bool version2 = (firstLine == "SOCCER_SEASON_V2");
    size_t teamCount = 0;
    int prizePaid = 0;
    if (version5 || version4 || version3)
    {
        if (!(in >> loaded.currentRound >> teamCount >> prizePaid
                 >> quoted(restored.difficulty) >> restored.rewardRate
                 >> restored.budget >> restored.transferSpent
                 >> restored.transferIncome >> restored.matchIncome
                 >> restored.prizeIncome))
        {
            cout << "Season save file is damaged or incomplete.\n";
            return;
        }
    }
    else if (version2)
    {
        if (!(in >> loaded.currentRound >> teamCount >> prizePaid >> restored.budget))
        {
            cout << "Season save file is damaged or incomplete.\n";
            return;
        }
    }
    else
    {
        istringstream oldHeader(firstLine);
        if (!(oldHeader >> loaded.currentRound) || !(in >> teamCount))
        {
            cout << "Season save file is damaged or incomplete.\n";
            return;
        }
    }

    if (teamCount != 5 || loaded.currentRound < 0 || loaded.currentRound > 10)
    {
        cout << "Season save file is damaged or incomplete.\n";
        return;
    }
    loaded.prizePaid = (prizePaid != 0);
    for (size_t i = 0; i < teamCount; i++)
    {
        LeagueTeam team;
        if (!(in >> quoted(team.name) >> team.rating >> team.played
                  >> team.wins >> team.draws >> team.losses
                  >> team.goalsFor >> team.goalsAgainst >> team.points))
        {
            cout << "Season save file is damaged or incomplete.\n";
            return;
        }
        loaded.teams.push_back(team);
    }
    if (version5)
    {
        size_t count, squadSize;
        if (!(in >> loaded.number >> count) || loaded.number < 1 || count > 100000) { cout << "Invalid career save.\n"; return; }
        for (size_t i = 0; i < count; i++)
        {
            LeagueTeam t;
            if (!(in >> quoted(t.name) >> t.rating >> t.played >> t.wins >> t.draws >> t.losses >> t.goalsFor >> t.goalsAgainst >> t.points)) { cout << "Invalid career history.\n"; return; }
            loaded.history.push_back(t);
        }
        if (!(in >> quoted(restored.name) >> quoted(restored.formation) >> squadSize) || squadSize < 11 || squadSize > 10000) { cout << "Invalid squad.\n"; return; }
        restored.squad.clear(); restored.startingXI.clear();
        for (size_t i = 0; i < squadSize; i++)
        {
            Player p;
            if (!(in >> quoted(p.name) >> quoted(p.position) >> p.overall >> p.shooting >> p.passing >> p.defending >> p.physicality >> p.value >> p.appearances >> p.goals >> p.assists >> p.cleanSheets)) { cout << "Invalid player data.\n"; return; }
            restored.squad.push_back(p);
        }
        for (int i = 0; i < 11; i++)
        {
            string name;
            if (!(in >> quoted(name))) { cout << "Invalid lineup.\n"; return; }
            auto it = find_if(restored.squad.begin(), restored.squad.end(), [&](const Player& p){ return p.name == name; });
            if (it == restored.squad.end()) { cout << "Invalid lineup.\n"; return; }
            restored.startingXI.push_back(*it);
        }
    }
    else if (loaded.currentRound == 10 && loaded.prizePaid)
    {
        auto table = loaded.teams;
        sort(table.begin(), table.end(), [](const LeagueTeam& a, const LeagueTeam& b){
            if (a.points != b.points) return a.points > b.points;
            if (a.goalsFor-a.goalsAgainst != b.goalsFor-b.goalsAgainst) return a.goalsFor-a.goalsAgainst > b.goalsFor-b.goalsAgainst;
            if (a.goalsFor != b.goalsFor) return a.goalsFor > b.goalsFor;
            return a.name < b.name;
        });
        LeagueTeam t = loaded.teams[0];
        for (int i=0;i<5;i++) if(table[i].name == t.name) t.rating=i+1;
        loaded.history.push_back(t);
    }
    if (loaded.teams[0].name != restored.name || restored.budget < 0 ||
        restored.rewardRate < 1 || restored.rewardRate > 100 ||
        (loaded.currentRound == 10) != loaded.prizePaid)
    { cout << "Inconsistent career save.\n"; return; }
    myTeam = restored;
    season = loaded;
    cout << "Season loaded successfully!";
    if (version2 || version3 || version4 || version5)
        cout << " Club budget restored to $" << restored.budget << "M.";
    cout << "\n";
    displayLeagueTable(season);
}

void viewCareerHistory(const Season& season)
{
    int titles=0, wins=0, draws=0, losses=0, gf=0, ga=0;
    cout << "\n===== CAREER HISTORY (COMPLETED SEASONS) =====\n";
    for (size_t i=0; i<season.history.size(); i++)
    {
        const LeagueTeam& t=season.history[i];
        cout << "Season " << i+1 << ": Position " << t.rating << " | Points " << t.points << "\n";
        if(t.rating==1) titles++;
        wins+=t.wins; draws+=t.draws; losses+=t.losses; gf+=t.goalsFor; ga+=t.goalsAgainst;
    }
    cout << "League titles: " << titles << "\nWins: " << wins << " | Draws: " << draws << " | Losses: " << losses << "\nGoals for: " << gf << " | Goals against: " << ga << "\n";
}

void startNextSeason(Team& myTeam, Season& season)
{
    if (season.currentRound != 10 || !season.prizePaid)
    {
        cout << "Finish the current season first.\n"; return;
    }
    season.number++;
    initializeSeason(season, myTeam);
    for (Player& p : myTeam.squad) p.appearances=p.goals=p.assists=p.cleanSheets=0;
    for (Player& p : myTeam.startingXI) p.appearances=p.goals=p.assists=p.cleanSheets=0;
    int funding=applyRewardRate(myTeam, 50);
    myTeam.budget += funding;
    myTeam.prizeIncome += funding;
    cout << "Welcome to season " << season.number << "! New season funding: $" << funding << "M\n";
}

void seasonMode(Team& myTeam, Season& season)
{
    if (season.teams.empty())
        initializeSeason(season, myTeam);
    int choice;
    do
    {
        cout << "\n========== SEASON MODE (HOME & AWAY LEAGUE) ==========\n"
             << "Season: " << season.number << "\n"
             << "Matchday: " << season.currentRound << " / 10\n"
             << "Club budget: $" << myTeam.budget << "M\n"
             << "1. Play next matchday\n"
             << "2. View league table\n"
             << "3. Save season\n"
             << "4. Load season\n"
             << "5. Start next season\n"
             << "6. View career history\n"
             << "0. Return to manager menu\n"
             << "Choose an option: ";
        choice = getIntegerInput();
        switch (choice)
        {
            case 1: playNextMatchday(myTeam, season); break;
            case 2: displayLeagueTable(season); break;
            case 3: saveSeason(season, myTeam); break;
            case 4: loadSeason(season, myTeam); break;
            case 5: startNextSeason(myTeam, season); break;
            case 6: viewCareerHistory(season); break;
            case 0: break;
            default: cout << "Invalid option.\n";
        }
    } while (choice != 0);
}

int main()
{
    srand(static_cast<unsigned int>(time(0)));
    ifstream file("players.txt");
    if (!file)
    {
        cout << "Error opening players.txt. Check your CLion working directory.\n";
        return 1;
    }

    vector<Player> players;
    Player player;
    while (file >> player.name >> player.position >> player.overall
                >> player.shooting >> player.passing >> player.defending
                >> player.physicality >> player.value)
        players.push_back(player);
    file.close();

    // Sort the player database from lowest market value to highest.
    // This also keeps player numbers consistent in the database and transfer market.
    stable_sort(players.begin(), players.end(),
                [](const Player& a, const Player& b)
                {
                    return a.value < b.value;
                });

    if (players.size() < 11)
    {
        cout << "Not enough players in the database.\n";
        return 1;
    }

    Team myTeam;
    myTeam.name = "Manchester City";
    Season season;

    chooseDifficulty(myTeam);
    do
    {
        chooseFormation(myTeam);
        if (minimumLineupCost(players, getRequiredPositions(myTeam.formation), {}) <= myTeam.budget) break;
        cout << "This formation cannot be completed within your budget.\n";
        bool possible = false;
        for (const string formation : {"4-3-3", "4-4-2", "3-5-2", "4-2-3-1"})
            if (minimumLineupCost(players, getRequiredPositions(formation), {}) <= myTeam.budget) possible = true;
        if (!possible) { cout << "No affordable formation. Restart with a higher budget.\n"; return 1; }
    } while (true);
    selectStartingXI(players, myTeam);

    int choice;
    do
    {
        cout << "\n===== " << myTeam.name << " MANAGER =====\n"
             << "1. View starting XI\n"
             << "2. View full squad\n"
             << "3. Transfer market\n"
             << "4. View team ratings\n"
             << "5. Simulate a match\n"
             << "6. Edit starting XI\n"
             << "7. View player statistics\n"
             << "8. Save team\n"
             << "9. Load saved team\n"
             << "10. Season mode\n"
             << "11. View club finances\n"
             << "0. Exit game\n"
             << "Choose an option: ";
        choice = getIntegerInput();

        switch (choice)
        {
            case 1:
                cout << "\n===== YOUR STARTING XI (" << myTeam.formation << ") =====\n";
                for (int i = 0; i < static_cast<int>(myTeam.startingXI.size()); i++)
                    cout << i + 1 << ". " << myTeam.startingXI[i].name
                         << " - " << myTeam.startingXI[i].position << "\n";
                break;

            case 2:
                displaySquad(myTeam);
                break;

            case 3:
                transferMarket(players, myTeam);
                break;

            case 4:
                cout << "\n===== TEAM RATINGS =====\n"
                     << "Defense Rating: " << calculateDefenseRating(myTeam) << "\n"
                     << "Midfield Rating: " << calculateMidfieldRating(myTeam) << "\n"
                     << "Attack Rating: " << calculateAttackRating(myTeam) << "\n"
                     << "Team Overall: " << calculateTeamOverall(myTeam) << "\n";
                break;

            case 5:
            {
                int opponentRating = getOpponentRating();
                simulateMatch(myTeam, opponentRating);
                break;
            }

            case 6:
                editStartingXI(myTeam);
                break;

            case 7:
                viewPlayerStats(myTeam);
                break;

            case 8:
                saveTeam(myTeam);
                break;

            case 9:
                if (!season.teams.empty())
                    cout << "A career is active. Load your career from Season Mode instead.\n";
                else loadTeam(myTeam);
                break;

            case 10:
                seasonMode(myTeam, season);
                break;

            case 11:
                viewClubFinances(myTeam);
                break;

            case 0:
                cout << "Thanks for playing!\n";
                break;

            default:
                cout << "Invalid option.\n";
        }
    } while (choice != 0);

    return 0;
}