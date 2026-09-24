/*
START

Create/Shuffle Deck
Deal 2 cards to player
Deal 2 cards to dealer

PLAYER TURN
Reveal player cards 
Reveal one dealer card 

IF player hand = 21 THEN 
    reveal dealer hidden card
    
    IF dealer hand = 21 THEN
        display "Tie"
    ELSE
        display "Player Wins"
    END IF

    END GAME

ELSE 
    ask player "HIT" or "STAY"

    WHILE player chooses "HIT"
        Deal 1 card to player

        IF player's hand > 21 THEN
            display "Player Bust"
            display "Dealer Wins"
            END GAME
            END IF
        
        Ask Player: HIT or STAY
    END WHILE 
END IF

DEALER TURN
Reveal dealer 2nd card

WHILE dealer total < 17
    Deal 1 card to dealer
END WHILE

IF dealer total > 21 THEN
    display "Dealer Bust"
    display "Player Wins"
ELSE 
    compare dealer and player totals

    IF player total > dealer total THEN
        display "Player Wins"
    ELSE IF dealer total > player total THEN
        display "Dealer Wins"
    ELSE 
        display "Tie"
    END IF

END IF 

END 
*/