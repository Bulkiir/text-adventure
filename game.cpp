#include <iostream>
#include <vector>
#include <random>
#include <string>
using namespace std;


// Costant for health generator after fight
const int MAX_HEALTH_INCREASE=45;
const int MIN_HEALTH_INCREASE=15;


enum RoomType{
    PATH,
    COMBAT_ROOM,
    TREASURE_ROOM,
    WINNING_ROOM
};

//Initial power wielded by the sword
//const int SWORD_DAMAGE = 5;

struct Enhancement {
    string name;
    int bonusDamage;
};

struct Room{
    string name;
    string description;
    string creature;
    int row;
    int col;
    RoomType type;
    Enhancement reward;//A struct of enhancements in a struct of room
    string joke;
    string punchline;
    int creatureHealth;
    bool isComplete;
    
};

struct Player{
    int playerHealth =100;
    int swordDamage= 5;
    vector<Enhancement> inventory;
};

// Filling objects of the structs,creating map and putting them in a vector of structs.
vector<Room> makeRooms() {
    return {
        {
            .name = "a Ship wreck.",
            .description = "You are standing in the middle of a small shipwreck.\n"
                            "You don't recognize the area, but feel you must have been a passenger on this ship.\n"
                            "Can you find your way to safety?",
            .row = 0,
            .col = 0,
            .type = PATH,
            .reward = "Rusty Sword",
            
            // ...
        },

        {
            .name = "a clearing with a stream.",
            .description = "A goblin stands beside the stream having just put down their fishing rod.",
            .creature = "Goblin named Pizza.",
            .row = 0,
            .col = 1,
            .type = COMBAT_ROOM,
            .reward = {" Valerian Sword", 20},
            .joke = "What did one swan say to the other?",
            .punchline = "I don't now! I don't speak swan!",
            .creatureHealth=70,
            .isComplete = false,
        },

        {
            .name = "a cave.",
            .description = "There seems to be a chest hidden under some leaves.",
            .row = 0,
            .col = 2,
            .type = TREASURE_ROOM,
            .reward = {"Glowing Sword", 10},
            .isComplete = false,
        },

        {
            .name = "path leading up the mountain",
            .description = "You enter path leading up the mountain.",
            .row = -1,
            .col = 2,
            .type = PATH,
            .isComplete = false,
        },

        {
            .name = "the shore of the lake",
            .description = "Floating on the lake is a small locked box.",
            .row = -2,
            .col = 2,
            .type = TREASURE_ROOM,
            .reward = {"Light Saber", -5},
            .isComplete = false,
        },

        {
            .name = "You enter a meadow near the top of the mountain",
            .description = "A cute little dragon is flying in circles around a very large flower.",
            .creature = "Dragon named Flappy",
            .row = -1,
            .col = 3,
            .type = COMBAT_ROOM,
            .reward = {"Fiery Sword", 15},
            .joke = "What did one swan say to the other?",
            .punchline = "I don't now! I don't speak swan!",
            .creatureHealth= 200,
            .isComplete = false,
        },

        {
            .name = "dense part of the forest with a small cabin.",
            .description = "You enter the cabin and hear a creaking sound under the bed.",
            .creature ="Dust bunny of death",
            .row = -1,
            .col = 0,
            .type = COMBAT_ROOM,
            .reward = {"Powerful spell", 25},
            .joke = "What did one swan say to the other?",
            .punchline = "I don't now! I don't speak swan!",
            .creatureHealth = 150,
            .isComplete = false,
        },

        {
            .name = "Chocolate Shop",
            .description = "This is it! This is the best place in the world!",
            .row = -2,
            .col = 0,
            .type = WINNING_ROOM,
            .isComplete = false,
        }
    };
}
// Display name,Description and creature of the room.
void displayRooms(Room& room, Player& player){
    cout << "\nYou enter " << room.name << ".\n";
    cout << room.description << "\n";
    if(!room.creature.empty()){
        cout << "You see the " << room.creature << ".\n";
    }else{
        cout<<"You see Nobody in the Area\n";
    }
    cout<< "In your hand you hold a sword ("<< player.swordDamage << " damage)"<<endl;
}

// Choice of direction
char getPlayerChoice() {
    char choice;

    while (true) {
        // Display available options
        cout << "\nWhere do you want to go Next?\n";
        cout << "(R)ight, (L)eft, (U)p, (D)own\n> ";

        // Get user input
        cin >> choice;
        choice=  toupper(choice);

        // Check if the input matches any valid option
        if (choice == 'R' || choice == 'L' || choice == 'U' || choice == 'D') {
            return choice;
        }

        // Invalid input, prompt again
        cout << "Invalid choice, try again.\n";
    }
}
// According to player choice arithmetic is performed for new coordinates.
// Vector room history was an idea from AI.
Room* navigateRooms(Room* currentRoom, const vector<Room>& rooms,  char direction,vector<Room*>& roomHistory) {

    int newRow = (*currentRoom).row;
    int newCol = (*currentRoom).col;

    if (direction == 'R') {
        newCol += 1;
    } else if (direction == 'L') {
        newCol -= 1;
    } else if (direction == 'D') {
        newRow -= 1;
    } else if (direction == 'U') {
        newRow += 1;
    } else {
        cout << "Invalid direction.\n";
        return currentRoom;
    }


    // Find and return the room at the new coordinates
    for (auto& room : rooms) {
        if (room.row == newRow && room.col == newCol) {
            roomHistory.push_back(currentRoom);  // Save the current room before moving
            return const_cast<Room*>(&room);
        }
    }

    cout << "You can't go that way.\n";
    return currentRoom;
}

// This generates a damage between the bounds.(min<= x <= max)
int randomPowerPerAttack(int minPower, int maxPower)
{
    return rand()%(maxPower-minPower+1)+minPower;
}

// This generates a health increase between the bounds.(MIN_HEALTH_INCREASE<= x <= MAX_HEALTH_INCREASE)
int randomHealthGenerator()
{
    return rand()%(MAX_HEALTH_INCREASE-MIN_HEALTH_INCREASE+1)+MIN_HEALTH_INCREASE;
}

void combatRoom(Room& room, Player& player, vector<Room*>& roomHistory, Room*& currentRoom)
{
    if (room.isComplete) {
        cout << "You already defeated the " << room.creature << " here.\n";
        return;
    }
    
    int currentDamage= player.swordDamage +5;
    int currentCreatureDamage = 16;
    char choice=tolower(choice);

    cout<< "The creature "<<room.creature<<" tells you the joke: "<< room.joke<<endl;
    
    cout<< "What do you do? "<< endl;
    cout<< "(A)sk for the answer, (I)nsult them, ";
    cin>> choice;
    
    if(choice== 'a'){
        cout<< "They tell you the punchline: "<<room.punchline<<endl;
        cout<< "You both laugh together!"<<endl;
    }else if(choice=='i'){
        cout<<"The "<<room.creature<< " gets angry and starts attacking you"<< endl;
        cout << "You enter combat with "<<room.creature << endl;
        while(player.playerHealth>0 && room.creatureHealth>0){
            cout<<"You have "<<player.playerHealth<<" health"<<endl;
            cout <<"The monster have "<<room.creatureHealth<< " health"<<endl;

            cout<<"What do you do?"<< endl;
            cout<<"(A)ttack, (R)un, ";
            cin >> choice;
            if(choice== 'a'){
                int playerDamage = randomPowerPerAttack(player.swordDamage,currentDamage);
                cout<<"You attack the "<< room.creature <<endl;
                cout<<"You deal "<< playerDamage <<" damage."<< endl;
                room.creatureHealth-=playerDamage;
                if(room.creatureHealth>0){

                    int creatureDamage = randomPowerPerAttack(3, currentCreatureDamage);

                    cout << "The "<< room.creature<<" attack you"<<endl;
                    cout << "They smiled with a cute grin dealing "<<creatureDamage<< " damage!\n";
                    player.playerHealth-=creatureDamage;
                }else if(room.creatureHealth<=0){
                    cout << "You defeated the " << room.creature << "!\n";
                    player.swordDamage += room.reward.bonusDamage;
                    player.inventory.push_back(room.reward);
                    cout << "You collected an enhancement: " << room.reward.name << "!\n";
                    cout << "It gives your sword " << room.reward.bonusDamage<<" Power "<<endl;
                    //Getting the player to fight all creatures seemed tought without this.
                    player.playerHealth+= randomHealthGenerator();
                    cout<<"You get a Health boost and your current health is: "<<player.playerHealth<<endl;
                    room.isComplete = true;
                    break;
                }


                if(player.playerHealth<=0){
                    cout << "You have been defeated! Game over.\n"; 
                    exit(0);
                }
            // This is where we faced the most problems. AI helped generate this part of the code.
            } else if (choice == 'r') {
                if (!roomHistory.empty()) {
                    currentRoom = roomHistory.back();  // Go to the previous room
                    roomHistory.pop_back();
                    cout << "You run back to the previous room!\n";
                    displayRooms(*currentRoom,player);
                    return;
                }else {
                cout << "There's nowhere to run back to!\n";
                }
            }else{
                cout<<"Try again"<< endl;
                cout<<"What do you do?"<< endl;
                cout<<"(A)ttack, (R)un, ";
                cin >> choice;
            }
        }
            
    }else{
        cout<<"Try again"<<endl;
        cout<< "What do you do? "<< endl;
        cout<< "(A)sk for the answer, (I)nsult them, ";
        cin>> choice;

    }
    
    
}

void treasureRoom(Room& room, Player& player){
    cout << "You find a shiny box! What do you do?\n(H)it it with your sword, (S)mash it with a rock: ";
    char choice;
    cin >> choice;
    choice = tolower(choice);


    if (choice == 'h' || choice == 's') {
        cout << "You open the chest and find a "<<room.reward.name<<"!\n";
        player.swordDamage += room.reward.bonusDamage;;
        cout << "Your sword now deals " << player.swordDamage<< " damage!\n";
        room.isComplete = true;
    } else {
        cout << "You decide to leave the chest untouched.\n";
    }

}
void roomChoice(Room& room, Player& player, vector<Room*>& roomHistory, Room*& currentRoom) {
    if (room.type == TREASURE_ROOM) {
        treasureRoom(room, player);
    } else if (room.type == COMBAT_ROOM) {
        combatRoom(room, player, roomHistory, currentRoom);
    } else if (room.type == WINNING_ROOM) {
        cout << "\nYOU WIN! Congratulations!\n";
        exit(0);
    }
}




int main()
{
    srand(time(0));
    vector<Room>rooms= makeRooms();
    Room* currentRoom = &rooms[0];
    Player player;
    // Got this idea from AI
    // Didn't have an idea on how to get the player to previous room when running away.
    vector<Room*> roomHistory;
    cout << "Welcome to the Adventure Game!\n";

    displayRooms(*currentRoom, player);
    while(true){
        char choice= getPlayerChoice();

        currentRoom = navigateRooms(currentRoom, rooms, choice, roomHistory);
        displayRooms(*currentRoom, player);
        
        if (!(*currentRoom).isComplete) {
            // displayRooms(*currentRoom,player);
            roomChoice(*currentRoom, player, roomHistory, currentRoom);
        } else {
            cout << "You remember this place! Nothing new happens here.\n";
        }

    }

    return 0;

}