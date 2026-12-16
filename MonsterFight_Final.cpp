#include<iostream>
#include <queue>
#include <chrono>
#include <thread>
#include <windows.h>

using namespace std;
using std::cout;
using std::cin;

class Monster {
    string species; // Name of species (Goblin, troll, or orc)
    string name; // Ex: Red Goblin, Blue Troll, Red Orc
    int hp_max; // When health reaches zero the monster dies.
    int hp_curr; // Current health
    int atk; // How much damage is dealt by each attack.

    int num_atks = 1; // How many times each turn they attack. All Monsters can attack at least once. 
    int regen = 0;
    int dmg_block = 0; 
    int dmg_reflect = 0;
    bool is_alive = true;

    // Stats for each monster type (0-100)
    /* Goblins
        - "Can attack multiple times per turn and deal great damage"
        - "weak and have low health." */
    int hp_goblin = 26;
    int atk_goblin = 10;
    int num_atks_goblin = 5;

    /*Trolls
        - "Large with a strong attack"
        - "high health that regenerates."*/
    int hp_troll = 67; 
        /* if you, the reviewer, have been in the vicinity of any gen alpha people,
        then let me just say the troll genuinely has to have 67 health for this system to balance.
        i swear on both of my grandfathers that i am not trying to make a 67 joke with the troll.*/
    int atk_troll = 12;
    int regen_troll = 2; // A fixed amount of health that is regenerated every turn until they are at their starting health
    
    /*Orcs
        - "Armed with a spiked shield that both blocks and reflects damage"
        - "Have average health and a weak attack."*/
    int hp_orc = 32;
    int atk_orc = 9;
    int dmg_block_orc = 6; // A fixed amount by which to reduce damage from all attacks
    int dmg_reflect_orc = 1; // A fixed amount of damage to be dealt to the attacker when hit

    public:
        // Constructor for a specified Monster
        Monster(string species_name) {
            species = species_name;
            setSpecies(species); //Set stats for species
        }

        string getSpecies() {
            return species;
        }
        /*
        void printRegistrationSuccess() {
            //cout << "- " << getSpecies() << " successfully registered to the Arena" << endl;
        }*/
        void setSpecies(string species_name) {
            if (species_name == "Goblin") {
                hp_max = hp_goblin;
                atk = atk_goblin;

                num_atks = num_atks_goblin;
                //printRegistrationSuccess();
                
            } else if (species_name == "Troll") {
                hp_max = hp_troll;
                atk = atk_troll;

                regen = regen_troll;
                //printRegistrationSuccess();

            } else if (species_name == "Orc") {
                hp_max = hp_orc;
                atk = atk_orc;

                dmg_block = dmg_block_orc; 
                dmg_reflect = dmg_reflect_orc;
                //printRegistrationSuccess();

            } else {
                cout << "HALT, " << species_name << " is not eligible to fight in the Arena";
            }
            hp_curr = hp_max;
        }
        string getName() {
            return name;
        }
        void setName(string team_name) {
            name = team_name + " " + species;
        }
        int getHpMax() { return hp_max; }
        int getHpCurr() { return hp_curr; }
        void setHpCurr(int hp_curr_new) {
            if (hp_curr_new > hp_max) {
                hp_curr = hp_max;
                setIsAlive(true);
            } else if (hp_curr <= 0) {
                hp_curr = 0;
                cout << "   " << species << " has died" << endl;
                setIsAlive(false);
            } else {
                hp_curr = hp_curr_new;
                setIsAlive(true);
            }
        }
        int getAtk() { return atk; }
        bool getIsAlive() { return is_alive; }
        void setIsAlive() { is_alive = !is_alive; }
        void setIsAlive(bool is_alive_new) { is_alive = is_alive_new; }
        int getNumAtks() { return num_atks;}
        int getRegen() { return regen; }
        int getDmgBlocked() { return dmg_block; }
        int getDmgReflected() { return dmg_reflect; }
        void heal() {
            if (species == "Troll") {
                hp_curr += regen;
                // Cap healing
                if (hp_curr > hp_max) { hp_curr = hp_max; }
                setHpCurr(hp_curr);
            } else {
                cout << species << " cannot regenerate" << endl; 
            }
        }
};

queue<Monster> team_01;
queue<Monster> team_02;

string team_01_name = "RED";
string team_02_name = "BLUE";
//string test_team_winner_name = "TEST";

// Removes leader if they become dead during playRound()
void removeDead() {
    if (team_01.front().getIsAlive() == false || (team_01.front().getHpCurr() <= 0)) {
        cout << "Removing " << team_01.front().getSpecies() << " from roster." << endl;
        team_01.pop();
    }
    if (team_02.front().getIsAlive() == false || (team_02.front().getHpCurr() <= 0)) {
        cout << "Removing " << team_02.front().getSpecies() << " from roster." << endl;
        team_02.pop();
    }
}

// Empty out both queues to prepare for the next battle at the end of playRound()
void clearTeams() {
    cout << "Resetting arena..." << endl << endl;
    this_thread::sleep_for(chrono::milliseconds(2500));
    while (!team_01.empty()) { team_01.pop(); }
    while (!team_02.empty()) { team_02.pop(); }
}

// Print the turn count in playRound()
void printTurn(int turn_num) { cout << endl << "Turn " << turn_num << endl << endl; }

// Print action in playRound()
void printAction(Monster attacker, Monster target, string attacker_team, string target_team) { 
        cout << "[ " << attacker_team << " " << attacker.getSpecies() << " (" << attacker.getHpCurr() << "/" << attacker.getHpMax() << ") | " << 
                                                target.getSpecies() << " (" << target.getHpCurr() << "/" << target.getHpMax() << ") " << target_team << " ]" << endl;
}

// Print the team's roster in main()
void printTeamRoster(string team_name, queue<Monster> team) {
    int i = 0;
    cout << team_name << "'s roster: " << endl;
    this_thread::sleep_for(chrono::milliseconds(500));
    while (i <= team.size()) {
        cout << "- " << team.front().getSpecies() << endl;
        team.pop();
        i++;
        this_thread::sleep_for(chrono::milliseconds(500));
    }
    this_thread::sleep_for(chrono::milliseconds(500));
    cout << endl;
}

// Builds random teams for battle seven in main()
queue<Monster> buildRandomTeam(string team_name, queue<Monster> team) {
    for (int i = 0; i < 4; i++) {
        int n = rand() % 3;
        if (n == 0) {
            cout << "- Goblin added to Team " << team_name << endl;
            team.push(Monster("Goblin"));
        } else if (n == 1) {
            cout << "- Troll added to Team " << team_name << endl;
            team.push(Monster("Troll"));
        } else if (n == 2) {
           cout << "- Orc added to Team " << team_name << endl;
            team.push(Monster("Orc"));
        } else {
            cout << "HALT: This monster was found trespassing into the arena" << endl;
        }
        this_thread::sleep_for(chrono::milliseconds(500));
    }
    this_thread::sleep_for(chrono::milliseconds(500));
    return team;
}

// Deals turn actions in playRound()
tuple<Monster, Monster, string, string> attack(Monster attacker, Monster target, string attacker_team, string target_team) {  
    // Get attacker's stats
    string a_species = attacker.getSpecies(); // Species
    int a_atk = attacker.getAtk(); // Attack stat
    int a_num_atks = attacker.getNumAtks(); // Number of attacks
    int a_hp = attacker.getHpCurr(); // Current HP
    attacker.setName(attacker_team);
    string a_name = attacker.getName();

    // Get target's stats
    string t_species = target.getSpecies(); // Species
    int t_hp = target.getHpCurr(); // Current HP
    target.setName(target_team);
    string t_name = target.getName();

    // Make sure the attacker and target are alive in the first place
    if (attacker.getIsAlive() && target.getIsAlive()) {
        // Print stats
        cout << a_name << " is attacking " << t_name << endl; 

        // Attack
        for (int i = 0; i < a_num_atks; i++) {
            // If species is a goblin, then this for loop will run more than once
            cout << (i + 1) << ". " << a_name << " attacks " << t_name << " for " << a_atk << " damage" << endl;
            
            // After attacking, trolls will heal
            if (a_species == "Troll") {
                cout << "   " << a_name << " regenerates " << attacker.getRegen() << " health" << endl;
                attacker.heal();
                a_hp = attacker.getHpCurr(); // Current HP
            }
            // If target species is Orc
            if (t_species == "Orc") {
                // Get target Orc's block stat and reflect stat
                int t_block = target.getDmgBlocked(); // Target's dmg block stat
                int t_reflect = target.getDmgReflected(); // Target's dmg reflect stat

                // Reduce attacker's attack by target Orc's blocked DMG
                a_atk -= t_block;
                cout << "   " << t_name << " blocks " << t_block << " incoming DMG." << endl;
                                
                // If not all of the attacker's attack has been blocked yet, reflect the remaining amount
                if (a_atk > 0) {
                    // Reduce attacker's attack by target Orc's reflected DMG
                    a_atk -= t_reflect;
                    cout << "   " << t_name << " reflects " << t_reflect << " DMG onto " << a_name << "." << endl;
                    
                    // Block reflected damage if attacker is also an Orc.
                    if (a_species == "Orc") {
                        int a_block = attacker.getDmgBlocked(); // Attacker's dmg block stat
                        t_reflect -= a_block;

                        // Set dmg reflected to 0 if it goes negative so it doesn't deal negative dmg
                        if (t_reflect < 0) { t_reflect = 0; }

                        cout << "   " << a_name << " blocks " << a_block << " reflected DMG." << endl;
                        // Reflected DMG will only be blocked and will not reflect again
                    }

                    // Reduce attacker's HP by the DMG reflected
                    a_hp -= t_reflect;
                    attacker.setHpCurr(a_hp);
                    cout << "   " << a_name << " took " << t_reflect << " DMG." << endl;
                    if (!attacker.getIsAlive() || attacker.getHpCurr() <= 0) { 
                        break;
                    }
                }
                // Minimum ATK is 0. Don't deal negative damage
                if (a_atk < 0) { a_atk = 0; }
            }
            t_hp -= a_atk; // Reduce target HP by attack
            target.setHpCurr(t_hp);
            // If target is dead, break the loop early
            if (!target.getIsAlive()) { break; }

            a_atk = attacker.getAtk(); // Reset attack stat
        }
    }
    cout << endl << endl;
    return tuple<Monster, Monster, string, string> (attacker, target, attacker_team, target_team);
}

// Plays out a fall battle in main()
void playRound() {
    cout << "BATTLE STARTING..." << endl << endl;
    this_thread::sleep_for(chrono::milliseconds(1000));

    int turn = 0;
    while (team_01.size() > 0 && team_02.size() > 0) {

        string attacker_team;
        string target_team;
        
        // Team one's turn
        turn++;
        printTurn(turn);
        printAction(team_01.front(), team_02.front(), team_01_name, team_02_name);

        tie(team_01.front(), team_02.front(), attacker_team, target_team) = attack(team_01.front(), team_02.front(), team_01_name, team_02_name); // Attacker: team one, Target: team 2
        removeDead(); // Check for death from either side

        // Check for a win condition if there are no available fighters on either team
        if (team_02.size() <= 0 && team_01.size() <= 0) {
            cout << "Battle over. No team won." << endl;
            break;
        } 
        if (team_02.size() <= 0) {
            cout << "Battle over. " << team_01_name << " wins!" << endl;
            break; // End the round
        }
        if (team_01.size() <= 0) {
            cout << "Battle over. " << team_02_name << " wins!" << endl;
            break; // End the round
        }

        //Team two's turn
        turn++;
        printTurn(turn);
        printAction(team_02.front(), team_01.front(), team_02_name, team_01_name);

        tie(team_02.front(), team_01.front(), attacker_team, target_team) = attack(team_02.front(), team_01.front(), team_02_name, team_01_name); // Attacker: team 2, Target: team 1
        removeDead(); // Check for death from either side

        // Check for a win condition if there are no available fighters on either team
        if (team_02.size() <= 0 && team_01.size() <= 0) {
            cout << "Battle over. No team won." << endl;
            break;
        } 
        if (team_01.size() <= 0) {
            cout << "Battle over. " << team_02_name << " wins!" << endl;
            break; // End the round
        }
        if (team_02.size() <= 0) {
            cout << "Battle over. " << team_01_name << " wins!" << endl;
            break; // End the round
        }
    }
    clearTeams();
    cout << "-----------------------------------" << endl << endl;
}

int main() {
    cout << "===================================" << endl;
    cout << "|          MONSTER ARENA          |" << endl;
    cout << "===================================" << endl;

    //Testing purposes
    bool play_six_battles = true; // Set to true for submission. Play the first six battles. Set false to skip to battle seven
    bool reverse_action_order = false; // Set to false for submission. Testing to see if monsters win only because they go first by reversing the order
    bool play_random_battle = true; // Set to true for submission. Whether or not to play the seventh battle
    
    if (play_six_battles) {
        /*
        Monster goblin_01 = Monster("Goblin");
        Monster goblin_02 = Monster("Goblin");
        Monster troll_01 = Monster("Troll");
        Monster troll_02 = Monster("Troll");
        Monster orc_01 = Monster("Orc");
        Monster orc_02 = Monster("Orc");
        Monster test_dragon = Monster("Dragon");*/
        
    cout << endl;
        if (!reverse_action_order) { 
            // Round 1: One goblin vs one troll. 
            cout << endl << "{ BATTLE ONE }" << endl << "Team " << team_01_name << " VS Team " << team_02_name << endl << endl;
            team_01.push(Monster("Goblin"));
            team_02.push(Monster("Troll"));
            printTeamRoster(team_01_name, team_01);
            printTeamRoster(team_02_name, team_02);
            playRound();

            // Round 2: One goblin vs two trolls.    
            cout << "{ BATTLE TWO }" << endl << "Team " << team_01_name << " VS Team " << team_02_name << endl << endl;
            team_01.push(Monster("Goblin"));
            team_02.push(Monster("Troll"));
            team_02.push(Monster("Troll"));
            printTeamRoster(team_01_name, team_01);
            printTeamRoster(team_02_name, team_02);
            playRound();
            
            // Round 3: One troll vs one orc.
            cout << "{ BATTLE THREE }" << endl << "Team " << team_01_name << " VS Team " << team_02_name << endl << endl;
            team_01.push(Monster("Troll"));
            team_02.push(Monster("Orc"));
            printTeamRoster(team_01_name, team_01);
            printTeamRoster(team_02_name, team_02);
            playRound();
            
            // Round 4: One troll vs two orc.
            cout << "{ BATTLE FOUR }" << endl << "Team " << team_01_name << " VS Team " << team_02_name  << endl << endl;
            team_01.push(Monster("Troll"));
            team_02.push(Monster("Orc"));
            team_02.push(Monster("Orc"));
            printTeamRoster(team_01_name, team_01);
            printTeamRoster(team_02_name, team_02);
            playRound();
            
            // Round 5: One orc vs one goblin.
            cout << "{ BATTLE FIVE }" << endl << "Team " << team_01_name << " VS Team " << team_02_name << endl << endl;
            team_01.push(Monster("Orc"));
            team_02.push(Monster("Goblin"));
            printTeamRoster(team_01_name, team_01);
            printTeamRoster(team_02_name, team_02);
            playRound();

            // Round 6: One orc vs two goblin.
            cout << "{ BATTLE SIX }" << endl << "Team " << team_01_name << " VS Team " << team_02_name << endl << endl;
            team_01.push(Monster("Orc"));
            team_02.push(Monster("Goblin"));
            team_02.push(Monster("Goblin"));
            printTeamRoster(team_01_name, team_01);
            printTeamRoster(team_02_name, team_02);
            playRound();

        } else if (reverse_action_order) {

            // Round 1: One troll vs one goblin. 
            cout << endl << "{ BATTLE ONE }" << endl << "Team " << team_01_name << " VS Team " << team_02_name << endl << endl;
            team_02.push(Monster("Goblin"));
            team_01.push(Monster("Orc"));
            printTeamRoster(team_01_name, team_01);
            printTeamRoster(team_02_name, team_02);
            playRound();

            // Round 2: Two trolls vs one goblin.    
            cout << "{ BATTLE TWO }" << endl << "Team " << team_01_name << " VS Team " << team_02_name << endl << endl;
            team_02.push(Monster("Goblin"));
            team_01.push(Monster("Troll"));
            team_01.push(Monster("Troll"));
            printTeamRoster(team_01_name, team_01);
            printTeamRoster(team_02_name, team_02);
            playRound();
            
            // Round 3: One orc vs one troll.
            cout << "{ BATTLE THREE }" << endl << "Team " << team_01_name << " VS Team " << team_02_name << endl << endl;
            team_02.push(Monster("Troll"));
            team_01.push(Monster("Orc"));
            printTeamRoster(team_01_name, team_01);
            printTeamRoster(team_02_name, team_02);
            playRound();
            
            // Round 4: Two orcs vs one troll.
            cout << "{ BATTLE FOUR }" << endl << "Team " << team_01_name << " VS Team " << team_02_name  << endl << endl;
            team_02.push(Monster("Troll"));
            team_01.push(Monster("Orc"));
            team_01.push(Monster("Orc"));
            printTeamRoster(team_01_name, team_01);
            printTeamRoster(team_02_name, team_02);
            playRound();
        
            // Round 5: One goblin vs one orc.
            cout << "{ BATTLE FIVE }" << endl << "Team " << team_01_name << " VS Team " << team_02_name << endl << endl;
            team_02.push(Monster("Orc"));
            team_01.push(Monster("Goblin"));
            printTeamRoster(team_01_name, team_01);
            printTeamRoster(team_02_name, team_02);
            playRound();

            // Round 6: Two goblins vs one orc.
            cout << "{ BATTLE SIX }" << endl << "Team " << team_01_name << " VS Team " << team_02_name << endl << endl;
            team_02.push(Monster("Orc"));
            team_01.push(Monster("Goblin"));
            team_01.push(Monster("Goblin"));
            printTeamRoster(team_01_name, team_01);
            printTeamRoster(team_02_name, team_02);
            playRound();
        }
    }

    if (play_random_battle) {
        // Round 7: 4 random monsters vs 4 random monsters.
        cout << "{ BATTLE SEVEN }" << endl << "Team " << team_01_name << " VS Team " << team_02_name << endl;
        team_01 = buildRandomTeam(team_01_name, team_01);
        team_02 = buildRandomTeam(team_02_name, team_02);
        playRound();
    } 

    cout << "Closing arena..." << endl << endl;
    cout << "==========================================" << endl;
    cout << "| Thank you for spectating Monster Arena |" << endl;
    cout << "==========================================" << endl;
    
    return 0;
}

/* =======================================================================================================================
Description
=======================================================================================================================
Create a C++ turn-based console text game in which two teams of monsters battle. Submisson must consist of one .cpp file.

Game Play
- Each team lines up single file facing the other.
- Only the lead monsters take action each turn.
- Each turn the lead monsters automatically attack each other and use any abilities.
- Checks for death occur at the end of the turn, after all other actions.
- When the lead monster dies, the next monster in line takes their place.
- The last team remaining is the winner.
- Text output shows each action monsters took.
  - All revelant numbers, such as damage and regeneration, must be output.
- Text output shows the composition of each team at the beginning of the battle, the beginning of each turn, and the end of a battle.
  - Each monster on the team should output their name and health.

Monsters
- There are three types of monsters: goblins, trolls, and orcs.
  - Goblins
    - Small and nimble, goblins can attack multiple times per turn and deal great damage, but are weak and have low health.
  - Trolls
    - Large with a strong attack and high health that regenerates.
  - Orcs
    - Armed with a spiked shield that both blocks and reflects damage, orcs have average health and a weak attack.

Monster Attributes
- All monster attributes are whole numbers in the range 0 - 100.

- All monsters have the following attributes.
  - Health
    When health reaches zero the monster dies.
  - Damage
    How much damage is dealt by each attack.

- Specific monsters have these attributes.
  - Goblin
    - Number of attacks
	  How many times each turn they attack.
  - Troll
    - Regeneration
	  A fixed amount of health that is regenerated every turn until they are at their starting health.
  - Orc
    - Damage blocked
	  A fixed amount by which to reduce damage from all attacks.
    - Damage reflected
	  A fixed amount of damage to be dealt to the attacker when hit.

Balancing
- All attributes must be balanced such that
  - one goblin defeats one troll, but loses to two trolls.
  - one troll defeats one orc, but loses to two orcs.
  - one orc defeats one goblin, but loses to two goblins.

Game Scenarios
- Your game must run the following 7 battles in order.
  - One goblin vs one troll.
  - One goblin vs two trolls.
  - One troll vs one orc.
  - One troll vs two orc.
  - One orc vs one goblin.
  - One orc vs two goblin.
  - 4 random monsters vs 4 random monsters.

Text Output
- Examples of of how the text output should look is shown below.
  - In this case the teams are named Red and Blue but you may name them as you choose.
  - Specific numbers have been replaced with question marks.
  - This example shows the first turn of a battle

=======================================================================================================================

Battle Starting

[ Red | Goblin(??)  ] ... [ Troll(??) | Blue ]

-----------------------------------------------------------------------------------------------------------------------
Turn 1

[ Red | Goblin(??)  ] ... [ Troll(??) | Blue ]

Red Goblin attacks Blue Troll for ? damage
Red Goblin attacks Blue Troll for ? damage
Red Goblin attacks Blue Troll for ? damage
Red Goblin attacks Blue Troll for ? damage
Blue Troll attacks Red Goblin for ? damage
Blue Troll regenerates ? health

  - This example shows the final turn of a battle

-----------------------------------------------------------------------------------------------------------------------
Turn ??

[ Red | Troll(??)  ] ... [ Orc(??) | Blue ]

Red Troll attacks Blue Orc for ? damage, dealing ? damage, and receiving ? reflected damage
Blue Orc attacks Red Troll for ? damage
Red Troll regenerates ? health
Blue Orc has died

Battle over. Red team wins!

[ Red | Troll(??)  ] ... [ | Blue ]


*/