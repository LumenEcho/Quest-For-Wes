/*
    Program: lab4.cpp
    Authors: Vincent Pestilli & Wesley Ni
    Date: 9-26-24
    Purpose: Rock paper scissors roguelike rpg

    Note: Because there is so much code, I'm going to comment every line that has a grading requirement on it. 
    Just control+f and search "requirement" and go through them. Enjoy!

*/

#include <cstdlib>
#include <iostream>
#include <cctype>
#include <string>
#include <iomanip>
#include <ctime>
#include <cmath>

using namespace std;

int main() {
//__________________________________________________
// Variable Declarations

    // Loop Bools
    bool rpsLoop = true;
    bool userInputInvalid = false;
    bool gameLoop = true;
    bool shopLoop = false;
    bool startGameLoop = true;
    bool rpsRepeatSanitize = false;
    bool towerLoop = true;
    

    // String variables
    string userMoveString = "";
    string enemyMoveString = "";
    string userMoveInputString = "";
    string userName = "";
    string lowerUserName = "";
    string shopInput = "";
    string userContinue = "";
    string enemyName = "";

    char userMoveInput = ' '; //Requirement
    
    //Player Stats
    int playerMaxHealth = 100;
    int playerCurrentHealth = playerMaxHealth;
    int playerDefense = 0;
    int playerAttack = 10;
    int startingLemonades = 0;
    int maxLemonades = 3;
    int royalGold = 0;
    int currentLemonades = 0;
    int startingPlayerAttack = playerAttack;

    float rockMultiplier = 1.0;
    float paperMultiplier = 1.0;
    float scissorsMultiplier = 1.0;
    float paperHealPercent = 0.05;

    //Enemy Stats
    int enemyHealth = 0;
    int enemyDefense = 0;
    int enemyAttack = 0;
    
    // Logistics
    int startGame = 0;
    int enemyMove = 0; 
    int currentFloor = 0;
    int enemyId = 0;
    int rockValue = 1;
    int damageToPlayer = 0;
    int damageToEnemy = 0;
    int highestFloor = 0;
    int lootRoll = 0;
    int pickupGold = 0;
    int attackPowerIncrease = 0;

    //CONSTANTS
    const int BASESHOPPRICE = 5;
    const float SHOPMULTIPLIER = 1.2;

    //Shop Variables   
    int rockUpgradeCost = BASESHOPPRICE;
    int paperUpgradeCost = BASESHOPPRICE;
    int scissorsUpgradeCost = BASESHOPPRICE;
    int defenseUpgradeCost = BASESHOPPRICE;
    int maximumLemonadeUpgradeCost = BASESHOPPRICE;
    int startingLemonadeUpgradeCost = BASESHOPPRICE;
    int maxHealthUpgradeCost = BASESHOPPRICE;
    int baseAttackUpgradeCost = BASESHOPPRICE;



    
    

//___________________________________________________________________________________________________________
// Title Screen
//If the text doesn't appear correctly, relaunch the program with your terminal in fullscreen
    
    //Requirement
    cout << R"(ooooooooooooo oooo                        .oooooo.                                         .       
8'   888   `8 `888                       d8P'  `Y8b                                      .o8       
     888       888 .oo.    .ooooo.      888      888    oooo  oooo   .ooooo.   .oooo.o .o888oo     
     888       888P"Y88b  d88' `88b     888      888    `888  `888  d88' `88b d88(  "8   888       
     888       888   888  888ooo888     888      888     888   888  888ooo888 `"Y88b.    888       
     888       888   888  888    .o     `88b    d88b     888   888  888    .o o.  )88b   888 .     
    o888o     o888o o888o `Y8bod8P'      `Y8bood8P'Ybd'  `V88V"V8P' `Y8bod8P' 8""888P'   "888"     
                                                                                                   
                                                                                                   
                                                                                                   
oooooooooooo                        oooooo   oooooo     oooo                                       
`888'     `8                         `888.    `888.     .8'                                        
 888          .ooooo.  oooo d8b       `888.   .8888.   .8'    .ooooo.   .oooo.o                    
 888oooo8    d88' `88b `888""8P        `888  .8'`888. .8'    d88' `88b d88(  "8                    
 888    "    888   888  888             `888.8'  `888.8'     888ooo888 `"Y88b.                     
 888         888   888  888              `888'    `888'      888    .o o.  )88b                    
o888o        `Y8bod8P' d888b              `8'      `8'       `Y8bod8P' 8""888P'                    
                                                                                                   
                                                                                                   
                                                                                                   )";

    cout << R"(
         .....
         WWWWW
        ((. .))    
       ))) - (((	    
     ((((`...')))       
      ))))\  /(((   	      
      /    \/    \
     / /\      /\ \
    / /  \    /  \ \
   @@@@  / \/ \  @@@@
   (v   /      \   v)  
       @@@@@@@@@@
      /          \
     /            \
    @@@@@@@@@@@@@@@@
   /                \
  /                  \
 @@@@@@@@@@@@@@@@@@@@@@
 /                    \
@@@@@@@@@@@@@@@@@@@@@@@@      
         v  v)";

    cout << "\n \n \n";
    cout << "Dedicated to our TA, Wes\n\n\n";

    while (startGameLoop == true) { //Requirement
        // Select whether to start the game, get a tutorial, or wave hello to Princess Wes
        cout << "Input 1 to start the game, 2 to get a tutorial, or 3 to wave hello to Wes in the tower\n";
        cin >> startGame; //Requirement
        //The PDF said that I can assume that the right data type is input above
        cin.ignore();
        //Check to see if the user's input is between 1 and 3
        if (startGame >= 1 && startGame <= 3) { //Requirement
            if (startGame == 2) {
                //Tutorial
                cout << "\n\n-----------------------------------------------------------------------------------------------";
                cout << "\n\n Welcome to THE QUEST FOR WES!\n\n";
                cout << "This game is a rock-paper-scissors roguelike where you, the player, must ascend up 100 floors of Princess Wes' tower to rescue him.\n";
                cout << "Through your journey, you will encounter many enemies, which you will have to defeat in a deadly game of rock-paper scissors(rps).\n\n";
                
                cout << "\tRPS MECHANICS:\n\n";
                cout << "When in a battle in the tower, you are in a game of rps with rpg mechanics. You and your opponent both have health, attack, and defense stats.\n\n";
                cout << "When in a game of rps and your choice of rock, paper, or scissors beats your opponent, this is known as advantage. When you and your opponent tie, this is known as neutral. When your opponent beats you at rps, this is known as disadvantage.\n\n";
                cout << "You and your enemy both damage each other regardless of who wins an individual round of rps. How much of an effect you each have on the other, however, changes based on who wins.\n\n";
                cout << "Rock, paper, and scissors all have reduced damage to your opponent in disadvantage. Your opponent also deals increased damage to you while you are in disadvantage.\n\n";
                cout << "When in advantage, your attack gains a bonus effect. Rock makes you only take 1 damage that turn. Paper makes you heal back part of your health(Base is 5 percent). Scissors deals a critical hit for double your normal damage.\n\n";
                cout << "How much damage you deal scales based on whether you are in disadvantage, neutral, or advantage.\n\n";
                cout << "Rock is built around defense. It deals the least damage overall, but makes you take only a maximum of 1 damage from the enemy while you are in advantage.\n\n";
                cout << "Paper is built around healing and survivability. It deals less damage than scissors, but heals you some on advantage.\n\n";
                cout << "Scissors is built around damage and is high risk, high reward. On advantage, you deal a critical hit for double your normal damage, but on disadvantage, you deal very little damage AND take increased damage from your opponent.\n\n";
                cout << "You can also heal during RPS. This consumes a lemonade. Each heal restores a third of your maximum health. Lemonades can be acquired from the Anarchy Van shop and from random pickups during a tower run.\n\n";
                cout << "Keep in mind, whatever action you choose to take always goes first. If you slay an enemy with your attack, that enemy will not deal any damage to you. If you heal, your healing will be applied before your opponent strikes you.\n\n";
                
                cout << "\tPROGRESSION THROUGH THE TOWER:\n\n";
                cout << "Princess Wes is on floor 100. It is your goal to reach that floor. The enemy there will be stronger than most. Be careful.\n\n";
                cout << "Every floor of the tower, the strength of your opponent will scale up. Eventually, unless you get incredibly lucky, you will be outscaled and defeated unless you are sufficiently strong.\n\n";
                cout << "Each floor, there is a chance you will acquire 1 of 3 pieces of loot:\n";
                cout << "1. A lemonade. This is how you get lemonades during your tower run.\n";
                cout << "2. Some Royal Gold. Every floor, you will get Royal Gold equal to the floor you just beat guaranteed. You also have a chance to gain up to 20 bonus gold each floor. Royal Gold is used in the Anarchy Van shop. More details on that later.\n";
                cout << "3. A new sword. You start with a base attack stat that can't be changed outside of your tower run. The only way to increase it is to get this piece of loot. It will increase your attack a random amount that scales based on the floor you found your sword on. This attack stat increases the damage of ALL your attacks for the current run.\n\n";
                
                cout << "\tTHE ANARCHY VAN:\n\n";
                cout << "There is a strange hippie van ran by an odd man named Jimmy outside Wes' tower. He offers you PERMANENT upgrades in exchange for Royal Gold.\n\n";
                cout << "The price of upgrades starts at 5 Royal Gold, and increases as you buy more of an upgrade. You can buy multipliers for your rock, paper, and scissors attacks, increased defense, and more.\n\n";
                cout << "That should be everything you need to know to get started. Good luck and have fun!\n\n\n";

            }
            else if (startGame == 1) {
                cout << "The game begins!";
                cout << "\n\n-----------------------------------------------------------------------------------------------\n\n";
                startGameLoop = false;
            }
            else if (startGame == 3) {
                cout << "You wave hello to Wes as he glares at you from his tower\n\n";
            }
        }
        else {
                cout << "Invalid input. Please try again!(Input a number between 1 and 3)\n\n";
            }
        
    }
    
//___________________________________________________________________________________________________________
// Start of Game
    cout << "\n";
    
    // Intro to the game
    cout << "Hello brave adventurer. Welcome to: \n\nTHE QUEST FOR WES\n\nPrincess Wes has been captured and locked away in a tall tower. You have to rescue him(her?)";
    
    // Ask for player name
    cout << "\n\nWhat's your name, brave adventurer?\n";
    getline(cin, userName);

    //Make another variable that is the username all lowercase for comparison
    lowerUserName = userName;
    for (int i = 0; i < userName.length(); i++ ) { // Requirement
        lowerUserName[i] = tolower(userName[i]); //Requirement
    }

    // if the user is wes... make him aware of his royal status...
    if (lowerUserName == "wes") {
        userName.append(" the princess"); // Requirement
        cout << "Oh, hello " << userName << ", I thought you were still in the tower.\n";
    }
    else {
        cout << "Welcome to the adventure, " << userName << "!\n";
    }

    cout << "\nYou enter into the tower!\n";

    //Loop that contains all game logic
    while (gameLoop == true) {
        //Loop for progression through Wes' Tower
        while (towerLoop == true) {
            //Increment the currentFloor variable for the tower as the user progresses
            currentFloor++;
            rpsLoop = true;
            cout << "\n\n\n-----------------------------------------------------------------------------------------------------------\n\n\n";
            if (currentFloor == 100) {
                cout << "This is it. This is the final floor. You just have to beat this one, and then Princess Wes will be free! Good luck, " << userName << "!\n\n";
            }
            //enemyHealth = floor((500 *((atan((currentFloor/10.0) - 5)) * (180.0/3.14)))+697);
            //enemyHealth = (500 * (atan((currentFloor/10) - 5))) + 697;
            enemyHealth = ((500.0 * (atan((currentFloor/10.0) - 5))) + 697); //It took an unnecessarily long amount of time to get this to work >:/
            enemyDefense = floor(((.1 * pow(currentFloor, 2))/2));
            enemyAttack = floor(((.1 * pow(currentFloor, 2))/2) + 10);
            cout << userName << " has progressed to Floor " << currentFloor << "!\n\n";
            //Generate an enemy name
            enemyId = rand() % 20 + 1; //Requirement
            //I'm not allowed to use arrays, so we're making random enemy types the long way
            switch (enemyId) {
                case 1:
                    enemyName = "Slime";
                    break;
                case 2:
                    enemyName = "Goblin";
                    break;
                case 3:
                    enemyName = "Dwarf";
                    break;
                case 4:
                    enemyName = "Mimic";
                    break;
                case 5:
                    enemyName = "Chimera";
                    break;
                case 6:
                    enemyName = "Zombie";
                    break;
                case 7:
                    enemyName = "Rat";
                    break;
                case 8:
                    enemyName = "Buff Man";
                    break;
                case 9:
                    enemyName = "Royal Knight";
                    break;
                case 10:
                    enemyName = "Dark Elf";
                    break;
                case 11:
                    enemyName = "Copper Golem";
                    break;
                case 12:
                    enemyName = "Robot";
                    break;
                case 13:
                    enemyName = "Bat";
                    break;
                case 14:
                    enemyName = "Spider";
                    break;
                case 15:
                    enemyName = "Baby Dragon";
                    break;
                case 16:
                    enemyName = "Vampire";
                    break;
                case 17:
                    enemyName = "Strange Egg";
                    break;
                case 18:
                    enemyName = "Ghost";
                    break;
                case 19:
                    enemyName = "Dire Wolf";
                    break;
                case 20:
                    enemyName = "Floating Eye";
                    break;
            }

            cout << userName << " encounters a " << enemyName << "!\n\n";
            //Roguelike logic
            while (rpsLoop == true) {
                //resets rock buff so that player goes back to receiving normal damage
                rockValue = 1;

                // Enemy move randomization
                srand(time(0));
                enemyMove = rand() % 3 + 1;
                //Determine and assign enemyMoveString variable based on randomized enemy choice
                switch (enemyMove) {
                    case 1:
                        enemyMoveString = "Rock";
                        break;
                    case 2: 
                        enemyMoveString = "Paper";
                        break;
                    case 3:
                        enemyMoveString = "Scissors";
                        break;
                    default:
                        cout << "Something broke with the enemy ai\n";
                }
                
            //____________________________________________________________________    
            // User input logic        
                do { //Requirement

                    userInputInvalid = false; // reset to default
                    cout << "-----------------------------------------------------------------------------------------------------------" << "\n| " << userName << " | Health: " << playerCurrentHealth << " / " << playerMaxHealth << " | Attack: " << playerAttack << " | Defense: " << playerDefense << " | Lemonades: " << currentLemonades << " / " << maxLemonades << " | Highest Floor: " << highestFloor << " | " << endl;
                    cout << "-----------------------------------------------------------------------------------------------------------" << "\n| " << enemyName << " | Health: " << enemyHealth << " | Defense: " << enemyDefense << " | " << endl;
                    cout << "-----------------------------------------------------------------------------------------------------------" << endl;
                    //Prompt user for an input for rock, paper, or scissors
                    cout << "Your move (r for rock, p for paper, s for scissors, or l to heal with lemonade)\n>: "; // replace prompt sometime
                    getline(cin, userMoveInputString);
                    cout << "\n";
                    //Sanitize user input and assign userMoveString variable to the correct string for the user's choice
                    if (userMoveInputString.length() == 1) {
                        userMoveInput = userMoveInputString[0];
                    // Display ascii for user move
                        switch (tolower(userMoveInput)) {
                            case 'r':
                                cout << "You've selected Rock!\n";
                                cout << R"(    _______
---'   ____)
      (_____)
      (_____)
      (____)
---.__(___))";
                                cout << endl;
                                userMoveString = "Rock";
                                break;
                            case 'p':
                                cout << "You've selected Paper!\n";
                                cout << R"(     _______
---'    ____)____
           ______)
          _______)
         _______)
---.__________))";
                                cout << endl;
                                userMoveString = "Paper";
                                break;
                            case 's':
                                cout << "You've selected Scissors!\n";
                                cout << R"(    _______
---'   ____)____
          ______)
       __________)
      (____)
---.__(___))";
                                cout << endl;
                                userMoveString = "Scissors";
                                break;
                            case 'l':
                                if (currentLemonades > 0 && playerCurrentHealth < playerMaxHealth) {
                                    userMoveString = "Lemonade";
                                    cout << "You've selected to drink a lemonade!\n";
                                }
                                else {
                                    cout << "You don't have any lemonades currently or are at max health...\nPlease give another input\n\n";
                                    userInputInvalid = true;
                                }
                                break;
                            default:
                                cout << "Please input a valid input(r for rock, p for paper, or s for scissors)\n";
                                userInputInvalid = true; // loop if input bad
                        }
                    }
                    else {
                        cout << "Invalid input. Please enter just ONE character of r, p, or s\n\n";
                        userInputInvalid = true;
                    }
                    
                    } while (userInputInvalid);
            
                

                cout << "The " << enemyName << " selected " << enemyMoveString << "!\n";

                //Display Ascii for enemy move
                if (enemyMoveString == "Rock") {
                    cout << R"(    _______
---'   ____)
      (_____)
      (_____)
      (____)
---.__(___))";
                  cout << endl;
                }
                else if (enemyMoveString == "Paper") {
                    cout << R"(     _______
---'    ____)____
           ______)
          _______)
         _______)
---.__________))";
                    cout << endl;
                }
                else if (enemyMoveString == "Scissors") {
                    cout << R"(    _______
---'   ____)____
          ______)
       __________)
      (____)
---.__(___))";
                    cout << endl;
                }
                    

                // Logic for outcome of the rock paper scissors game
                //Damage to Enemy Formula is (playerAttack * (stateMultiplier) - enemyDefense) * correspondingMultiplier
                //Damage to Player formula is (enemyAttack * genericStateMultiplier) - playerDefense * rockValue
                // User chose Rock
                if (userMoveString == "Rock") {
                    if (enemyMoveString == "Rock") {
                        cout << "Rock vs Rock. You tied!\n";
                        damageToEnemy = ((playerAttack * .75) - enemyDefense) * rockMultiplier;
                        damageToPlayer = ((enemyAttack * 1) - playerDefense) * rockValue;
                    }
                    else if (enemyMoveString == "Paper") {
                        cout << "Rock vs Paper. Your opponent wins!\n";
                        damageToEnemy = ((playerAttack * .3) - enemyDefense) * rockMultiplier;
                        damageToPlayer = ((enemyAttack * 1.5) - playerDefense) * rockValue;
                    }
                    else if (enemyMoveString == "Scissors") {
                        cout << "Rock vs Scissors. You win!\n";
                        rockValue = 0; //The enemy's attack does no damage to the player when the player gets advantage while using rock
                        damageToEnemy = ((playerAttack * 1) - enemyDefense) * rockMultiplier;
                        damageToPlayer = ((enemyAttack * .5) - playerDefense) * rockValue;
                        cout << "The " << enemyName << " deals reduced damage to you!\n\n";
                    }
                }

                // User chose Paper
                else if (userMoveString == "Paper") {
                    if (enemyMoveString == "Rock") {
                        cout << "Paper vs Rock. You win!\n";
                        damageToEnemy = ((playerAttack * 1.5) - enemyDefense) * paperMultiplier;
                        playerCurrentHealth += (round(paperHealPercent * playerMaxHealth));
                        if (playerCurrentHealth > playerMaxHealth) {
                            playerCurrentHealth = playerMaxHealth;
                        }
                        cout << fixed << setprecision(0) << "You heal back " << (round(paperHealPercent * playerMaxHealth)) << " health!\n\n";
                        damageToPlayer = ((enemyAttack * .5) - playerDefense) * rockValue;
                    }
                    else if (enemyMoveString == "Paper") {
                        cout << "Paper vs Paper. You tied!\n";
                        damageToEnemy = ((playerAttack * 1) - enemyDefense) * paperMultiplier;
                        damageToPlayer = ((enemyAttack * 1) - playerDefense) * rockValue;
                    }
                    else if (enemyMoveString == "Scissors") {
                        cout << "Paper vs Scissors. You lose!\n";
                        damageToEnemy = ((playerAttack * .5) - enemyDefense) * paperMultiplier;
                        damageToPlayer = ((enemyAttack * 1.5) - playerDefense) * rockValue;
                    }
                }

                // User chose scissors
                else if (userMoveString == "Scissors") {
                    if (enemyMoveString == "Rock") {
                        cout << "Scissors vs Rock. You lose!\n";
                        damageToEnemy = ((playerAttack * .5) - enemyDefense) * scissorsMultiplier;
                        damageToPlayer = ((enemyAttack * 2) - playerDefense) * rockValue;
                        cout << "The " << enemyName << " strikes a critical blow onto " << userName << "!\n\n";
                    }
                    else if (enemyMoveString == "Paper") {
                        cout << "Scissors vs Paper. You win!\n";
                        damageToEnemy = ((playerAttack * 2) - enemyDefense) * scissorsMultiplier;
                        cout << "You strike a critical blow on the " << enemyName << "!\n\n";
                        damageToPlayer = ((enemyAttack * .5) - playerDefense) * rockValue;
                    }
                    else if (enemyMoveString == "Scissors") {
                        cout << "Scissors vs Scissors. You tied!\n";
                        damageToEnemy = ((playerAttack * 1.25) - enemyDefense) * scissorsMultiplier;
                        damageToPlayer = ((enemyAttack * 1) - playerDefense) * rockValue;
                    }
                }
                // User chose lemonade
                else if (userMoveString == "Lemonade") {
                    playerCurrentHealth += round(playerMaxHealth / 3);
                    if (playerCurrentHealth > playerMaxHealth) {
                        playerCurrentHealth = playerMaxHealth;
                        cout << "You heal back up to max health!\n";
                    }
                    else {
                        cout << "You heal " << round(playerMaxHealth / 3) << " health!\n";
                    }
                    currentLemonades -= 1;
                    cout << "You have " << currentLemonades << " lemonades remaining!\n";
                    damageToPlayer = ((enemyAttack * 1) - playerDefense) * rockValue;
                }
                
                //Make sure that the damage values are rounded down to integers
                damageToEnemy = round(damageToEnemy);
                damageToPlayer = round(damageToPlayer);

                //Set damage floor
                if (damageToEnemy <= 0 && userMoveString != "Lemonade") {
                    damageToEnemy = 1;
                }

                if (damageToPlayer <= 0) {
                    damageToPlayer = 1;
                }

                //Player's damage to enemy if the player didn't choose to heal
                if (userMoveString != "Lemonade") {
                    cout << userName << " deals " << damageToEnemy << " damage to the " << enemyName << "!\n\n";
                    enemyHealth -= damageToEnemy;
                }
                //Check to see if enemy is defeated. If so, give Royal Gold to the player
                if (enemyHealth <= 0) {
                    cout << "\n";
                    cout << userName << " has felled the " << enemyName << " in a deadly game of rock, paper, scissors!\n\n";
                    cout << R"(                                                              
,--.   ,--.,--. ,-----.,--------. ,-----. ,------.,--.   ,--. 
 \  `.'  / |  |'  .--./'--.  .--''  .-.  '|  .--. '\  `.'  /  
  \     /  |  ||  |       |  |   |  | |  ||  '--'.' '.    /   
   \   /   |  |'  '--'\   |  |   '  '-'  '|  |\  \    |  |    
    `-'    `--' `-----'   `--'    `-----' `--' '--'   `--'    
                                                              )";
                    cout << endl;


                    // Gold calculation after winning a fight
                    cout << userName << " receives " << currentFloor << " Royal Gold\n\n";
                    royalGold += currentFloor;
                    cout << userName << " now has " << royalGold << " Royal Gold\n\n";
                    rpsLoop = false;

                    //Check to see if player gets any loot
                    lootRoll = rand() % 10 + 1;
                    switch (lootRoll) {
                        case 1:
                            cout << "You find a sketchy bottle of lemonade. It could prove useful\n\n";
                            if (currentLemonades < maxLemonades) {
                                currentLemonades += 1;
                                cout << "You obtain a lemonade!\n\n";
                            }
                            else {
                                cout << "You want to take the lemonade, but have no more room in your lemonade pocket :(\n\n";
                            }
                            break;
                        case 2:
                            cout << "You find a few pieces of gold on the ground. How nice!\n\n";
                            pickupGold = (rand() % 20 + 1);
                            cout << "You obtain " << pickupGold << " pieces of Royal Gold!\n\n";
                            royalGold += pickupGold;
                            break;
                        case 3:
                        //Roll over into case 4. Increases probability of getting a weapon
                        case 4: 
                            //Increase playerAttack stat based on a random number
                            cout << "You find a sword on the ground. It looks stronger than your current one\n";
                            attackPowerIncrease = rand() % (currentFloor) + 1;
                            cout << "As you pick up your sword, you feel your strength increase (+" << attackPowerIncrease << " attack power)!\n\n";
                            playerAttack += attackPowerIncrease;
                            break;
                        default:
                            cout << "You find nothing interesting on this floor. How sad :(\n\n";
                    }
                }
                else {
                    //Enemy's damage to player
                    cout << "The " << enemyName << " deals " << damageToPlayer << " damage to " << userName << "!\n\n";
                    playerCurrentHealth -= damageToPlayer;
                    //Check to see if player has run out of health
                    if (playerCurrentHealth <= 0) {
                        cout << "\n\n\n";
                        cout << R"(                     ___ _          _ 
/\_/\___  _   _     /   (_) ___  __| |
\_ _/ _ \| | | |   / /\ / |/ _ \/ _` |
 / \ (_) | |_| |  / /_//| |  __/ (_| |
 \_/\___/ \__,_| /___,' |_|\___|\__,_|
                                      )" << endl;
                                      cout << "On floor | " << currentFloor << " | " << endl;
                                                                 
                        cout << "The " << enemyName << " has felled " << userName << ". Better luck next time!\n\n";
                        
                        // Update highest floor
                        if (currentFloor-1 > highestFloor) {
                            highestFloor = currentFloor-1;
                        }
                        towerLoop = false;
                        rpsLoop = false;
                        shopLoop = true;
                }
                }

                

            }
            // Win condition check
            if (currentFloor == 100 && playerCurrentHealth > 0) {
                cout << "\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n";
                cout << "You have climbed 100 floors and freed Princess Wes!\n\n";
                cout << "CONGRATULATIONS!!!!!!\n\nYOU WIN!!";
                gameLoop = false;
                towerLoop = false;
                rpsLoop = false;
            }
        }
        //Roguelike Shop Logic
        while (shopLoop == true) {
            //Shop menu
                cout << "\n----------------------------------------------------------------------------------------------------\n";
                cout << "\n\nWelcome to Jimmy's Anarchy Van! We have everything you need to progress through Wes' Tower\n";
                cout << userName << " has " << royalGold << " pieces of Royal Gold to spend\n\n";
                cout << "Input the number of the upgrade you want\n";
                cout << "1. Upgrade Gloves(Rock) - " << rockUpgradeCost << " Royal Gold\n";
                cout << "2. Upgrade Papercut-tana(paper) - " << paperUpgradeCost << " Royal Gold\n";
                cout << "3. Upgrade Scissor-jitsu(scissors) - " << scissorsUpgradeCost << " Royal Gold\n";
                cout << "4. Upgrade Defense - " << defenseUpgradeCost << " Royal Gold\n";
                cout << "5. Increase maximum lemonades - " << maximumLemonadeUpgradeCost << " Royal Gold\n";
                cout << "6. Increase starting lemonades - " << startingLemonadeUpgradeCost << " Royal Gold\n";
                cout << "7. Increase maximum health - " << maxHealthUpgradeCost << " Royal Gold\n";
                cout << "8. Increase base attack - " << baseAttackUpgradeCost << " Royal Gold\n";
                cout << "9. Ascend the tower\n\n";
                //Take in menu input, sanitize the input, and give the appropriate response
                getline(cin, shopInput);
                if (shopInput.length() == 1) {
                    cout << "\n----------------------------------------------------------------------------------------------------\n";
                    //Check player's input for shop. If player is able to buy the chosen upgrade, upgrade is applied and price is paid
                    switch(shopInput[0]) {
                        case '1': 
                            if (royalGold >= rockUpgradeCost) {
                                royalGold -= rockUpgradeCost;
                                rockMultiplier += .1;
                                cout << fixed << setprecision(1) << "You upgraded your rock attack multiplier by 10%. Your rock attack multiplier is now " << rockMultiplier << "!\n";
                                rockUpgradeCost = round((rockUpgradeCost * SHOPMULTIPLIER) + 1); 
                            }
                            else {
                                cout << "You don't have enough Royal Gold to get this upgrade. Adventure in the tower to get more\n";
                            }
                            break;
                        case '2':
                            if (royalGold >= paperUpgradeCost) {
                                royalGold -= paperUpgradeCost;
                                paperMultiplier += .1;
                                paperHealPercent += .01;
                                cout << fixed << setprecision(1) << "You upgraded your paper attack multiplier by 10%. Your paper attack multiplier is now " << paperMultiplier << "!\n";
                                cout << fixed << setprecision(2) << "Using paper also now heals you by " << (paperHealPercent * 100) << "% while used in advantage\n";
                                paperUpgradeCost = round((paperUpgradeCost * SHOPMULTIPLIER) + 1);
                            }
                            else {
                                cout << "You don't have enough Royal Gold to get this upgrade. Adventure in the tower to get more\n";
                            }
                            break;
                        case '3': 
                            if (royalGold >= scissorsUpgradeCost) {
                                royalGold -= scissorsUpgradeCost;
                                scissorsMultiplier += .1;
                                cout << fixed << setprecision(1) << "You upgraded your scissors attack multiplier by 10%. Your scissors attack multiplier is now " << scissorsMultiplier << "!\n";
                                scissorsUpgradeCost = round((scissorsUpgradeCost * SHOPMULTIPLIER) + 1);
                            }
                            else {
                                cout << "You don't have enough Royal Gold to get this upgrade. Adventure in the tower to get more\n";
                            }
                            break;
                        case '4':
                            if (royalGold >= defenseUpgradeCost) {
                                royalGold -= defenseUpgradeCost;
                                playerDefense += 5;
                                cout << "You upgraded your defense by 5. Your defense is now " << playerDefense << "!\n";
                                defenseUpgradeCost = round((defenseUpgradeCost * SHOPMULTIPLIER) + 1);
                            } 
                            else {
                                cout << "You don't have enough Royal Gold to get this upgrade. Adventure in the tower to get more\n";
                            }
                            break;
                        case '5': 
                            if (royalGold >= maximumLemonadeUpgradeCost) {
                                royalGold -= maximumLemonadeUpgradeCost;
                                maxLemonades += 1; 
                                cout << "You upgraded your maximum amount of held lemonades by 1. You can now hold up to " << maxLemonades << " lemonades!\n";
                                maximumLemonadeUpgradeCost = round((maximumLemonadeUpgradeCost * SHOPMULTIPLIER) + 3);
                            }
                            else {
                                cout << "You don't have enough Royal Gold to get this upgrade. Adventure in the tower to get more\n";
                            }
                            break;
                        case '6':
                            if (royalGold >= startingLemonadeUpgradeCost) {
                                if (startingLemonades + 1 <= maxLemonades) {
                                    royalGold -= startingLemonadeUpgradeCost;
                                    startingLemonades += 1;
                                    cout << "You upgraded how many lemonades you start with. You now start with " << startingLemonades << " lemonade(s)!\n";
                                    startingLemonadeUpgradeCost = round((startingLemonadeUpgradeCost * SHOPMULTIPLIER) + 5);
                                }
                                else {
                                    cout << "You can't upgrade this right now. Your starting lemonades will be greater than your maximum lemonades.\n";
                                }
                            }
                            else {
                                cout << "You don't have enough Royal Gold to get this upgrade. Adventure in the tower to get more\n";
                            }
                            break;
                        case '7':
                            if (royalGold >= maxHealthUpgradeCost) {
                                royalGold -= maxHealthUpgradeCost;
                                playerMaxHealth += 10;
                                cout << "You upgraded your maximum health by 10. Your health is now " << playerMaxHealth << "!\n";
                                maxHealthUpgradeCost = round((maxHealthUpgradeCost * SHOPMULTIPLIER) + 1);
                            }
                            else {
                                cout << "You don't have enough Royal Gold to get this upgrade. Adventure in the tower to get more\n";
                            }
                            break;
                        case '8':
                            if (royalGold >= baseAttackUpgradeCost) {
                                royalGold -= baseAttackUpgradeCost;
                                startingPlayerAttack += 3;
                                cout << "You upgraded your starting attack by 3!";
                                baseAttackUpgradeCost = round((baseAttackUpgradeCost * SHOPMULTIPLIER) + 1);
                            }
                            else {
                                cout << "You don't have enough Royal Gold to get this upgrade. Adventure in the tower to get more\n";
                            }
                            break;
                        case '9':
                            towerLoop = true;
                            rpsLoop = true;
                            shopLoop = false;
                            currentFloor = 0;
                            break;
                        default:
                            cout << "Invalid input\n\n";
                    }
                }
                else {
                    cout << "Please enter a valid input between 1 and 8\n\n";
                }
                //Make sure player's adjusting health value starts at its maximum value
                playerCurrentHealth = playerMaxHealth;
                //Make sure the player starts with the correct amount of lemonades
                currentLemonades = startingLemonades;
                //Reset player attack stat after tower run
                playerAttack = startingPlayerAttack;
            }

    }
    //signify end
    cout << "\n\n********************************************************\n\n"; 
    return 0;
}