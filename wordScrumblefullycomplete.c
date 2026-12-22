#include <stdio.h>
#include <string.h>
#include <conio.h>
#include <windows.h>

struct Player {
	char name[50];
	int score;
	int correct;
	int incorrect;
	int attempted;
};

/* Function to display instructions */

void showInstructions() {

	printf("\n===== INSTRUCTIONS =====\n");

	printf("1. Select a category.\n");
	printf("2. Select a difficulty.\n");
	printf("3. Guess the scrambled words.\n");
	printf("4. You have 60 seconds.\n");
	printf("5. Correct answer = +10 points.\n");
	printf("6. Hard wrong answer = -5 points.\n");
	printf("7. Easy has 2 attempts per word.\n");
	printf("8. Medium and Hard have 1 attempt per word.\n");
	printf("9. Wrong words will be skipped.\n");
}

/* Function to read answer while timer continues */

int readAnswer(char answer[], DWORD startTime) {

	int i = 0;
	char ch;
	int remaining;
	DWORD elapsed;

	answer[0] = '\0';

	while(1) {

		elapsed = GetTickCount() - startTime;

		remaining = 60 - (elapsed / 1000);

		if(remaining <= 0) {
			printf("\nTime is up!\n");
			return 0;
		}

		printf("\rTime left: %d seconds | Answer: %s ", remaining, answer);

		if(_kbhit()) {

			ch = _getch();

			/* Enter key */
			if(ch == 13) {
				printf("\n");
				return 1;
			}

			/* Backspace key */
			else if(ch == 8) {

				if(i > 0) {
					i--;
					answer[i] = '\0';
				}
			}

			/* Normal characters */
			else if(ch >= 32 && ch <= 126) {

				if(i < 19) {
					answer[i] = ch;
					i++;
					answer[i] = '\0';
				}
			}
		}
		Sleep(100);
	}
}

/* Function to display score*/

void displayScoreboard(struct Player *p, int category, int difficulty) {

	printf("\n\n===== FINAL SCOREBOARD =====\n");

	printf("\nPlayer name: %s\n", p->name);
	printf("Category: ");

	if(category == 1) {
		printf("Animals\n");
	} else if(category == 2) {
		printf("Technology\n");
	} else if(category == 3) {
		printf("Sports\n");
	} else {
		printf("Countries\n");
	}

	printf("Difficulty: ");

	if(difficulty == 1) {
		printf("Easy\n");
	} else if(difficulty == 2) {
		printf("Medium\n");
	} else {
		printf("Hard\n");
	}

	printf("Correct answers: %d\n", p->correct);
	printf("Incorrect answers: %d\n", p->incorrect);
	printf("Total words attempted: %d\n", p->attempted);
	printf("Final score: %d\n", p->score);
}

/* Function to save scores in a file */

void saveScore(struct Player *p, int category, int difficulty) {

	FILE *file;

	file = fopen("scores.txt", "a");

	if(file == NULL) {
		printf("\nError opening file!\n");
		return;
	}

	fprintf(file, "\n===== PLAYER SCORE =====\n");

	fprintf(file, "Player name: %s\n", p->name);

	fprintf(file, "Category: ");

	if(category == 1) {
		fprintf(file, "Animals\n");
	} else if(category == 2) {
		fprintf(file, "Technology\n");
	} else if(category == 3) {
		fprintf(file, "Sports\n");
	} else {
		fprintf(file, "Countries\n");
	}

	fprintf(file, "Difficulty: ");

	if(difficulty == 1) {
		fprintf(file, "Easy\n");
	} else if(difficulty == 2) {
		fprintf(file, "Medium\n");
	} else {
		fprintf(file, "Hard\n");
	}

	fprintf(file, "Correct answers: %d\n", p->correct);
	fprintf(file, "Incorrect answers: %d\n", p->incorrect);
	fprintf(file, "Total words attempted: %d\n", p->attempted);
	fprintf(file, "Final score: %d\n", p->score);

	fprintf(file, "========================\n");

	fclose(file);

	printf("\nScore saved successfully!\n");
}

/* Main game function */

void playGame(int category, int difficulty) {

	/* Original words */

	char words[3][4][25][15] = {

		/* EASY words (short) */
		{
			{
				"goat", "fish", "cow", "lion", "bear",
				"frog", "panda", "tiger", "zebra", "shark",
				"deer", "wolf", "duck", "hen", "eagle",
				"camel", "sheep", "mouse", "horse", "whale",
				"rabbit", "monkey", "parrot", "turtle", "donkey"
			},

			{
				"mouse", "phone", "chip", "code", "data",
				"file", "disk", "wifi", "app", "byte",
				"robot", "cable", "email", "radio", "watch",
				"alarm", "power", "video", "audio", "camera",
				"tablet", "laptop", "server", "printer", "screen"
			},

			{
				"golf", "polo", "judo", "chess", "darts",
				"race", "goal", "ball", "swim", "kick",
				"run", "jump", "tennis", "soccer", "boxing",
				"diving", "rowing", "skating", "cycling", "baseball",
				"sprint", "karate", "hockey", "rugby", "cricket"
			},

			{
				"iran", "iraq", "oman", "peru", "cuba",
				"chad", "mali", "fiji", "nepal", "china",
				"india", "japan", "kenya", "spain", "qatar",
				"egypt", "italy", "ghana", "sudan", "syria",
				"yemen", "libya", "haiti", "samoa", "laos"
			}
		},

		/* MEDIUM words */
		{
			{
				"horse", "koala", "rabbit", "monkey", "gorilla",
				"turtle", "parrot", "buffalo", "penguin", "dolphin",
				"leopard", "cheetah", "hamster", "donkey", "ostrich",
				"peacock", "swan", "badger", "otter", "falcon",
				"jaguar", "beaver", "raccoon", "gazelle", "iguana"
			},

			{
				"laptop", "server", "tablet", "router", "printer",
				"monitor", "network", "browser", "website", "memory",
				"scanner", "speaker", "battery", "charger", "program",
				"storage", "digital", "wireless", "desktop", "software",
				"keyboard", "password", "internet", "database", "download"
			},

			{
				"tennis", "hockey", "rugby", "karate", "rowing",
				"diving", "boxing", "soccer", "skiing", "cricket",
				"cycling", "running", "baseball", "football", "fencing",
				"archery", "wrestling", "swimming", "badminton", "handball",
				"volleyball", "marathon", "gymnastics", "basketball", "sailing"
			},

			{
				"canada", "brazil", "france", "turkey", "mexico",
				"russia", "sweden", "norway", "greece", "japan",
				"germany", "belgium", "austria", "ukraine", "morocco",
				"algeria", "tunisia", "vietnam", "somalia", "ethiopia",
				"romania", "hungary", "poland", "ireland", "croatia"
			}
		},

		/* HARD words (long) */
		{
			{
				"elephant", "kangaroo", "crocodile", "porcupine", "squirrel",
				"dinosaur", "rhinoceros", "chimpanzee", "flamingo", "hippopotamus",
				"chameleon", "woodpecker", "armadillo", "orangutan", "octopus",
				"alligator", "platypus", "scorpion", "butterfly", "antelope",
				"porpoise", "starfish", "meerkat", "mongoose", "hedgehog"
			},

			{
				"computer", "keyboard", "software", "database", "processor",
				"bluetooth", "smartphone", "application", "microchip", "firewall",
				"algorithm", "encryption", "technology", "motherboard", "megabyte",
				"cybersecurity", "programming", "information", "bandwidth", "interface",
				"electronics", "cryptography", "hardware", "networking", "artificial"
			},

			{
				"football", "badminton", "basketball", "volleyball", "wrestling",
				"gymnastics", "marathon", "handball", "weightlifting", "skateboarding",
				"snowboarding", "equestrian", "triathlon", "taekwondo", "motorsport",
				"powerlifting", "mountaineering", "championship", "pentathlon", "paragliding",
				"athletics", "waterpolo", "sailing", "icehockey", "surfing"
			},

			{
				"pakistan", "australia", "argentina", "indonesia", "malaysia",
				"thailand", "bangladesh", "afghanistan", "switzerland", "portugal",
				"kazakhstan", "uzbekistan", "philippines", "netherlands", "madagascar",
				"singapore", "srilanka", "newzealand", "azerbaijan", "kyrgyzstan",
				"luxembourg", "mauritius", "venezuela", "colombia", "cameroon"
			}
		}
	};

	/* Scrambled words */

	char scrambled[3][4][25][15] = {

		/* EASY words (short) */
		{
			{
				"aotg", "hsfi", "ocw", "niol", "earb",
				"gofr", "pdnaa", "trgei", "arbez", "hrska",
				"erde", "lowf", "dukc", "neh", "glaee",
				"caeml", "esehp", "uesom", "sreho", "ehwal",
				"irbtab", "nkmyoe", "ptoarr", "trleut", "ekyodn"
			},

			{"mueso", "enpoh", "chpi", "dcoe", "atad", 
			"efli", "idsk", "wfii", "pap", "eytb", 
			"otorb", "becla", "ieaml", "oirad", "chtwa", 
			"almar", "erpow", "dievo", "dioua", "caemar", 
			"tlbtea", "laoppt", "rvrees", "nriretp", "creens"},
			
			{"lfog", "ploo", "ojdu", "ehcss", "srdat", 
			"rcae", "agol", "lalb", "wmsi", "ckki", 
			"nur", "jmpu", "sinnte", "occres", "xbgnio", 
			"vngidi", "rnogwi", "kastign", "lngicyc", "aslaeblb", 
			"tirnsp", "etraka", "yockhe", "rbyug", "cketcir"},
			
			{"airn", "aqri", "mnao", "uepr", "buac", 
			"dhca", "amil", "ifij", "lanpe", "cinha", 
			"iidna", "jnapa", "aeykn", "npisa", "arqta", 
			"geypt", "tlayi", "anhga", "dnsua", "aiysr", 
			"emnye", "yblia", "iihta", "asaom", "aslo"}
		},

		/* MEDIUM words */
		{
			{"reohs", "kaalo", "ibbrta", "yomenk", "goaillr", 
			"tulret", "orartp", "foublaf", "eunigpn", "hoindpl", 
			"depaolr", "tachhee", "rhtmase", "dekoyn", "oitschr", 
			"caopeck", "awns", "gdbera", "rotet", "folanc", 
			"agjaru", "aerevb", "cconaor", "glazlee", "iaugan"},
			
			{"lpoapt", "srreve", "telabt", "ortreu", "ieptrnr", 
			"omortni", "oktnrwe", "errsobw", "bwseeti", "yemrom", 
			"rsncnea", "peeasrk", "tyeatrb", "ghrerac", "prragmo", 
			"taogrse", "alitdig", "sreilwse", "tspedok", "frtsewoa", 
			"radbykoe", "srspdowa", "ntetiren", "aeastbda", "odldawno"},
			
			{"itensn", "eoykch", "gruby", "tkeara", "riongw", 
			"ivgidn", "obxnig", "csoecr", "ngikis", "ccrtkei", 
			"cgycinl", "nirungn", "eslablba", "otflbaol", "ifcngen", 
			"yhacrer", "einwsrltg", "miswinmg", "ndnimbtao", "ladhlban", 
			"vloyaellbl", "aanmhtro", "cmtiygsasn", "llaaetkbbs", "gislnia"},
			
			{"acaadn", "abzlri", "canref", "eurytk", "mecxio", 
			"asuirs", "wndsee", "wornay", "eeergc", "janap", 
			"areygmn", "iugebml", "uarasti", "enkirua", "cormcoo", 
			"iraglae", "nsautii", "imnvate", "aalsmoi", "iohpieat", 
			"raonmia", "nharyug", "lapodn", "nriaeld", "arcatoi"}
		},

		/* HARD words (long) */
		{
			{"ealphnet", "nokoaarg", "reooicldc", "cierpuopn", "uerlsirq", 
			"rdsuanoi", "horrnsieoc", "heinzcaepm", "igmfanlo", "aspputiompoh", 
			"oelhmecna", "eeocworpkd", "aoialdmlr", "atnounrga", "ocoustp", 
			"iloagrlta", "ptpasluy", "nroscoip", "rtfutyble", "tpalneeo", 
			"peiproso", "isafhsrt", "aremekt", "oosngmeo", "egehdhgo"},
			
			{"oepmtucr", "dokrybae", "oawrtfes", "adbaesat", "oposecrrs", 
			"htbuloteo", "ehtomarspn", "otcippaialn", "himccpori", "lefrailw", 
			"rotilhmga", "ntionrpcey", "egchtlnoyo", "btoodrheamr", "egebamyt", 
			"cetueycriybrs", "roggpanrmim", "rinfiontmao", "dnhbdtaiw", "ecretfian", 
			"oltecenrsic", "ypgrrahoptcy", "eaawrhrd", "netnroikwg", "rilicaifta"},
			
			{"ollftabo", "inbdntoma", "lksblabate", "lvoylllbae", "tnliwserg", 
			"tmsisnygac", "amhnroat", "nblaladh", "iehiliwttggnf", "aegntsariodbk", 
			"gbowdsnanori", "seentuirqa", "athioltnr", "otownedak", "mtrpsrooto", 
			"tpgriieofwln", "inrigunmentoea", "hiamcipnosph", "eanohtpnlt", "gngaidlapri", 
			"cttashlie", "looterwpa", "nglaisi", "ycheicoek", "figsurn"},
			
			{"siaankpt", "saraaluti", "neirngtaa", "ioisnenad", "aysialam", 
			"itaanlhd", "ahblgndsea", "fitsnhnaaga", "easrnltdiwz", "uaogtprl", 
			"nhkaktzasa", "stkizeaunb", "ipeinspliph", "ltardsnneeh", "ardasgamac", 
			"rgpinesoa", "rlaaskni", "endewzanal", "irbeajanza", "kyrgytsnaz", 
			"uomrlebugx", "uatsiiumr", "elaneuevz", "amooiclb", "cnoreamo"}
		}
	};

	char answer[20];

	struct Player player;

	printf("\nEnter your name: ");
	scanf(" %49[^\n]", player.name);

	player.score = 0;
	player.correct = 0;
	player.incorrect = 0;
	player.attempted = 0;

	int attempts, attemptsAllowed;

	int i = 0, wordIndex = 0, timeUp = 0;

	//DWORD is a windows data type, stores integer, used for time
	DWORD startTime;

	printf("\nHey %s!\nPress any key to start the game...", player.name);
	_getch();

	startTime = GetTickCount();

	/* Set attempts according to difficulty */

	if(difficulty == 1) {
		attemptsAllowed = 2;
	} else {
		attemptsAllowed = 1;
	}

	/* Game loop */

	while(1) {

		if(GetTickCount() - startTime >= 60000) {
			break;
		}

		printf("\n\nScrambled word: %s\n", scrambled[difficulty - 1][category - 1][wordIndex]);
		attempts = 0;

		/* Give the player their attempts */

		while(attempts < attemptsAllowed) {

			printf("Enter your answer: ");

			if(readAnswer(answer, startTime) == 0) {
				timeUp = 1;
				break;
			}
			player.attempted++;

			if(strcmp(answer, words[difficulty - 1][category - 1][wordIndex]) == 0) {

				printf("Correct answer! +10 points\n");

				player.score = player.score + 10;
				player.correct++;

				break;
			}

			else {
				printf("Wrong answer!\n");
				player.incorrect++;
				attempts++;

				if(difficulty == 3) {
					player.score = player.score - 5;
				}

				if(attempts < attemptsAllowed) {
					printf("\nTry again!\n\n");
				}
			}
		}

		if(timeUp == 1) {
			break;
		}

		if(attempts == attemptsAllowed) {
			printf("Moving to next word...\n");
		}

		/* Move to next word */

		wordIndex++;

		/* Repeat words after all 25 are used */

		if(wordIndex == 25) {
			wordIndex = 0;
		}
	}

	/* Final scoreboard */

	displayScoreboard(&player, category, difficulty);

	saveScore(&player, category, difficulty);

	printf("\nGAME OVER!\n");
}

/* Main function */

int main() {

	int choice, category, difficulty;

	do {
		printf("\n================================\n");
		printf("     WORD SCRAMBLE CHALLENGE\n");
		printf("================================\n");

		printf("1. Start Game\n");
		printf("2. Instructions\n");
		printf("3. Exit\n");

		printf("\nEnter your choice: ");
		scanf("%d", &choice);

		switch(choice) {

			case 1:

				printf("\n===== SELECT CATEGORY =====\n");

				printf("1. Animals\n");
				printf("2. Technology\n");
				printf("3. Sports\n");
				printf("4. Countries\n");

				printf("Enter category: ");
				scanf("%d", &category);

				if(category < 1 || category > 4) {
					printf("Invalid category!\n");
					break;
				}

				printf("\n===== SELECT DIFFICULTY =====\n");

				printf("1. Easy\n");
				printf("2. Medium\n");
				printf("3. Hard\n");

				printf("Enter difficulty: ");
				scanf("%d", &difficulty);

				if(difficulty < 1 || difficulty > 3) {
					printf("Invalid difficulty!\n");
					break;
				}

				playGame(category, difficulty);

				break;

			case 2:

				showInstructions();

				break;

			case 3:

				printf("\nThank you for playing!\n");

				break;

			default:

				printf("\nInvalid choice!\n");

		}

	} while(choice != 3);

	return 0;
}