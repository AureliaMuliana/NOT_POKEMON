#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <conio.h>
#include <unistd.h>

/* CONSTANT  */
//MAX
#define MAX_NAME 50
#define MAX_LINE 100

//TITLE COLOR
#define ANSI_COLOR_RED     	"\x1b[31m"
#define ANSI_COLOR_WHITE   	"\x1b[37m"
#define ANSI_COLOR_RESET   	"\x1b[0m"

//TYPE COLOR
#define ANSI_BGCOLOR_BLUE		"\e[44m"
#define ANSI_BGCOLOR_GREEN		"\e[42m"
#define ANSI_BGCOLOR_YELLOW		"\e[43m"
#define ANSI_BGCOLOR_RESET		"\033[0m"

//ASCII ART PROPERTIES
#define o_left "\u00F2"
#define o_right "\u00F3"
#define eye_beak "\u00EF"
#define horn "\u00CC"
#define eye "\u00F8"




/* STRUCT */
typedef struct Not_Pokemon {
	char name[100];
    char type;        
    int hp;
    int atk;
    int def;
    char pic[8][9];
} Not_Pokemon;



/* ASCII ART */
char rocekil[8][9] = {
	"         ",
	" /\\___/\\ ",
	"/ +   + \\",
	"\\ = ^ = /",
	"O   ;   O",
	" | ___ |n",
	"(_/   \\_)",
	"         "
};

char schierysors[8][9] = {
	"         ",
	"  ___    ",
	"  _) \\__ ",
	"\\/   \' /|",
	" > (( {-E",
	"/\\_  __\\|",
	"   )_/   ",
	"         "
};

char paurel[8][9] = {
	"         ",
	" _\\___/_ ",
	"_/=\*4\*=\\_",
	"\\_ www _/",
	"  v]-[v  ",
	"  / | \\  ",
	" O O O O ",
	"         "
};



/* GLOBAL VARIABLE */
char username[8];
int score = 0;
int turn = 0;
int player_healing_count = 0;
int enemy_healing_count = 0;
int player_sharpen_count = 0;
int enemy_sharpen_count = 0;



/* STAT RELATED */
void statRandomizer();


/*  PAGE FUNCTION */
void menu();
void tutorialPage();
void leaderboardPage();
void battlePage(Not_Pokemon player, Not_Pokemon enemy);
void exitGame();



/* BATTLE RELATED */
void displayStat(Not_Pokemon player, Not_Pokemon enemy);



/* MOVES */
int attackMove(Not_Pokemon current, Not_Pokemon opponent);
int shatterMove(Not_Pokemon *current, Not_Pokemon *opponent);
int sharpenMove(Not_Pokemon *current, Not_Pokemon *opponent);
int healMove(Not_Pokemon *current, char role[100]);
int flee();




/* SCORE */
void scoreSave();




/* LEADERBOARD */
void leader_board();
void merge_sort();
void merge_sort_recursion();
void merge_sorted_arrays();


/* MAIN */
int main() {
    srand(time(NULL));
    menu();
    return 0;
}
	
	

/* STAT RANDOMIZER */
/*  MENU  */
void menu() {
    int choice;
    system("cls");
	
	printf(ANSI_COLOR_RED" _______          __    __________       __                                 \n"ANSI_COLOR_RESET);
    printf(ANSI_COLOR_RED" \\      \\   _____/  |_  \\______   \\____ |  | __ ____   _____   ____   ____  \n"ANSI_COLOR_RESET);
    printf(ANSI_COLOR_RED" /   |   \\ /  _ \\   __\\  |     ___/  _ \\|  |/ // __ \\ /     \\ /  _ \\ /    \\ \n"ANSI_COLOR_RESET);
    printf(ANSI_COLOR_WHITE"/    |    (  <_> )  |    |    |  (  <_> )    <\\  ___/|  Y Y  (  <_> )   |  \\\n"ANSI_COLOR_RESET);
    printf(ANSI_COLOR_WHITE"\\____|__  /\\____/|__|    |____|   \\____/|__|_ \\\\___  >__|_|  /\\____/|___|  /\n"ANSI_COLOR_RESET);
    printf(ANSI_COLOR_WHITE"        \\/                                   \\/    \\/      \\/            \\/  \n\n"ANSI_COLOR_RESET);
    
    printf("1. Battle\n");
    printf("2. Leaderboard\n");
    printf("3. Tutorial\n");
    printf("0. Exit\n");
    printf(">> ");
    scanf("%d", &choice);

    switch(choice) {
        case 1: 
        	system("cls");
        	printf("Enter Your Name: ");
        	scanf("%s", username);
			statRandomizer(); 
			break;
        case 2: 
			leaderboardPage(); break;
        case 3: 
			tutorialPage(); break;
        case 0: 
			exitGame(); break;
        default: 
			menu(); break;
    }

}



/* STAT RANDOMIZER */
void statRandomizer(){
	
	//DECLARATION
	struct Not_Pokemon player;
	struct Not_Pokemon enemy;
	
	
	//TYPE
	int player_type_randomizer = (rand() % 3) + 1;
	if(player_type_randomizer == 1){
		player.type = 'r';
	}
	else if(player_type_randomizer == 2){
		player.type = 's';
	}
	else if(player_type_randomizer == 3){
		player.type = 'p';
	}
	
	int enemy_type_randomizer = (rand() % 3) + 1;
	if(enemy_type_randomizer == 1){
		enemy.type = 'r';
	}
	else if(enemy_type_randomizer == 2){
		enemy.type = 's';
	}
	else if(enemy_type_randomizer == 3){
		enemy.type = 'p';
	}
	
	
	//NAMES
	strcpy(player.name, username);
	
	if(enemy.type == 'r'){
		strcpy(enemy.name, "Rocekil");
	}
	else if(enemy.type == 's'){
		strcpy(enemy.name, "Schierysors");
	}
	else if(enemy.type == 'p'){
		strcpy(enemy.name, "Paurel");
	}
	
	
	//PIC
	if(player.type == 'r'){
		for(int i = 0; i < 8; i++){
			for(int j = 0; j < 9; j++){
				player.pic[i][j] = rocekil[i][j];
			}
		}
	}
	else if(player.type == 's'){
		for(int i = 0; i < 8; i++){
			for(int j = 0; j < 9; j++){
				player.pic[i][j] = schierysors[i][j];
			}
		}
	}
	else if(player.type == 'p'){
		for(int i = 0; i < 8; i++){
			for(int j = 0; j < 9; j++){
				player.pic[i][j] = paurel[i][j];
			}
		}
	}
	
	if(enemy.type == 'r'){
		for(int i = 0; i < 8; i++){
			for(int j = 0; j < 9; j++){
				enemy.pic[i][j] = rocekil[i][j];
			}
		}
	}
	else if(enemy.type == 's'){
		for(int i = 0; i < 8; i++){
			for(int j = 0; j < 9; j++){
				enemy.pic[i][j] = schierysors[i][j];
			}
		}
	}
	else if(enemy.type == 'p'){
		for(int i = 0; i < 8; i++){
			for(int j = 0; j < 9; j++){
				enemy.pic[i][j] = paurel[i][j];
			}
		}
	}
	
	
	//HP (Max 500, Min 100)
	player.hp = (rand() % (500 - 100 + 1)) + 100;
	enemy.hp = (rand() % (500 - 100 + 1)) + 100;
	
	
	//DEF (Max 80, Min 30)
	player.def = (rand() % (80 - 30 + 1)) + 30;
	enemy.def = (rand() % (80 - 30 + 1)) + 30;
	
	
	//ATK (Max 100, Min +10 from opponent def)
	int enemy_defplus = enemy.def + 10;
	player.atk = (rand() % (100 - enemy_defplus + 1)) + enemy_defplus;
	
	int player_defplus = player.def + 10;
	enemy.atk = (rand() % (100 - player_defplus + 1)) + player_defplus;
	
	
	battlePage(player, enemy);
}



/* TUTORIAL */
void tutorialPage() {
    system("cls");
    
    int page_no = 1;
	int page_selection;
	char *page1_text[] = {
		"Page 1",
		"Welcome to the world of NOT Pokemon!",
		"When You enter a battle, You'll be given a random monster",
		"each with unique types, advantages, and weakness.",
		"",
		"===============================",
		"BATTLE OPTION",
		"===============================",
	    "You'll be given three options, each option will cost a single turn.",
	    "1st Option : Special Skill (Each monster has a unique Special Skill)",
	    "2nd Option : Attack (Deal damage based on monster's ATK and enemy's DEF)",
	    "3rd Option : Flee (20% Success rate, skips Your turn if it fails)"
	};
	int page1_len = sizeof(page1_text)/sizeof(page1_text[0]);
	
	
	
	
	char *page2_text[] = {
		"Page 2",
		"Each monster's type plays a major role in how battles unfold.",
		"Every monster has a unique special skill with different abilities.",
		"",
		"===============================",
		"TYPES",
		"===============================",
	    "A monster will fall into one of these categories: Rock, Paper, Scissor.",
        "Each with a special skill and deals different damage",
        "based on the enemy monster's type.",
        "Effectiveness Chart:",
        "Rock -> Scissors | Paper -> Rock | Scissor -> Paper"
	};
	int page2_len = sizeof(page2_text)/sizeof(page2_text[0]);
	
	
	
	
	
	char *page3_text[] = {
		"Page 3",
		"This skill unlike attack or flee is unique to every monster",
		"Use it to turn the battle into Your advantage",
		"",
		"===============================",
		"SPECIAL SKILL",
		"===============================",
		"Sharpen (Scissor) - Increases a monster's ATK stat for 1.2x of monster's base HP.",
		"Shatter (Rock) - Deal a random amount (5-10)x of small damage",
		"Heal (Paper) - Heal a certain random amount (5 to 20) HP back to the monster. Max use 7x"
	};
	int page3_len = sizeof(page3_text)/sizeof(page3_text[0]);
	
	
	
	
	
	do{
		system("cls");
		printf("%c", 201); //Top Border
		for(int i = 0; i < 90; i++) printf("%c", 205);
		printf("%c\n", 187); 
		
		switch(page_no){
			case 1:
				for(int i = 0; i < page1_len; i++){
					printf("%c", 186);
					
					int len = strlen(page1_text[i]);
					printf("%s", page1_text[i]);
					for(int i = 0; i < 90 - len; i++) printf(" ");
					
					printf("%c\n", 186);
				}
				break;
			case 2:
				for(int i = 0; i < page2_len; i++){
					printf("%c", 186);
					
					int len = strlen(page2_text[i]);
					printf("%s", page2_text[i]);
					for(int i = 0; i < 90 - len; i++) printf(" ");
					
					printf("%c\n", 186);
				}
				break;
			case 3:
				for(int i = 0; i < page3_len; i++){
					printf("%c", 186);
					
					int len = strlen(page3_text[i]);
					printf("%s", page3_text[i]);
					for(int i = 0; i < 90 - len; i++) printf(" ");
					
					printf("%c\n", 186);
				}
				break;
		}
		
		printf("%c", 200); //Down Border
		for(int i = 0; i < 90; i++) printf("%c", 205);
		printf("%c\n", 188);
		
		printf("Press 1 to go left, 2 to go right, 0 to go back.\n");
		printf(">> ");
		scanf(" %d", &page_selection);
		if(page_selection == 1){ //Go left
			switch(page_no){
				case 1:
					page_no = 3;
					break;
				case 2:
					page_no = 1;
					break;
				case 3: 
					page_no = 2;
					break;
			}
		} else if(page_selection == 2){ //Go Right
			switch(page_no){
				case 1:
					page_no = 2;
					break;
				case 2:
					page_no = 3;
					break;
				case 3: 
					page_no = 1;
					break;
			}
		}
	} while (page_selection != 0);
	menu();
}






/* LEADERBOARD  */
typedef struct Score_Board{
	char username[50];
	int score;
} Score_Board;

void leaderboardPage(){
	system("cls");
	printf("LeaderBoard\n");
	
	FILE *file = fopen("leaderboard.txt", "r");
	
	if(file == NULL){
		printf("There's nothing here... Try playing and winning some games!\n");
		getchar();
		getchar();
		menu();
	} 
	
	Score_Board players[999];
	int i = 0;
	while(fscanf(file, "%49[^;];%d\n", players[i].username, &players[i].score) == 2){
		i++;
	}
	
	fclose(file);
	
	//Start doing the sorting
	merge_sort(players, i); //is the amount of players that got scanned
	
	//print all of it
	printf("Rank | Username\t | Score\n");
	for(int i = 0; i < 5; i++){
		printf("   %d | %s\t | %d\n", i+1, players[i].username, players[i].score);
	}
	
	printf("\nPress any key to go back...\n");
	getch();
	menu();
}

void merge_sort (Score_Board players[], int length){
	merge_sort_recursion(players, 0, length - 1);
}

void merge_sort_recursion (Score_Board players[], int l, int r){
	if(l < r){
		int m = l + (r - l) / 2;
		
		merge_sort_recursion(players, l, m);
		merge_sort_recursion(players, m + 1, r);
		
		merge_sorted_arrays(players, l, m, r);
	}
}

void merge_sorted_arrays (Score_Board players[], int l, int m, int r){
	int left_length = m - l + 1;
	int right_length = r - m;
	
	Score_Board temp_left[left_length];
	Score_Board temp_right[right_length];
	
	for(int i = 0; i < left_length; i++){
		temp_left[i] = players[l + i];
	}
	
	for(int i = 0; i < right_length; i++){
		temp_right[i] = players[m + 1 + i];
	}
	
	int i = 0, j = 0, k = l;
	
	while (i < left_length && j < right_length) {
        if (temp_left[i].score <= temp_right[j].score) {
            players[k++] = temp_left[i++];
        } else {
            players[k++] = temp_right[j++];
        }
    }
	
	while (i < left_length) players[k++] = temp_left[i++];
    while (j < right_length) players[k++] = temp_right[j++];
}



/*  BATTLE */
void battlePage(Not_Pokemon player, Not_Pokemon enemy) {
    system("cls");    

    int choice;

    while(player.hp > 0 && enemy.hp > 0) {
        displayStat(player, enemy);

		if(turn % 2 == 0){
			printf("\n1. Attack\n");
        	printf("2. Skill\n");
        	printf("3. Flee\n");
        	printf(">> ");
	        scanf("%d", &choice);
	
	        if(choice == 1) {
	        	turn++;
	            enemy.hp -= attackMove(player, enemy);
	        } else if(choice == 2) {
	        	turn++;
	            if(player.type == 'r'){
	            	enemy.hp -= shatterMove(&player, &enemy);
						            	
				} else if(player.type == 's'){
					enemy.hp -= sharpenMove(&player, &enemy);
					
				} else if(player.type == 'p'){
					player.hp += (&player, "player");
					
				}
	        } else if(choice == 3) {
	        	turn++;
	        	int success = flee();
	            if(success == 1){
	            	printf("\nYOU SUCCESSFULY FLED!\n");
					printf("Enter any key to continue.....\n");
					getch();
					
	        		scoreSave();
				}
				else if(success == 0){
					printf("\nYOU FAILED TO FLEE!\n");
					printf("Enter any key to continue.....\n");
					getch();
					
					battlePage(player, enemy);
				}
	        }
		}
		
		else if(turn % 2 == 1){
			turn++;
			int enemy_move = rand() % 2;
			if(enemy_move == 0){
				player.hp -= attackMove(enemy, player);
			}
			else if(enemy_move == 1){
				if(enemy.type == 'r'){
	            	player.hp -= shatterMove(&enemy, &player);
	            	
				} else if(enemy.type == 's'){
					player.hp -= sharpenMove(&enemy, &player);
					
				} else if(enemy.type == 'p'){
					enemy.hp -= healMove(&enemy, "enemy");
				}
			}
		}
		battlePage(player, enemy);
        
    }

    system("cls");
    if(player.hp > 0) {
        scoreSave();
    } else {
        printf("YOU LOSE!\n");
    }

    printf("Press any key...");
    getch();
    menu();
}






/* DISPLAY */
void displayStat(Not_Pokemon player, Not_Pokemon enemy) {
	
	
    int totalWidth = 52; // lebar si tabel
    int colWidth = (totalWidth - 3) / 2; // pemisahan 2 text colum + separator

    // border ataaas
    printf("%c", 201);
    for(int i = 0; i < totalWidth; i++) printf("%c", 205);
    printf("%c\n", 187);

    // Hheader
    printf("%c %-*s %c  %-*s %c\n",
           186, colWidth - 1, "PLAYER", 186 , colWidth - 1, "ENEMY", 186);

    // pembatas tulisan player enemy dan status
    printf("%c", 204);
    for(int i = 0; i < colWidth + 3; i++) printf("%c", 205);
    printf("%c", 205);
    for(int i = 0; i < colWidth; i++) printf("%c", 205);
    printf("%c\n", 185);

    // ini buat isi data :
    printf("%c HP    : %-*d %c HP     : %-*d %c\n",
           186, colWidth - 9, player.hp, 186, colWidth - 9, enemy.hp, 186);
    printf("%c ATK   : %-*d %c ATK    : %-*d %c\n",
           186, colWidth - 9, player.atk, 186, colWidth - 9, enemy.atk, 186);
    printf("%c DEF   : %-*d %c DEF    : %-*d %c\n",
           186, colWidth - 9, player.def, 186, colWidth - 9, enemy.def, 186);
    
    printf("%c TYPE  : ", 186, colWidth - 9);
    
    switch(player.type){
    	case 'r':
    		printf(ANSI_BGCOLOR_BLUE " ROCK " ANSI_BGCOLOR_RESET);
    		break;
    	case 's':
    		printf(ANSI_BGCOLOR_YELLOW " SCISSORS " ANSI_BGCOLOR_RESET);
    		break;
    	case 'p':
    		printf(ANSI_BGCOLOR_GREEN " PAPER " ANSI_BGCOLOR_RESET);
    		break;
    	default:
    		break;
	}
	
	printf("\t  %c TYPE   : ", 186, colWidth - 9);
	
	switch(enemy.type){
    	case 'r':
    		printf(ANSI_BGCOLOR_BLUE" ROCK "ANSI_BGCOLOR_RESET);
    		break;
    	case 's':
    		printf(ANSI_BGCOLOR_YELLOW" SCISSORS "ANSI_BGCOLOR_RESET);
    		break;
    	case 'p':
    		printf(ANSI_BGCOLOR_GREEN" PAPER "ANSI_BGCOLOR_RESET);
    		break;
    	default:
    		break;
	}
	
	printf("\t     %c\n", 186);     

    // border bagian bawah
    printf("%c", 200);
    for(int i = 0; i < totalWidth; i++) printf("%c", 205);
    printf("%c\n", 188);
    
    
    displayTwoBox(player, enemy);
}


void displayTwoBox(Not_Pokemon player, Not_Pokemon enemy){

	int w = 11;
	int gap = 12;
	
	
	//Top Bar
	printf("\t%c", 201);
	for(int i = 0; i < w; i++) printf("%c", 205);
	printf("%c ", 187);
	
	for (int i = 0; i < gap; i++) printf(" ");
	
	printf("%c", 201);
	for(int i = 0; i < w; i++) printf("%c", 205);
	printf("%c\n", 187);
	
	//Inside
	
	for(int i = 0; i < 8; i++){
		printf("\t%c ", 186);
		for(int j = 0; j < 9; j++){
			printf("%c", player.pic[i][j]);
		}
		printf(" %c ", 186);
		
		for (int i = 0; i < gap; i++) printf(" ");
		
		printf("%c ", 186);
		for(int j = 0; j < 9; j++){
			printf("%c", enemy.pic[i][j]);
		}
		printf(" %c\n", 186);
	}
	
	// tinggal add on aja
	printf("\t%c", 200);
	for(int i = 0; i < w; i++) printf("%c", 205);
	printf("%c ", 188);
	
	for (int i = 0; i < gap; i++) printf(" ");
	
	printf("%c", 200);
	for(int i = 0; i < w; i++) printf("%c", 205);
	printf("%c\n", 188);

}



/* PLAYER ACT*/
/* Attack */
int attackMove(Not_Pokemon current, Not_Pokemon opponent){
	
	int damage;
	
	if(current.type == 'r'){
		if(opponent.type == 's'){
			damage = current.atk * 2 - opponent.def;			               
			printf("%s ATTACKS! ENEMY took %d DAMAGE!\n", current.name, damage);
		}
		else{
			damage = current.atk - opponent.def;
			printf("%s ATTACKS! ENEMY took %d DAMAGE!\n", current.name, damage);
		}
	}
	else if(current.type == 's'){
		if(opponent.type == 'p'){
			damage = current.atk * 2 - opponent.def;
			printf("%s ATTACKS! ENEMY took %d DAMAGE!\n", current.name, damage);
		}
		else{
			damage = current.atk - opponent.def;
			printf("%s ATTACKS! ENEMY took %d DAMAGE!\n", current.name, damage);
		}
	}
	else if(current.type == 'p'){
		if(opponent.type == 'r'){
			damage = current.atk * 2 - opponent.def;
			printf("%s ATTACKS! ENEMY took %d DAMAGE!\n", current.name, damage);
		}
		else{
			damage = current.atk - opponent.def;
			printf("%s ATTACKS! ENEMY took %d DAMAGE!\n", current.name, damage);
		}
	}
	
	printf("Enter any key to continue.....\n");
	getch();
	
	return damage;
}




/* Heal */
int healMove(Not_Pokemon *current, char role[100]) {
	
	int heal;
	
	if(role == "player"){
		if(player_healing_count == 7){
			printf("You\'ve used up all your HEAL!\n");
			printf("Enter any key to continue.....\n");
			getch();
		}
		else{
			//Random Number Generator
			heal = 5 + (rand() % (20 - 5 + 1));
			printf("%s used HEAL! HP INCREASED by %d!\n", current->name, heal);
			player_healing_count++;
			printf("Enter any key to continue.....\n");
			getch();
		}
    	return heal;
	}
	else if (role == "enemy"){
		if(enemy_healing_count < 7){
			//Random Number Generator
			heal = 5 + (rand() % (20 - 5 + 1));
			printf("%s used HEAL! HP INCREASED by %d!\n", current->name, heal);
			enemy_healing_count++;
			printf("Enter any key to continue.....\n");
			getch();
		}    	
    	return heal;
	}
}



/* Shatter */
int shatterMove(Not_Pokemon *current, Not_Pokemon *opponent) {
    int real_atk = current->atk;
	current->atk = current->atk * 0.2;
	
	//Random Number Generator
	int damage_times = 2 + (rand() % (10 - 2 + 1));
	int damage = (current->atk * damage_times) - opponent->def; 
	printf("%s used SHATTER! ENEMY got hit %d TIMES and took %d DAMAGE!\n", current->name, damage_times, damage);
	getch();
	
    current->atk = real_atk;
    
    return damage;
}



/* Sharpen */
int sharpenMove(Not_Pokemon *current, Not_Pokemon *opponent) {
    current->atk = current->atk * 1.2;
	
	float damage = current->atk - opponent->def;
	printf("%s used SHARPEN! ENEMY took %d DAMAGE!\n", current->name, damage);
	getch();
    
    return damage;
}



/* Flee */
int flee() {
    int chance = rand() % 100;
    if(chance < 20) {
        return 1;
    }
    else{
    	return 0;
	}
}



/* SCORE */
void scoreSave() {
	system("cls");
	score = turn/2;
	printf("YOU WON!!!\n");
	printf("%s\'s Score:\n", username);
	printf("%d\n\n", score);
	
	printf("Enter any key to continue.....\n");
	getch();
			
    FILE *fp = fopen("leaderboard.txt", "a");
    if(fp != NULL) {
        fprintf(fp, "%s;%d\n", username, score);
        fclose(fp);
    }
}

/* EXIT  */
void exitGame() {
    system("cls");
    printf("\\__    ___/|  |__ _____    ____ |  | __  ______  _/ ____\\___________   \\______   \\  | _____  ___.__.|__| ____    ____  \n");
    printf("  |    |   |  |  \\\\__  \\  /    \\|  |/ / /  ___/  \\   __\\/  _ \\_  __ \\   |     ___/  | \\__  \\\\<   |  |  |/    \\  / ___\\ \n");
    printf("  |    |   |   Y  \\/ __ \\|   |  \\    <  \\___ \\    |  | (  <_> )  | \\/   |    |   |  |__/ __ \\\\___  ||  |   |  \\/ /_/  >\n");
    printf("  |____|   |___|  (____  /___|  /__|_ \\/____  >   |__|  \\____/|__|      |____|   |____(____  / ____||__|___|  /\\___  / \n");
    printf("                \\/     \\/     \\/     \\/     \\/                                             \\/\\/             \\//_____/  \n");
    exit(0);
}

