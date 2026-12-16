# Soccer Manager & Match Simulator

![Language](https://img.shields.io/badge/Language-C%2B%2B-blue)
![Standard](https://img.shields.io/badge/Standard-C%2B%2B20-blue)
![Build](https://img.shields.io/badge/Build-CMake-green)
![Status](https://img.shields.io/badge/Status-Completed-brightgreen)

A terminal-based soccer management and match simulation application developed as an Honors Computer Science semester project at Texas State University.

## Project Highlights

| Feature | Scale |
|---|---:|
| C++ source code | 1,387 lines |
| Player database | 200 players |
| Tactical formations | 4 |
| Difficulty levels | 4 |
| League teams | 5 |
| Matches per team per season | 8 |

**Developer:** Joseph Thomas  
**University:** Texas State University  
**Major:** Electrical Engineering  
**Course:** Honors CS 1428  
**Completed:** November 2026

---

## Project Description

The Soccer Manager & Match Simulator is a C++ program that allows
users to create and manage their own soccer team. Users can select
players, build a starting lineup, buy and sell players, manage
their finances, simulate matches, and compete in multiple seasons.

I chose this project because I enjoy soccer and wanted to combine
my interests with the programming concepts I learned in CS 1428.

## Gameplay Screenshots

### Main Menu
Central interface for squad management, transfers,
match simulation, finances and season progression.

![Main Menu](screenshots/main-menu.png)

### Starting XI and Tactical Formation
Customizable starting lineup with position-based
player selection and tactical formations.

![Starting XI](screenshots/starting-xi.png)

### Transfer Market
Player recruitment, selling, squad management
and transfer budget controls.

![Transfer Market](screenshots/transfer-market.png)

### Match Simulation
Simulated match results featuring possession,
shots, disciplinary cards, goal scorers,
player statistics and financial rewards.

![Match Results](screenshots/match-results.png)

### Season Mode and League Standings
Multi-team league simulation featuring home and
away fixtures, league standings, club finances,
season persistence and career progression.

![League Standings](screenshots/league-table.png)

## Project Features

- Database of 200 soccer players
- Four difficulty levels
- Four team formations
- Starting XI selection
- Squad management
- Player transfer market
- Buying and selling players
- Team rating calculations
- Match simulation
- Individual player statistics
- Club finances and transfer budgets
- Match rewards and league prize money
- Home and away league fixtures
- Multiple consecutive seasons
- Career history and league titles
- Save and load functionality
- Input validation and error handling

## Required Files

- `main.cpp` - Main C++ source code
- `players.txt` - Player database
- `CMakeLists.txt` - Project configuration
- `README.md` - Project documentation and user guide

## System Requirements

- C++20-compatible compiler
- CMake 4.3 or later
- CLion or another compatible C++ development environment
- players.txt included in the working directory

## Installation and Setup

1. Download the project files.
2. Open the project folder in CLion.
3. Make sure `main.cpp` and `players.txt` are included.
4. Make sure the project uses C++20 or later.
5. Set the working directory to the folder containing `players.txt`.
6. Build and run the program.

If the program displays an error opening `players.txt`, check the
working directory in the CLion Run/Debug Configurations.

## User Guide

### Step 1: Choose a Difficulty

When the program starts, the user selects a difficulty level.

| Difficulty | Starting Budget | Reward Rate |
|------------|-----------------|-------------|
| Easy       | $1,500M         | 100%        |
| Normal     | $1,000M         | 100%        |
| Hard       | $750M           | 85%         |
| Ultimate   | $500M           | 70%         |

Higher difficulties provide smaller starting budgets and lower
financial rewards, making team management more challenging.

All monetary values are represented in millions.

### Step 2: Choose a Formation

The user can choose from four formations:

1. 4-3-3
2. 4-4-2
3. 3-5-2
4. 4-2-3-1

Each formation has different position requirements that must be
met when selecting the starting XI.

### Step 3: Select a Starting XI

The program displays the available players in order of market
value, from cheapest to most expensive.

Each player has the following information:

- Name
- Position
- Overall rating
- Shooting
- Passing
- Defending
- Physicality
- Market value

The user selects 11 players by entering their player numbers.

The program checks that:

- The player number is valid.
- The player has not already been selected.
- The player fits the selected formation.
- The player is affordable.
- Enough money remains to complete the starting XI.

The cost of each selected player is deducted from the club budget.

### Step 4: Manager Menu

After completing the starting XI, the user can access the
main manager menu.

| Option | Description |
|--------|-------------|
| 1 | View starting XI |
| 2 | View full squad |
| 3 | Transfer market |
| 4 | View team ratings |
| 5 | Simulate a match |
| 6 | Edit starting XI |
| 7 | View player statistics |
| 8 | Save team |
| 9 | Load saved team |
| 10 | Season Mode |
| 11 | View club finances |
| 0 | Exit game |

Enter the number corresponding to the desired option.

## Transfer Market

The transfer market allows users to improve their squad by
buying and selling players.

Players are displayed in order of market value.

When purchasing a player, the program checks whether the user
already owns the player and whether the club can afford them.

Purchased players are added to the squad and can be selected
as replacements for players in the starting XI.

Players can also be sold to increase the club budget.

The selling price is 90% of the player's market value.

Starting XI players must be replaced before they can be sold.

## Team Ratings

The program calculates three main team ratings:

- Defense rating
- Midfield rating
- Attack rating

Each rating is calculated using the relevant attributes of
the players in that position group.

The overall team rating is calculated by averaging the three
ratings.

These ratings are used during match simulations.

## Match Simulation

The user can simulate an individual match by entering an
opponent rating between 1 and 99.

The program uses team ratings and random number generation
to produce match results.

The match results include:

- Final score
- Shots
- Possession
- Yellow cards
- Red cards
- Goal scorers
- Assists

Player statistics and club finances are updated after the match.

## Player Statistics

The program tracks the following statistics:

- Appearances
- Goals
- Assists
- Clean sheets

These statistics are updated as matches are played.

Users can view their player statistics through the manager menu.

## Club Finances

The financial system allows users to manage their transfer
budget throughout their managerial career.

The club earns money through match performances, player sales,
league prize money, and new season funding.

### Match Rewards

| Achievement | Base Reward |
|-------------|-------------|
| Win | $15M |
| Draw | $5M |
| Score three or more goals | $5M |
| Clean sheet | $3M |

Rewards can be combined and are adjusted according to the
selected difficulty level.

### League Prize Money

| Finishing Position | Base Prize |
|--------------------|------------|
| 1st | $100M |
| 2nd | $60M |
| 3rd | $35M |
| 4th | $15M |
| 5th | $5M |

Prize money is also adjusted according to the difficulty level.

## Season Mode

Season Mode allows the user to compete in a five-team league.

The teams are:

- Manchester City (user-controlled team)
- Arsenal
- Liverpool
- Chelsea
- Manchester United

Each team plays every opponent twice, once at home and once
away.

Each season consists of ten matchdays, with each team playing
eight matches and receiving two byes.

### League Points System

- Win: 3 points
- Draw: 1 point
- Loss: 0 points

The league table displays:

- Matches played
- Wins
- Draws
- Losses
- Goals scored
- Goals conceded
- Goal difference
- Total points

At the end of the season, the league champion is announced
and the user receives prize money based on their finishing
position.

## Career Mode

After completing a season, the user can start another season
without restarting the program.

The following information carries over:

- Club squad
- Starting XI
- Formation
- Remaining transfer budget
- Difficulty level
- Career history
- League titles
- Career league statistics

The league standings, matchdays, and player season statistics
are reset when a new season begins.

### New Season Funding

| Difficulty | Additional Funding |
|------------|--------------------|
| Easy | $50M |
| Normal | $50M |
| Hard | $42M |
| Ultimate | $35M |

The user can continue playing multiple seasons while improving
their squad and competing for league titles.

## Save and Load Functionality

The program allows users to save and load their progress.

Save files include:

- `saved_team.txt`
- `saved_season.txt`

These files are automatically created when the user selects
the corresponding save option.

Users should save their progress before exiting the program.

## Player Database

The player database is stored in `players.txt`.

Each line contains the following information in this order:

Name Position Overall Shooting Passing Defending Physicality Value

Example:

    Erling_Haaland ST 91 94 79 45 88 150

Underscores are used instead of spaces in player names so
the program can correctly read the information from the file.

The player ratings and market values are approximate values
created for the purposes of the simulation.

## Programming Concepts Used

### Conditional Statements

Used to make decisions, validate selections, determine match
results, and handle menu options.

### Loops

For loops, while loops, and do-while loops are used to display
players, calculate ratings, repeat menus, and simulate seasons.

### Functions

Functions divide the program into smaller sections, making
the code easier to understand, test, and maintain.

### Structures

Structures are used to organize related information about
players, teams, league standings, and seasons.

### Vectors

Vectors are used to store the player database, squads,
starting lineups, and league information.

### File Input and Output

File input and output are used to read the player database
and save or load game progress.

### Sorting

Sorting is used to organize players by market value and
league teams by their performance.

### Random Number Generation

Random number generation is used to create different match
results and player performances.

### Input Validation

Input validation prevents invalid menu selections, duplicate
players, unaffordable purchases, and other user errors.

## Challenges and Solutions

One of the first challenges was getting the program to open
the player database. This was resolved by correcting the
working directory in CLion.

Another challenge was making sure players could only be
selected for positions that fit the chosen formation.

The financial system also required additional validation to
prevent users from spending too much money before completing
their starting XI.

Creating Season Mode required a scheduling system that allowed
each team to play every opponent twice while accounting for
the odd number of teams in the league.

Throughout development, I tested the program in CLion and
made improvements based on the results.

## Testing

The program was tested during development to check:

- Player database loading
- Formation requirements
- Starting XI selection
- Invalid user inputs
- Transfer purchases and sales
- Budget calculations
- Match simulation
- League standings
- Multiple consecutive seasons
- Save and load functionality

Additional testing and debugging were performed to improve
the reliability of the program.

## Learning Reflection

This project helped me improve my understanding of C++ and
how different programming concepts can work together in a
larger application.

Before this project, most of my programming experience involved
smaller assignments. Developing this program helped me understand
the importance of organizing code into functions and using
structures and vectors to manage information.

I also learned that testing and debugging are important parts
of programming. As the program became more complex, I had to
consider more situations where errors could occur.

Overall, this project helped me become more comfortable with
problem-solving, developing larger programs, and applying
programming concepts to something I enjoy.

## Future Improvements

Possible future improvements include:

- More teams and leagues
- Player development
- Player contracts
- Injuries and suspensions
- Player retirement
- More detailed match simulations
- A graphical user interface

These features could make the program more realistic and
provide additional ways to manage a soccer team.

## AI Usage Acknowledgment

ChatGPT, developed by OpenAI, was used throughout the development
of this project, however every part of the code was only used once
understood.

AI assistance was used for:

- Brainstorming project ideas
- Planning program features
- Generating and explaining C++ code
- Identifying and fixing bugs
- Improving input validation
- Developing the player database
- Assisting with project documentation

I provided feedback on how I wanted the program to function,
tested the program in CLion, and worked through problems that
occurred during development.

AI was used as a development and learning tool throughout
the project.

AI Tool: OpenAI ChatGPT
Website: https://chatgpt.com/

## Conclusion

The Soccer Manager & Match Simulator combines my interest
in soccer with the programming concepts covered in CS 1428.

The completed program allows users to build and manage a
soccer team, compete in league seasons, manage finances,
and develop their own managerial career.

This project gave me experience developing, testing, and
improving a larger C++ application.

## Author

Joseph Thomas

Texas State University

Electrical Engineering

CS 1428 - Foundations of Computer Science I
