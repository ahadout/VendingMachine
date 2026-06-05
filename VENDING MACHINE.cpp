#include <stdio.h>
#include <string.h>
#include <myconio.h>
#include <conio.h>

// ============================================
// Function Declarations
// ============================================

// Display functions
void main_menu(void);                           // Display main customer menu
void administrator_menu(void);                  // Display administrator menu
void display_payment_screen(int drinkNumber, const char* drinkName, float drinkPrice, float totalPaid); // Display payment screen for a drink
void display_success_screen(float drinkPrice, float totalPaid); // Display successful payment screen

// Processing functions
float process_payment(float drinkPrice);        // Handle payment process and return total paid
void get_drink_info(int drinkNumber, char* drinkName, float* drinkPrice); // Lookup drink data
void handle_drink_purchase(int drinkNumber);    // Handle a complete drink purchase transaction
void handle_administrator_menu(void);           // Handle all administrator menu operations
void admin_menu_loop(void);                     // Handle repeated admin menu actions
void change_admin_password(void);               // Allow admin to change password

// Statistics functions
float statistics(float drinkPrice, int adminChoice); // Update/retrieve sales statistics

// Helper validation functions
bool is_valid_coin(float coin);                 // Check if coin value is acceptable
bool is_payment_complete(float totalPaid, float drinkPrice); // Check if payment is sufficient

// ============================================
// Main Program
// ============================================
main()
{
	int drinkChoice = 0;
	bool continueShoppingOrExit = true; // Control flag to allow multiple purchases
	
	// Main customer loop
	do {
		main_menu();
	
		// Get valid drink choice from user
		do {
			if((drinkChoice < 0 || drinkChoice > 4) && drinkChoice != 999) {
				main_menu();
				textcolor(4); printf("\n\n!! Entrez une valid choix !!");
			}
			textcolor(7); printf("\n\nSaisissez votre choix : "); scanf("%d", &drinkChoice);//Ask client for a choice
		} while((drinkChoice < 0 || drinkChoice > 4) && drinkChoice != 999);
		
		// Handle selected drink or admin menu
		switch(drinkChoice) {
			case 0:
				// Exit program
				break;
			case 1:
			case 2:
			case 3:
			case 4:
				// Process drink purchase for any valid drink choice (1-4)
				handle_drink_purchase(drinkChoice);
				drinkChoice = -1; // Reset to allow another purchase
				break;
			case 999:
				// Enter administrator menu
				handle_administrator_menu();
				drinkChoice = -1; // Return to main menu after admin operations
				break;
		}
		
	} while(drinkChoice != 0 && drinkChoice != 999);
}

void main_menu(void){
	system("cls");
	// Display top border
	for(int i=0; i<= 37; i++){
			textcolor(3);
			printf("*");
		}
		textcolor(3); printf("\n* ");
		textcolor(7); printf("BIENVENU AU DISTRIBUTEUR AUTOMATIC");
		textcolor(3); printf(" *\n");
		for(int i=0; i<= 37; i++){
			textcolor(3);
			printf("*");
		}
		
		textcolor(7); printf("\n\n* *\n");
		
		// Display available drinks with prices
		textcolor(7); printf("* "); textcolor(6); printf("1. "); textcolor(7); printf("Cafe Court . . . . . . . . . . "); textcolor(2); printf("0.40 EUR "); textcolor(7); printf("*\n");
		
		textcolor(7); printf("* "); textcolor(6); printf("2. "); textcolor(7); printf("The a la Menthe . . . . . . . . "); textcolor(2); printf("0.50 EUR "); textcolor(7); printf("*\n");
		
		textcolor(7); printf("* "); textcolor(6); printf("3. "); textcolor(7); printf("Chocolat Chaud . . . . . . . . . "); textcolor(2); printf("0.60 EUR "); textcolor(7); printf("*\n");

		textcolor(7); printf("* "); textcolor(6); printf("4. "); textcolor(7); printf("Cappuccino . . . . . . . . . . . "); textcolor(2); printf("0.80 EUR "); textcolor(7); printf("*\n");
		
		printf("* *\n");
		
		// Display exit and admin options
		textcolor(8); printf("* 0. Quitter le programme *\n");
		
		textcolor(7); printf("* "); textcolor(4); printf("999. ESPACE ADMINISTRATION *\n");
		
		textcolor(7); printf("* *\n");
		
		// Display bottom border
		for(int i=0; i<= 40; i++){
			textcolor(3);
			printf("*");
		}
		
		textcolor(7);
}

// ============================================
// Administrator Menu Display
// ============================================
void administrator_menu(void) {
	system("cls");
	// Display top border with title
	for(int i=0; i<=30; i++){
		textcolor(4); printf("-");
		if(i == 20){
			textcolor(7); printf(" MENU ADMINISTRATION ");
		}
	}
	
	printf("\n\n");
	
	// Display menu options with descriptions
	textcolor(6); printf("1. "); textcolor(7); printf("Etat de la caise "); textcolor(8); printf("(Chiffre d'affaire)");
	printf("\n");
	textcolor(6); printf("2. "); textcolor(7); printf("Rapport des ventes "); textcolor(8); printf("(Quantites vendues)");
	printf("\n");
	textcolor(6); printf("3. "); textcolor(7); printf("Gestion du compte "); textcolor(8); printf("(Changer le mot de passe)");
	printf("\n");
	textcolor(4); printf("4. "); textcolor(7); printf("Reinitialiser la machine "); textcolor(8); printf("(Caisse et ventes)");
	printf("\n\n");
	textcolor(3); printf("0. "); textcolor(7); printf("Retour au menu client ");
	
	printf("\n\n");
	// Display bottom border
	for(int i=0; i<=51; i++){
		textcolor(4); printf("-");
	}
	
	textcolor(7);
	printf("\n\n");
}

// ============================================
// Helper Functions for Validation
// ============================================

// Check if the coin value is acceptable
bool is_valid_coin(float coin) {
	return (coin == float(0.10) || coin == float(0.20) || coin == float(0.50) || 
			coin == float(1) || coin == float(2));
}

// Check if total payment is sufficient for the drink
bool is_payment_complete(float totalPaid, float drinkPrice) {
	return totalPaid >= drinkPrice;
}

// ============================================
// Drink Purchase Processing
// ============================================

// Display the payment screen for a specific drink
void display_payment_screen(int drinkNumber, const char* drinkName, float drinkPrice, float totalPaid) {
	main_menu();
	textcolor(2); printf("\n\n!! Votre choix est '%s' -> Prix: %.2f EUR !!", drinkName, drinkPrice);
	textcolor(6); printf("\nDernier paiement => %.2f ", totalPaid);
	textcolor(6); printf("\nTotal pay\202 => %.2f", totalPaid);
	textcolor(3); printf("\nLe montant restant a payer => %.2f", drinkPrice - totalPaid);
	textcolor(7); 
}

// Display success screen after payment
void display_success_screen(float drinkPrice, float totalPaid) {
	main_menu();
	printf("\n\n");
	textcolor(2); printf("****************************************");
	printf("\n* Vous avez payer avec success, Merci! *");
	printf("\n****************************************");
	if(totalPaid - drinkPrice > 0){
		textcolor(3); printf("\nVoici le reste => %.2f EUR\n", totalPaid - drinkPrice);
	}
	textcolor(7);
}

// Handle payment collection until sufficient funds are provided
float process_payment(float drinkPrice) {
	float money = 0;
	float totalPaid = 0;
	bool isValueAcceptable = true;
	
	do {
		display_payment_screen(0, "", drinkPrice, totalPaid);
		textcolor(7); 
		printf("\n\nPayez s'il vous plait "); 
		textcolor(8); 
		printf("(Acceptable 0.10 EUR, 0.20 EUR, 0.50 EUR, 1 EUR ou 2 EUR) : "); 
		textcolor(7); 
		scanf("%f", &money);
		
		if(is_valid_coin(money)) {
			totalPaid += money;
			isValueAcceptable = true;
		} else {
			isValueAcceptable = false;
			textcolor(4); printf("!! Valeur inacceptable, Entrez une valeur valide !!");
			textcolor(7);
		}
	} while(!is_valid_coin(money) || !is_payment_complete(totalPaid, drinkPrice));
	
	return totalPaid;
}

// Get drink name and price based on drink number
void get_drink_info(int drinkNumber, char* drinkName, float* drinkPrice) {
	switch(drinkNumber) {
		case 1:
			strcpy(drinkName, "Caffe court");
			*drinkPrice = 0.4;
			break;
		case 2:
			strcpy(drinkName, "The a la Menthe");
			*drinkPrice = 0.5;
			break;
		case 3:
			strcpy(drinkName, "Chocolat Chaud");
			*drinkPrice = 0.6;
			break;
		case 4:
			strcpy(drinkName, "Cappuccino");
			*drinkPrice = 0.8;
			break;
	}
}

// Change administrator password
void change_admin_password(void) {
	system("cls");
	textcolor(3);
	printf("\n*****************************");
	printf("\n* Changement de mot de passe *");
	printf("\n*****************************");
	
	char currentPassword[50];
	char newPassword[50];
	char confirmPassword[50];
	char line[1000];
	char username[50];
	char password[50];
	
	// Read current credentials from file
	FILE *f = fopen("auth.txt", "r");
	if(f != NULL && fgets(line, sizeof(line), f) != NULL) {
		int i = 0;
		int j = 0;
		
		// Parse username
		while(i < strlen(line)) {
			if(line[i] == ',') {
				break;
			}
			username[i] = line[i];
			i++;
		}
		username[i] = '\0';
		
		// Parse password
		i++;
		j = 0;
		while(i < strlen(line)) {
			password[j] = line[i];
			i++;
			j++;
		}
		password[j] = '\0';
		
		fclose(f);
		
		// Clear input buffer from previous scanf
		int c;
		while ((c = getchar()) != '\n' && c != EOF);
		
		// Ask for current password to verify
		textcolor(7); printf("\nEntrez votre mot de passe actuel : ");
		gets(currentPassword);
		
		// Verify current password
		if(strcmp(currentPassword, password) != 0) {
			textcolor(4);
			printf("\n\nMot de passe actuel incorrect!");
			textcolor(7);
			printf("\nAppuyez sur une touche pour continuer...");
			getch();
			return;
		}
		
		// Ask for new password
		textcolor(7); printf("\nEntrez le nouveau mot de passe : ");
		gets(newPassword);
		
		// Ask for confirmation
		printf("Confirmez le nouveau mot de passe : ");
		gets(confirmPassword);
		
		// Check if passwords match
		if(strcmp(newPassword, confirmPassword) != 0) {
			textcolor(4);
			printf("\n\nLes mots de passe ne correspondent pas!");
			textcolor(7);
			printf("\nAppuyez sur une touche pour continuer...");
			getch();
			return;
		}
		
		// Update password in file
		f = fopen("auth.txt", "w");
		fprintf(f, "%s", username);
		fprintf(f, ",");
		fprintf(f, "%s", newPassword);
		fclose(f);
		
		textcolor(2);
		printf("\n\n*****************************");
		printf("\n* Mot de passe change! *");
		printf("\n*****************************");
		textcolor(7);
		printf("\nAppuyez sur une touche pour continuer...");
		getch();
	} else {
		textcolor(4);
		printf("\n\nErreur: Impossible de lire le fichier!");
		textcolor(7);
		printf("\nAppuyez sur une touche pour continuer...");
		getch();
	}
}

// Complete drink purchase transaction
void handle_drink_purchase(int drinkNumber) {
	char drinkName[30];
	float drinkPrice = 0;
	
	// Get drink information
	get_drink_info(drinkNumber, drinkName, &drinkPrice);
	
	// Process payment
	float totalPaid = process_payment(drinkPrice);
	
	// Display success screen
	display_success_screen(drinkPrice, totalPaid);
	
	// Update statistics
	statistics(drinkPrice, 0);
	
	// Wait for user acknowledgment
	textcolor(7); printf("\nAppuyez sur une touche pour continuer..."); getch();
}

// ============================================
// Administrator Access & Operations
// ============================================

// Handle complete administrator menu flow with loop
void handle_administrator_menu(void) {
	system("cls");
	
	char line[1000];
	char loginCharacters;
	char username[50];
	char password[50];
	
	// Check if admin credentials exist in auth.txt
	FILE *f = fopen("auth.txt", "r");
	if (f == NULL || fgets(line, sizeof(line), f) == NULL) {
		// File doesn't exist or is empty - register new admin
		fclose(f);
		
		textcolor(3);
		printf("\n*************************************************");
		printf("\n* Pas de compte administrateur, inscrivez-vous! *");
		printf("\n*************************************************");
		textcolor(7); printf("\nEntrez un nom d'utilisateur : ");
		int c;
		while ((c = getchar()) != '\n' && c != EOF);
		fgets(username, sizeof(username), stdin);
		username[strcspn(username, "\n")] = '\0';
		
		textcolor(7); printf("\nEntrez un mot de passe : ");
		
		int i = 0;
		while(loginCharacters != 13) {
			loginCharacters = getch(); printf("*");
			if (loginCharacters == 13) { // Enter key
		        break;
		    }
			password[i] = loginCharacters;
			i++;
		}
		password[i] = '\0';
		
		// Save credentials
		textcolor(2); printf("\n***************************");
		printf("\n* Inscription avec succes *");
		printf("\n***************************");
		f = fopen("auth.txt", "a");
		fprintf(f, "%s", username);
		fprintf(f, ",");
		fprintf(f, "%s", password);
		fclose(f);
		
		// Display admin menu after registration
		getch();
		admin_menu_loop();
	}
	else {
		// File exists - ask for login credentials
		char loginUsername[50];
		char loginPassword[50];
		int i = 0;
		int j = 0;
		
		// Parse username and password from file
		while(i < strlen(line)) {
			if(line[i] == ',') {
				break;
			}
			username[i] = line[i];
			i++;
		}
		username[i] = '\0';
		
		// Parse password
		i++;
		j = 0;
		while(i < strlen(line)) {
			password[j] = line[i];
			i++;
			j++;
		}
		password[j] = '\0';
		
		// Login screen
		textcolor(3);
		printf("\n*************************************");
		printf("\n* Se connectez vous au espace admin *");
		printf("\n*************************************");
		
		// Get username
		textcolor(7); printf("\nEntrez votre nom d'utilisateur : ");
		int c;
		while ((c = getchar()) != '\n' && c != EOF);
		fgets(loginUsername, sizeof(loginUsername), stdin);
		loginUsername[strcspn(loginUsername, "\n")] = '\0';
		
		// Get password
		printf("\nEntrez votre mot de passe : ");
		gets(loginPassword);
		
		// Verify credentials
		if(strcmp(loginUsername, username) == 0 && strcmp(loginPassword, password) == 0) {
			textcolor(2); printf("\n\nConnexion reussie!");
			for(int i=0; i<=1000000000; i++) {
				if(i == 330000000 || i == 660000000 || i == 990000000) {
					printf(".");
				}
			}
			
			// Display admin menu loop
			admin_menu_loop();
		}
		else {
			textcolor(4); printf("\n\nIdentifiants incorrects!!");
			getch();
		}
	}
	fclose(f);
}

// Loop for administrator menu - allows multiple operations
void admin_menu_loop(void) {
	int choice = -1;
	
	// Loop until admin chooses to return to main menu (choice = 0)
	do {
		administrator_menu();
		
		// Get valid choice from admin
		do {
			if((choice < 0 || choice > 4)) {
				textcolor(4); printf("!! Entrez un choix valide !!");
				textcolor(7); printf("\n\nSaisissez votre choix : ");
			} else {
				textcolor(7); printf("Saisissez votre choix : ");
			}
			scanf("%d", &choice);
		} while((choice < 0 || choice > 4));
		
		// Handle admin choice
		switch(choice) {
			case 0:
				// Return to main menu
				textcolor(2); printf("\nRetour au menu principal...");
				getch();
				break;
			case 1:
				// Display total revenue
				textcolor(2);
				printf("\n*********************************");
				printf("\n* Chiffre d'affaire => %.2f EUR *", statistics(0, 1));
				printf("\n*********************************");
				textcolor(7);
				printf("\nAppuyez sur une touche pour continuer...");
				getch();
				break;
			case 2:
				// Display total drinks sold
				textcolor(2);
				printf("\n****************************");
				printf("\n* Quantites vendues => %.0f *", statistics(0, 2));
				printf("\n****************************");
				textcolor(7);
				printf("\nAppuyez sur une touche pour continuer...");
				getch();
				break;
			case 3:
				// Account management - change password
				change_admin_password();
				break;
			case 4:
				// Reset machine (clear statistics)
				textcolor(7);
				printf("\n\nReinitalisation de la machine en cours...");
				remove("vente.dat");
				textcolor(2);
				printf("\nReinitialisation complete!");
				textcolor(7);
				printf("\nAppuyez sur une touche pour continuer...");
				getch();
				break;
		}
	} while(choice != 0);
}

// ============================================
// Statistics Management
// ============================================

// Update and retrieve vending machine statistics
float statistics(float drinkPrice, int adminChoice) {
	// Statistics structure to store sales data
	struct statistics {
		float soldQte;   // Quantity sold
		float income;    // Total revenue
	};
	
	statistics s;
	FILE *f = fopen("vente.dat", "r");
	
	// Case 1: Admin wants to see total revenue
	if(adminChoice == 1) {
		fread(&s, sizeof(s), 1, f);
		fclose(f);
		return s.income;
	}
	// Case 2: Admin wants to see quantity sold
	else if(adminChoice == 2) {
		fread(&s, sizeof(s), 1, f);
		fclose(f);
		return s.soldQte;
	}
	// Case 0: Update statistics after a purchase
	else {
		if (f == NULL || fread(&s, sizeof(s), 1, f) != 1) {
			// File doesn't exist or is empty - create new entry
			fclose(f);
			f = fopen("vente.dat", "a");
			s.soldQte = 1;
			s.income = drinkPrice;
			fwrite(&s, sizeof(s), 1, f);
			fclose(f);
		} else {
			// File exists - update existing data
			fread(&s, sizeof(s), 1, f);
			s.soldQte++;
			s.income += drinkPrice;
			
			// Create temporary file with updated data
			FILE *g = fopen("venteTemp.dat", "a");
			fwrite(&s, sizeof(s), 1, g);
			fclose(g);
			
			// Replace old file with updated file
			fclose(f);
			remove("vente.dat");
			rename("venteTemp.dat", "vente.dat");
		}
		return 0;
	}
}

