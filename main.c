#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Cross-platform macro for pausing execution for a specified
// number of milliseconds.
// LINK https://www.geeksforgeeks.org/c/sleep-function-in-c/
#ifdef _WIN32
#include <windows.h>
#define SLEEP_MS(ms)                                                           \
    do {                                                                       \
        fflush(stdout);                                                        \
        Sleep(ms);                                                             \
    } while (false);

#else
#include <unistd.h>
#define SLEEP_MS(ms)                                                           \
    do {                                                                       \
        fflush(stdout);                                                        \
        usleep((ms) * 1000);                                                   \
    } while (false);
#endif

/**
 * @brief Clears the terminal screen, removes scrollback history and moves the
 * cursor to the top-left corner using ANSI escape sequences
 *
 * LINK https://gist.github.com/fnky/458719343aabd01cfb17a3a4f7296797
 */
void clearTerminal(void) {
    fputs("\033[2J\033[3J\033[1;1H", stdout);
    fflush(stdout);
}

char* cardDeck[52];
int cardCount = 0;
char* ranks[13] = {
    "A", "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K"
};
int values[13] = {11, 2, 3, 4, 5, 6, 7, 8, 9, 10, 10, 10, 10};
char* suits[4] = {"♥", "♠", "♣", "♦"};

/**
 * @brief Calculate the value of a given card.
 * @param card The card for which to find the value.
 * @return An integer representing the value of the card. Will always return 11
 * for aces!
 */
int getCardValue(char* card) {
    for (int i = 0; i < 13; i++) {
        if (ranks[i][0] == card[0]) {
            return values[i];
        }
    }
    return 0;
}
/**
 *@brief Shuffle the deck using the Fisher-Yates algorithm.
 *@param deck An array that points to the card text.
 *@param The number of cards in the deck.
 */
void deckshuffle(char* deck[], int size) {
    for (int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        char* temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}
/**
 * @brief Draw the next card from the shuffled deck.
 * @return A pointer to the drawn card.
 */
char* drawCard(void) {
    if (cardCount >= 52) {
        deckshuffle(cardDeck, 52);
        cardCount = 0;
    }
    char* card = cardDeck[cardCount];
    cardCount++;
    return card;
}

/**
 * @brief Print the player's cards
 * @param playerCards The number of cards in the player's hand
 * @param playerHand An array of the player's cards
 * @param playerCount The total value of the player's cards
 */
void printPlayerCards(int playerCards, char* playerHand[], int playerCount) {
    printf("Player's Hand: \n");
    for (int i = 0; i < playerCards; i++) {
        printf("  _____   ");
    }
    printf("\n");
    for (int i = 0; i < playerCards; i++) {
        printf(" |     |  ");
    }
    printf("\n");
    for (int i = 0; i < playerCards; i++) {
        printf("   %s    ", playerHand[i]);
    }
    printf("\n");
    for (int i = 0; i < playerCards; i++) {
        printf(" |_____|  ");
    }
    printf("\n");
    printf("\n");
    printf("Player's Total: %d\n\n", playerCount);
    printf(
        "====================================================================\n"
    );
}

/**
 * @brief Print the dealer's cards, optionally hiding the first one.
 * @param dealerCards The number of cards that the dealer has.
 * @param dealerHand An array of the dealer's cards.
 * @param hideFirstCard Whether or not to hide the first card.
 * @param dealerCount Total value of the dealer's cards when all cards are shown
 * @param dealerCountHiddenCard Total value of the dealer's cards when the first
 * card is hidden
 */
void printDealersCards(
    int dealerCards, char* dealerHand[], int hideFirstCard, int dealerCount,
    int dealerCountHiddenCard
) {
    printf(
        "=================================================================="
        "==\n\n"
    );
    printf("Dealer's Hand:\n");
    for (int i = 0; i < dealerCards; i++) {
        printf("  _____   ");
    }
    printf("\n");
    for (int i = 0; i < dealerCards; i++) {
        printf(" |     |  ");
    }
    printf("\n");
    for (int i = 0; i < dealerCards; i++) {
        if (hideFirstCard && i == 0) {
            printf("   ???    ");
        } else {
            printf("   %s    ", dealerHand[i]);
        }
    }
    printf("\n");
    for (int i = 0; i < dealerCards; i++) {
        printf(" |_____|  ");
    }
    printf("\n\n");
    if (hideFirstCard) {
        printf("Dealer's Total: %d\n\n", dealerCountHiddenCard);
    } else {
        printf("Dealer's Total: %d\n\n", dealerCount);
    }
    printf(
        "=================================================================="
        "==\n\n"
    );
}

/**
 * @brief Handle the logic for when a player doubles down.
 * @param playerCards A pointer to the number of cards in the player's hand.
 * Will be modified.
 * @param playerHand An array of the player's cards. Will be modified.
 * @param playerCount A pointer to the player's total card value. Will be
 * modified.
 * @param playerAces A pointer to the number of aces in the player's hand. Will
 * be modified.
 */
void doubleDown(
    int* playerCards, char* playerHand[], int* playerCount, int* playerAces
) {
    playerHand[*playerCards] = drawCard();
    int val = getCardValue(playerHand[*playerCards]);
    *playerCount += val;
    if (val == 11) {
        (*playerAces)++;
    }
    if (*playerCount > 21 && *playerAces > 0) {
        // If a player goes over and the ace is currently valued at 11, go down
        // to 1.
        *playerCount -= 10;
        (*playerAces)--;
    }
    (*playerCards)++;
}

/**
 * @brief Handle the logic for the dealer's turn.
 * @param dealerCount A pointer to the dealer's total card value. Will be
 * modified.
 * @param dealerHand An array of the dealer's cards. Will be modified.
 * @param dealerAces A pointer to the number of aces in the dealer's hand. Will
 * be modified.
 * @param dealerCards A pointer to the number of cards in the dealer's hand.
 * Will be modified.
 * @param dealerCountHiddenCard Total value of the dealer's cards when the first
 * card is hidden
 */
void dealerTurnLogic(
    int* dealerCount, char* dealerHand[], int* dealerAces, int* dealerCards,
    int dealerCountHiddenCard
) {
    while (*dealerCount < 17) {
        dealerHand[*dealerCards] = drawCard();
        (*dealerCards)++;
        if (getCardValue(dealerHand[*dealerCards - 1]) == 11) {
            (*dealerAces)++;
        }
        *dealerCount += getCardValue(dealerHand[*dealerCards - 1]);
        if (*dealerCount > 21 && *dealerAces > 0) {
            *dealerCount -= 10;
            (*dealerAces)--;
        }
        printf("                      Dealer will draw... \n");
        SLEEP_MS(1000);
        clearTerminal();
        printDealersCards(
            *dealerCards, dealerHand, 0, *dealerCount, dealerCountHiddenCard
        );
        SLEEP_MS(1000);
    }
}

/**
 * @brief Handle the insurance side-bet logic
 * @param dealerHand An array of length 2 with the dealers cards
 * @param playerBet The amount that the player originally bet on the hand.
 * @param chipCount The number of chips that the player has. Will be modified.
 */
void insurance(char* dealerHand[], int playerBet, int* chipCount) {
    if (dealerHand[1][0] == 'A') {
        // If the visible dealer card is an ace, open an insurance side-bet.
        int sideBet = 0;
        char doSideBet;
        printf("Would you like to place an insurance side-bet? (y/N): ");
        scanf(" %c", &doSideBet);
        if (doSideBet == 'y' || doSideBet == 'Y') {
            do {
                printf("\nHow much do you want to bet? ");
                scanf(" %d", &sideBet);
                if (sideBet < 0) {
                    printf("\nAmount must be positive!\n");
                    sideBet = -1;
                } else if (sideBet > *chipCount - playerBet) {
                    printf(
                        "\nYou don't have enough chips for that bet (%d)!\n",
                        *chipCount
                    );
                    sideBet = -1;
                } else if (sideBet > playerBet / 2) {
                    printf(
                        "\nYou can bet at most half of your original wager "
                        "(%d)!\n",
                        playerBet
                    );
                    sideBet = -1;
                }
            } while (sideBet < 0); // sideBet is also set to -1 when invalid, so
                                   // we just check if it's negative.

            printf("\nChecking for dealer blackjack...\n");
            if ((getCardValue(dealerHand[0]) + getCardValue(dealerHand[1])) ==
                21) {
                printf(
                    "\nThe dealer had blackjack and you won the insurance "
                    "bet!\n"
                );
                *chipCount += sideBet;
            } else {
                printf(
                    "\nThe dealer did not have blackjack and you lost the "
                    "insurance bet.\n"
                );
                *chipCount -= sideBet;
            }
        } else {
            return;
        }
    }

    return;
}

int determineWinner(
    int playerCount, int dealerCount, int* chipCount, int playerBet, int* wins,
    int* losses
) {
    if (dealerCount > 21) {
        (*chipCount) += playerBet;
        (*wins) += 1;
        SLEEP_MS(1000);
        printf("\nDealer Busts!\n\nYou Win!\n\n");
        printf("Chip Count: %d\n\n", *chipCount);
    } else if (dealerCount > playerCount) {
        (*chipCount) -= playerBet;
        (*losses) += 1;
        SLEEP_MS(1000);
        printf("\nDealer Wins!\n\nYou Lose!\n\n");
        printf("Chip Count: %d\n\n", *chipCount);
    } else if (playerCount > dealerCount) {
        (*chipCount) += playerBet;
        (*wins) += 1;
        SLEEP_MS(1000);
        printf("\nYou Win!\n\n");
        printf("Chip Count: %d\n\n", *chipCount);
    } else {
        SLEEP_MS(1000);
        printf("\nPush, no winner!\n\n");
        printf("Chip Count: %d\n\n", *chipCount);
    }
}

/**
 * @brief Creates a scorecard file to hold cumulative game statistics if file
 * does not yet exist.
 */

void initializeScorecard(void) {
    FILE* file = fopen("scorecard.txt", "r");

    if (file != NULL) {
        fclose(file);
        return;
    }

    file = fopen("scorecard.txt", "w");

    if (file == NULL) {
        printf("Error creating scorecard.\n");
        return;
    }
    fprintf(file, "-----Player Stats-----\n");
    fprintf(file, "Wins: 0\n");
    fprintf(file, "Losses: 0\n");
    fprintf(file, "Games Played: 0\n");

    fclose(file);
}
/**
 * @brief Updates scorecard file with cumulative game statistics
 *
 * Reads existing career states from "scorecard.txt",
 * adds the current session's stats to the totals, and
 * overwrites the file with the updated figures.
 * @param gamesPlayed Pointer to the number of games played in the current
 * session
 * @param wins Pointer to the number of wins in the current session
 * @param losses Pointer to the number of losses in the current session
 */

void updateScorecard(int* gamesPlayed, int* wins, int* losses) {
    int careerWins = 0;
    int careerLosses = 0;
    int careerGamesPlayed = 0;

    FILE* file = fopen("scorecard.txt", "r");
    if (file == NULL) {
        printf("Error, could not open file.\n");
        return;
    }

    if (file != NULL) {

        char line[256];
        while (fgets(line, sizeof(line), file)) {
            sscanf(line, "Wins: %d", &careerWins);
            sscanf(line, "Losses: %d", &careerLosses);
            sscanf(line, "Games Played: %d", &careerGamesPlayed);
        }
        fclose(file);
    }

    careerWins += (*wins);
    careerLosses += (*losses);
    careerGamesPlayed += (*gamesPlayed);

    file = fopen("scorecard.txt", "w");
    if (file != NULL) {
        fprintf(file, "-----Player Stats-----\n");
        fprintf(file, "Wins: %d\n", careerWins);
        fprintf(file, "Losses: %d\n", careerLosses);
        fprintf(file, "Games Played: %d\n", careerGamesPlayed);
        fclose(file);
    }
}

/**
 * @brief Play a hand of blackjack, updating the chip count based on the bet.
 * @param chipCount A pointer to the variable which holds how many chips the
 * player has.
 * @param playerBet The number of chips that the player is betting.
 * @param wins A pointer to the number of wins in the current session. Will be
 * modified.
 * @param losses A pointer to the number of losses in the current session. Will
 * be modified.
 */
int playBlackjack(int* chipCount, int playerBet, int* wins, int* losses) {
    // Initialize the random number generator for unique games.
    int deckIndex = 0;
    cardCount = 0;
    // Generate the deck.
    for (int suit = 0; suit < 4; suit++) {
        for (int card = 0; card < 13; card++) {
            char* text = (char*)malloc(sizeof(char) * 16);
            sprintf(text, "%s %s", ranks[card], suits[suit]);
            cardDeck[deckIndex] = text;
            deckIndex++;
        }
    }
    deckshuffle(cardDeck, 52);

    char* playerHand[10];
    int playerCount = 0;
    int playerCards = 0;
    int playerAces =
        0; // The number of aces is used to calculate the total for soft aces.
    char* dealerHand[10];
    int dealerCount = 0;
    int dealerCountHiddenCard = 0;
    int dealerCards = 0;
    int dealerAces = 0;

    // Deal 2 cards to player.
    for (int i = 0; i < 2; i++) {
        playerHand[playerCards] = drawCard();
        int val = getCardValue(playerHand[playerCards]);
        playerCount += val;
        if (val == 11)
            playerAces++;
        playerCards++;
    }
    if (playerCount > 21 && playerAces > 0) {
        playerCount -= 10;
        playerAces--;
    }
    // Deal 2 cards to dealer.
    for (int i = 0; i < 2; i++) {
        dealerHand[dealerCards] = drawCard();
        if (dealerHand[dealerCards][0] == 'A')
            dealerAces++;
        dealerCards++;
        dealerCount += getCardValue(dealerHand[i]);
    }

    if (dealerCount > 21 && dealerAces > 0) {
        dealerCount -= 10;
        dealerAces--;
    }

    dealerCountHiddenCard += getCardValue(dealerHand[1]);
    clearTerminal();
    printDealersCards(
        dealerCards, dealerHand, 1, dealerCount, dealerCountHiddenCard
    );
    printPlayerCards(playerCards, playerHand, playerCount);

    insurance(
        dealerHand, playerBet, chipCount
    ); // Insurance will modify the chip count based on the side bet.

    if (playerCount == 21) {
        SLEEP_MS(2000);
        clearTerminal();
        printf("\nYou have Blackjack!\n\n");
        SLEEP_MS(2000);
        printf("Checking for dealer Blackjack...\n\n");
        SLEEP_MS(2000);
        clearTerminal();
        printDealersCards(
            dealerCards, dealerHand, 0, dealerCount, dealerCountHiddenCard
        );
        printPlayerCards(playerCards, playerHand, playerCount);

        if (dealerCount != 21) {
            (*chipCount) += playerBet;
            wins += 1;
            SLEEP_MS(1000);
            printf("\nYou Win!\n\n");
            printf("Chip Count: %d\n\n", *chipCount);
            return 0;
        } else if (dealerCount < 21) {
            SLEEP_MS(1000);
            printf("\nPush. Better Luck Next time.\n\n");
            printf("Chip Count: %d\n\n", *chipCount);
            return 0;
        }
    }

    int didDoubleDown = 0;
    if ((playerCount == 9 || playerCount == 10 || playerCount == 11) &&
        (playerBet * 2) <= *chipCount) {
        char doubleDownChoice = 'y';
        printf(
            "On this hand you should double down!\n\n"
            "Your current bet is %d chips.\n\n"
            "Do you want to double your bet and receive one more card? (Y/N): ",
            playerBet
        );
        scanf(" %c", &doubleDownChoice);
        if (doubleDownChoice == 'y' || doubleDownChoice == 'Y') {
            didDoubleDown = 1;
            playerBet *= 2;
            doubleDown(&playerCards, playerHand, &playerCount, &playerAces);
            clearTerminal();
            printf("\nYou doubled down!\n");
            printf("\nYour bet for this hand is now %d chips!\n", playerBet);
            printDealersCards(
                dealerCards, dealerHand, 1, dealerCount, dealerCountHiddenCard
            );
            printPlayerCards(playerCards, playerHand, playerCount);
            SLEEP_MS(2000);
        } else {
            printf("\nIt's your turn!\n\nDo you want to HIT or STAND? ");
        }
    } else {
        printf("\nIt's your turn!\n\nDo you want to HIT or STAND? ");
    }

    char decision[8];
    if (didDoubleDown) {
        strcpy(decision, "STAND");
    } else {
        scanf("%7s", decision);
    }

    while (strcmp(decision, "HIT") == 0 || strcmp(decision, "hit") == 0) {
        playerHand[playerCards] = drawCard();
        int val = getCardValue(playerHand[playerCards]);
        playerCount += val;
        if (val == 11) {
            playerAces++;
        }
        if (playerCount > 21 && playerAces > 0) {
            // If a player goes over and the ace is currently valued at 11, go
            // down to 1.
            playerCount -= 10;
            playerAces--;
        }
        playerCards++;
        clearTerminal();
        printf("\n");
        printf("Drawing card...\n\n");
        SLEEP_MS(1000);
        printDealersCards(
            dealerCards, dealerHand, 1, dealerCount, dealerCountHiddenCard
        );
        printPlayerCards(playerCards, playerHand, playerCount);

        if (playerCount > 21) {
            (*chipCount) -= playerBet;
            (*losses) += 1;
            SLEEP_MS(1000);
            printf("\nBUST!\n\nDealer Wins. Better luck next time.\n\n");
            printf("Chip Count: %d\n\n", *chipCount);
            break;
        } else if (playerCount == 21) {
            clearTerminal();
            printf("\n21!\n\n");
            fflush(stdout);
            SLEEP_MS(1000);
            printf(
                "It's the dealer's turn now.\n\nRevealing their hidden "
                "card...\n\n"
            );
            SLEEP_MS(1000);
            clearTerminal();
            printDealersCards(
                dealerCards, dealerHand, 0, dealerCount, dealerCountHiddenCard
            );
            SLEEP_MS(1000);
            dealerTurnLogic(
                &dealerCount, dealerHand, &dealerAces, &dealerCards, 0
            );
            printPlayerCards(playerCards, playerHand, playerCount);
            determineWinner(
                playerCount, dealerCount, chipCount, playerBet, wins, losses
            );
            break;
        }

        printf("\nNow would you like to HIT or STAND? ");
        scanf("%7s", decision);
    }
    if (strcmp(decision, "STAND") == 0 || strcmp(decision, "stand") == 0) {
        clearTerminal();
        printf(
            "\nIt's the dealer's turn now.\n\nRevealing their hidden "
            "card...\n\n"
        );
        SLEEP_MS(1000);
        printDealersCards(
            dealerCards, dealerHand, 0, dealerCount, dealerCountHiddenCard
        );
        printPlayerCards(playerCards, playerHand, playerCount);
        SLEEP_MS(1000);
        dealerTurnLogic(&dealerCount, dealerHand, &dealerAces, &dealerCards, 0);
        if (dealerCards > 2) {
            printPlayerCards(playerCards, playerHand, playerCount);
        }
        determineWinner(
            playerCount, dealerCount, chipCount, playerBet, wins, losses
        );
    }
    return 0;
}

int main(void) {
    char playAgain = 'y';
    int chipCount;
    int playerBet;
    int gamesPlayed = 0;
    int wins = 0;
    int losses = 0;
    srand(time(NULL));
    initializeScorecard();

// Set console output to UTF-8 so Unicode characters (♠ ♥ ♦ ♣) display correctly
// LINK
// https://stackoverflow.com/questions/10882277/properly-print-utf8-characters-in-windows-console
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    clearTerminal();

    printf(
        "====================================================================\n"
        "                    ♠ ♥ ♦ ♣  BLACKJACK  ♠ ♥ ♦ ♣                     \n"
        "====================================================================\n"
        "\n"
        "           .---------. .---------. .---------. .---------.          \n"
        "           |A        | |K        | |Q        | |J        |          \n"
        "           | ♠       | | ♥       | | ♦       | | ♣       |          \n"
        "           |         | |         | |         | |         |          \n"
        "           |    ♠    | |    ♥    | |    ♦    | |    ♣    |          \n"
        "           |         | |         | |         | |         |          \n"
        "           |       ♠ | |       ♥ | |       ♦ | |       ♣ |          \n"
        "           |        A| |        K| |        Q| |        J|          \n"
        "           '---------' '---------' '---------' '---------'          \n"
        "\n"
        "     Welcome to the hottest table in town! Tonight you face the     \n"
        "     dealer in a classic game of Blackjack. Your goal is simple:    \n"
        "    build a hand closer to 21 than the dealer without going over.   \n"
        "\n"
        "    Hit to draw another card, or Stand to keep your current hand.   \n"
        "      Get Blackjack, beat the dealer, and walk away a winner!       \n"
        "\n"
        "                    Place your bets... Good luck!                   \n"
        "\n"
        "====================================================================\n"
        "\n"
        "Enter the amount you would like to buy-in for: $"
    );
    scanf("%d", &chipCount);
    clearTerminal();
    printf("\n\nStarting Chip Count: %d\n\n", chipCount);

    do {
        clearTerminal();
        printf(
            "Time to place your bet. \n\nKeep in mind, payouts for each win "
            "are "
            "1:1.\n\n"
        );
        printf("Chip Count: %d\n\n", chipCount);
        printf("Please enter the amount of your bet: ");
        scanf("%d", &playerBet);
        while (playerBet > chipCount) {
            clearTerminal();
            printf(
                "\nYou cannot bet more chips than you have. You currently have "
                "%d chips.\n\nPlease enter a valid amount: ",
                chipCount
            );
            scanf("%d", &playerBet);
        }
        clearTerminal();
        printf("\n");
        printf("Dealing your hand now. Good Luck!");
        SLEEP_MS(2000);

        // Pass a pointer to the chip count so that it can be modified from the
        // main function.
        gamesPlayed += 1;
        playBlackjack(&chipCount, playerBet, &wins, &losses);
        // Free memory for all 52 cards.
        for (int i = 0; i < 52; i++) {
            free(cardDeck[i]);
            cardDeck[i] = NULL;
        }
        if (chipCount > 0) {
            printf("Do you want to play again (Y/N)? ");
            scanf(" %c", &playAgain);
        } else {
            clearTerminal();
            printf(
                "\nYou ran out of chips!\n\nThanks for playing, and better "
                "luck next time!\n\n"
            );
            printf("Total wins: %d\n\n", wins);
            printf("Total losses: %d\n\n", losses);
            printf("Games played: %d\n\n", gamesPlayed);
            updateScorecard(&gamesPlayed, &wins, &losses);
            break;
        }
    } while (playAgain == 'Y' || playAgain == 'y');

    if (playAgain == 'N' || playAgain == 'n') {
        clearTerminal();
        printf("\nThanks for playing!\n\nRemaining chips: %d\n\n", chipCount);
        printf("Total wins: %d\n\n", wins);
        printf("Total losses: %d\n\n", losses);
        printf("Games played: %d\n\n", gamesPlayed);
        updateScorecard(&gamesPlayed, &wins, &losses);
    }

    return 0;
}
