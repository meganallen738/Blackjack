#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#ifdef _WIN32
#include <windows.h>
#endif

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
 *@brief Our B-Level work! Shuffle the deck using the Fisher-Yates algorithm.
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
 */
void printPlayerCards(int playerCards, char* playerHand[]) {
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
}

/**
 * @brief Print the dealer's cards, optionally hiding the first one.
 * @param dealerCards The number of cards that the dealer has.
 * @param dealerHand An array of the dealer's cards.
 * @param hideFirstCard Whether or not to hide the first card.
 */
void printDealersCards(int dealerCards, char* dealerHand[], int hideFirstCard) {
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
    printf("\n");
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
 */
void dealerTurnLogic(
    int* dealerCount, char* dealerHand[], int* dealerAces, int* dealerCards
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
        printf("Dealer drew: \n");
        printf("  _____  \n");
        printf(" |     | \n");
        printf("   %s  \n", dealerHand[*dealerCards - 1]);
        printf(" |_____|\n");
        printf("\nDealer's Total: %d\n", *dealerCount);
        printf(
            "=================================================================="
            "==\n"
        );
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
                printf("How much do you want to bet? ");
                scanf(" %d", &sideBet);
                if (sideBet < 0) {
                    printf("Amount must be positive!\n");
                    sideBet = -1;
                } else if (sideBet > *chipCount - playerBet) {
                    printf(
                        "You don't have enough chips for that bet (%d)!\n",
                        *chipCount
                    );
                    sideBet = -1;
                } else if (sideBet > playerBet / 2) {
                    printf(
                        "You can bet at most half of your original wager "
                        "(%d)!\n",
                        playerBet
                    );
                    sideBet = -1;
                }
            } while (sideBet < 0); // sideBet is also set to -1 when invalid, so
                                   // we just check if it's negative.

            printf("Checking for dealer blackjack...\n");
            if ((getCardValue(dealerHand[0]) + getCardValue(dealerHand[1])) ==
                21) {
                printf(
                    "The dealer had blackjack and you won the insurance bet!\n"
                );
                *chipCount += sideBet;
            } else {
                printf(
                    "The dealer did not have blackjack and you lost the "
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
        printf("\nDealer Busts!\n\nYou Win!\n\n");
        printf("Chip Count: %d\n\n", *chipCount);
        printf(
            "=================================================================="
            "==\n"
        );
    } else if (dealerCount > playerCount) {
        (*chipCount) -= playerBet;
        (*losses) += 1;
        printf("\nDealer Wins!\n\nYou Lose!\n\n");
        printf("Chip Count: %d\n\n", *chipCount);
        printf(
            "=================================================================="
            "==\n"
        );
    } else if (playerCount > dealerCount) {
        (*chipCount) += playerBet;
        (*wins) += 1;
        printf("\nYou Win!\n\n");
        printf("Chip Count: %d\n\n", *chipCount);
        printf(
            "=================================================================="
            "==\n"
        );
    } else {
        printf("\nPush, no winner!\n\n");
        printf("Chip Count: %d\n\n", *chipCount);
        printf(
            "=================================================================="
            "==\n"
        );
    }
}

void generateScorecard(int gamesPlayed, int wins, int losses, int chipCount) {
    FILE* file;
    file = fopen("scorecard.txt", "w");

    if (file == NULL) {
        printf("Error creating file.\n");
        return;
    }

    fprintf(file, "Games played: %d\n", gamesPlayed);
    fprintf(file, "Wins: %d\n", wins);
    fprintf(file, "Losses: %d\n", losses);
    fprintf(file, "Remaining Chips: %d\n", chipCount);
    fclose(file);
}

/**
 * @brief Play a hand of blackjack, updating the chip count based on the bet.
 * @param chipCount A pointer to the variable which holds how many chips the
 * player has.
 * @param playerBet The number of chips that the player is betting.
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

    printf(
        "====================================================================\n"
    );
    printf("Player's Hand: \n");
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

    printPlayerCards(playerCards, playerHand);
    printf("\n");
    printf("Player's Total: %d\n", playerCount);
    printf(
        "====================================================================\n"
    );
    dealerCountHiddenCard += getCardValue(dealerHand[1]);
    printf("Dealer's Hand: \n");
    printDealersCards(dealerCards, dealerHand, 1);
    printf("\n");
    printf("Dealer's Total: %d\n", dealerCountHiddenCard);
    printf(
        "====================================================================\n"
    );
    insurance(
        dealerHand, playerBet, chipCount
    ); // Insurance will modify the chip count based on the side bet.

    if (playerCount == 21) {
        printf("\nBlackjack!\n\n");
        printf("Checking for dealer Blackjack...\n\n");
        printf(
            "=================================================================="
            "==\n"
        );
        printf("Dealer's Hand:\n");
        printDealersCards(dealerCards, dealerHand, 0);
        printf("\n");
        printf("Dealer's Total: %d\n", dealerCount);
        printf(
            "=================================================================="
            "==\n"
        );
        if (dealerCount != 21) {
            (*chipCount) += playerBet;
            wins += 1;
            printf("\nYou Win!\n\n");
            printf("Chip Count: %d\n\n", *chipCount);
            printf(
                "=============================================================="
                "======\n"
            );
            return 0;
        } else if (dealerCount < 21) {
            printf("\nPush. Better Luck Next time.\n\n");
            printf("Chip Count: %d\n\n", *chipCount);
            printf(
                "=============================================================="
                "======\n"
            );
            return 0;
        }
    }

    int didDoubleDown = 0;
    if ((playerCount == 9 || playerCount == 10 || playerCount == 11) &&
        (playerBet * 2) <= *chipCount) {
        char doubleDownChoice = 'y';
        printf(
            "On this hand you should double down!\n\nDo you want to double "
            "your bet and receive one more card! (Y/N): "
        );
        scanf(" %c", &doubleDownChoice);
        if (doubleDownChoice == 'y' || doubleDownChoice == 'Y') {
            didDoubleDown = 1;
            playerBet *= 2;
            doubleDown(&playerCards, playerHand, &playerCount, &playerAces);
            printf("\nYou doubled down!\n");
            printf("\nYour bet for this hand is now %d chips!\n", playerBet);
            printf(
                "=============================================================="
                "======\n"
            );
            printf("Player's Hand:\n");
            printPlayerCards(playerCards, playerHand);
            printf("\nPlayer's Total: %d\n", playerCount);
            printf(
                "=============================================================="
                "======\n"
            );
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
        printf("\n");
        printf(
            "=================================================================="
            "==\n"
        );
        printf("Player's Hand: \n");
        printPlayerCards(playerCards, playerHand);
        printf("\nPlayer's New Total: %d\n", playerCount);
        printf(
            "=================================================================="
            "==\n"
        );

        if (playerCount > 21) {
            (*chipCount) -= playerBet;
            losses += 1;
            printf("\nBUST!\n\nDealer Wins. Better luck next time.\n\n");
            printf("Chip Count: %d\n\n", *chipCount);
            printf(
                "=============================================================="
                "======\n"
            );
            break;
        } else if (playerCount == 21) {
            printf("\n21!\n\n");
            printf(
                "It's the dealer's turn now.\n\nRevealing their hidden "
                "card...\n\n"
            );
            printf(
                "=============================================================="
                "======\n"
            );
            printf("Dealer's Hand:\n");
            printDealersCards(dealerCards, dealerHand, 0);
            printf("\n");
            printf("Dealer's Total: %d\n", dealerCount);
            printf(
                "=============================================================="
                "======\n"
            );
            dealerTurnLogic(
                &dealerCount, dealerHand, &dealerAces, &dealerCards
            );
            determineWinner(
                playerCount, dealerCount, chipCount, playerBet, wins, losses
            );
            break;
        }

        printf("\nNow would you like to HIT or STAND? ");
        scanf("%7s", decision);
    }
    if (strcmp(decision, "STAND") == 0 || strcmp(decision, "stand") == 0) {
        printf(
            "\nIt's the dealer's turn now.\n\nRevealing their hidden "
            "card...\n\n"
        );
        printf(
            "=================================================================="
            "==\n"
        );
        printf("Dealer's Hand:\n");
        printDealersCards(dealerCards, dealerHand, 0);
        printf("\nDealer's Total: %d\n", dealerCount);
        printf(
            "=================================================================="
            "==\n"
        );
        dealerTurnLogic(&dealerCount, dealerHand, &dealerAces, &dealerCards);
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

// Set console output to UTF-8 so Unicode characters (♠ ♥ ♦ ♣) display correctly
// LINK
// https://stackoverflow.com/questions/10882277/properly-print-utf8-characters-in-windows-console
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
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
    printf("\n\nStarting Chip Count: %d\n\n", chipCount);

    do {
        printf(
            "=================================================================="
            "==\n\n"
        );
        printf(
            "Time to place your bet. Keep in mind, payouts for each win are "
            "1:1.\n\n"
        );
        printf("Please enter the amount of your bet: ");
        scanf("%d", &playerBet);
        while (playerBet > chipCount) {
            printf(
                "\nYou cannot bet more chips than you have. You currently have "
                "%d chips.\nPlease enter a valid amount: ",
                chipCount
            );
            scanf("%d", &playerBet);
        }
        printf(
            "\n================================================================"
            "====\n"
        );
        printf("Dealing your hand now. Good Luck!\n");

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
            printf(
                "\nYou ran out of chips!\n\nThanks for playing, and better "
                "luck next time!\n\n"
            );
            printf("Total wins: %d\n", wins);
            printf("Total losses: %d\n", losses);
            printf("Games played: %d\n", gamesPlayed);
            generateScorecard(gamesPlayed, wins, losses, chipCount);
            printf(
                "=============================================================="
                "======\n"
            );
            break;
        }
    } while (playAgain == 'Y' || playAgain == 'y');

    if (playAgain == 'N' || playAgain == 'n') {
        printf(
            "=================================================================="
            "==\n"
        );
        printf("\nThanks for playing!\n\nRemaining chips: %d\n\n", chipCount);
        printf("Total wins: %d\n", wins);
        printf("Total losses: %d\n", losses);
        printf("Games played: %d\n", gamesPlayed);
        generateScorecard(gamesPlayed, wins, losses, chipCount);
        printf(
            "=================================================================="
            "==\n"
        );
    }

    return 0;
}
