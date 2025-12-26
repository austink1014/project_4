// This file contains C functions for decryption, menu handling, validation, inventory management, and gameplay logic for the game

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

// structure for game state
typedef struct {
    int lives;
    int lenses;
    int keys;
    int current_room;
    int rooms_decrypted;
} GameState;

extern char *room_array[12];
extern char *room_plaintext[12];
extern unsigned char room_encrypted[12];
extern unsigned char room_cipher_type[12];
extern long room_length[12];
extern void encrypt_xor(char *str, int key);
extern void encrypt_caesar(char *str, int key);
extern void decrypt_xor(char *str, int key);
extern void decrypt_caesar(char *str, int key);

GameState game_state;
int lens_found = 0;
int key_found = 0;

void display_menu() {
    printf("\n===== MAIN MENU =====\n");
    printf("[M]ove    [I]nspect  [T]ake item  [U]se item  [V]iew inventory  [S]how map  [Q]uit\n");
    printf("Choose action: ");
}

// show what the player's got
void display_stats() {
    printf("\n===== STATS =====\n");
    printf("Lives: %d | Cipher Lenses: %d | Keys: %d\n", 
           game_state.lives, game_state.lenses, game_state.keys);
    printf("Current Room: %d | Rooms Decrypted: %d/12\n", 
           game_state.current_room + 1, game_state.rooms_decrypted);
}

// display all rooms and whether they're encrypted or decrypted
void show_map() {
    printf("\n===== DUNGEON MAP =====\n");
    for (int i = 0; i < 12; i++) {
        printf("Room %2d: ", i + 1);
        if (!room_encrypted[i]) {
            printf("[DECRYPTED] %s\n", room_array[i]);
        } else {
            printf("[ENCRYPTED] %s\n", room_array[i]);
        }
    }
    printf("\n");
}

// navigate forward or backward through the dungeon
void move_room(GameState *state) {
    printf("Move F - Forward / B - Backward? ");
    char choice;
    scanf(" %c", &choice);
    
    if (choice == 'F' || choice == 'f') {
        if (state->current_room < 11) {
            state->current_room++;
            printf("Moved to Room %d\n", state->current_room + 1);
        } else {
            printf("You are at the final room!\n");
        }
    } else if (choice == 'B' || choice == 'b') {
        if (state->current_room > 0) {
            state->current_room--;
            printf("Moved to Room %d\n", state->current_room + 1);
        } else {
            printf("You are at the first room!\n");
        }
    } else {
        printf("Invalid input!\n");
    }
}

int get_string_length(const char *str) {
    int len = 0;
    while (str[len] != '\0') {
        len++;
    }
    return len;
}

// extract and return the first word from a string
char *get_first_word(const char *str) {
    static char word[256];
    int i = 0, j = 0;
    
    while (i < 255 && str[i] != '\0') {
        if (isspace((unsigned char)str[i])) {
            if (j > 0) break;
            i++;
            continue;
        }
        word[j++] = str[i];
        i++;
    }
    word[j] = '\0';
    return word;
}

// use a lens to peek at the first word of a room's message
void use_lens(GameState *state) {
    if (state->lenses == 0) {
        printf("No Cipher Lenses remaining!\n");
        return;
    }
    
    int room = state->current_room;
    
    if (!room_encrypted[room]) {
        printf("This room is already decrypted!\n");
        return;
    }
    
    state->lenses--;
    
    char *source_str;
    char *temp_str = NULL;
    
    if (room_cipher_type[room] == 0) {
        source_str = room_plaintext[room];
    } else {
        temp_str = (char *)malloc(512);
        strcpy(temp_str, room_array[room]);
        int key = (int)room_length[room];
        decrypt_caesar(temp_str, key);
        source_str = temp_str;
    }
    
    char *first_word = get_first_word(source_str);
    printf("First word hint: %s\n", first_word);
    printf("Remaining lenses: %d\n", state->lenses);
    
    if (temp_str != NULL) {
        free(temp_str);
    }
}

// look at a room and try to guess the cipher type
void inspect_room(GameState *state) {
    int room = state->current_room;
    
    printf("Encrypted Message: \"%s\"\n", room_array[room]);
    printf("Guess cipher type [X/S]: ");
    
    char guess;
    scanf(" %c", &guess);
    
    if (!room_encrypted[room]) {
        printf("This room is already decrypted!\n");
        return;
    }
    
    int correct = 0;
    if ((guess == 'X' || guess == 'x') && room_cipher_type[room] == 0) {
        correct = 1;
    } else if ((guess == 'S' || guess == 's') && room_cipher_type[room] == 1) {
        correct = 1;
    }
    
    if (correct) {
        printf("Correct! Decrypting...\n");
        
        int key = (int)room_length[room];
        
        if (room_cipher_type[room] == 0) {
            decrypt_xor(room_array[room], key);
            printf("Decrypted Message: \"%s\"\n", room_plaintext[room]);
        } else {
            decrypt_caesar(room_array[room], key);
            printf("Decrypted Message: \"%s\"\n", room_array[room]);
        }
        
        room_encrypted[room] = 0;
        state->rooms_decrypted++;
    } else {
        printf("Incorrect! You lost a life.\n");
        state->lives--;
    }
}

// randomly find an item in the current room
void take_item(GameState *state) {
    int rand_val = rand() % 100;
    
    if (rand_val < 30 && !lens_found) {
        printf("You found a Cipher Lens!\n");
        state->lenses++;
        lens_found = 1;
    } else if (rand_val < 60 && !key_found) {
        printf("You found a Key!\n");
        state->keys++;
        key_found = 1;
    } else {
        printf("You found nothing of value.\n");
    }
}

// check if input is a valid message (uppercase start, proper ending)
int validate_input_string(const char *str) {
    if (str == NULL || str[0] == '\0') return 0;
    
    if (!isupper((unsigned char)str[0])) return 0;
    
    int len = strlen(str);
    if (str[len - 1] != '.' && str[len - 1] != '!') return 0;
    
    return 1;
}

// use a key to replace a room's message with your own
void use_key(GameState *state) {
    if (state->keys == 0) {
        printf("No keys remaining!\n");
        return;
    }
    
    printf("Enter replacement message for Room %d: ", state->current_room + 1);
    
    char input[512];
    scanf(" ");
    fgets(input, sizeof(input), stdin);
    
    int len = strlen(input);
    if (input[len - 1] == '\n') {
        input[len - 1] = '\0';
        len--;
    }
    
    if (!validate_input_string(input)) {
        printf("Invalid input! (Must start with uppercase, end with . or !)\n");
        printf("Key was lost.\n");
        state->keys--;
        return;
    }
    
    state->keys--;
    
    int cipher_choice = rand() % 2;
    int key = get_string_length(input);
    
    if (room_array[state->current_room] != NULL) {
        free(room_array[state->current_room]);
    }
    
    char *new_str = (char *)malloc(strlen(input) + 1);
    strcpy(new_str, input);
    
    if (cipher_choice == 0) {
        encrypt_xor(new_str, key);
        room_cipher_type[state->current_room] = 0;
    } else {
        encrypt_caesar(new_str, key);
        room_cipher_type[state->current_room] = 1;
    }
    
    room_array[state->current_room] = new_str;
    room_encrypted[state->current_room] = 1;
    
    printf("Room message replaced with encrypted version.\n");
}

// main game loop
void play_game() {
    game_state.lives = 4;
    game_state.lenses = 5;
    game_state.keys = 2;
    game_state.current_room = 0;
    game_state.rooms_decrypted = 0;
    
    int quit = 0;
    
    while (!quit && game_state.lives > 0 && game_state.rooms_decrypted < 12) {
        display_menu();
        
        char choice;
        scanf(" %c", &choice);
        
        switch (choice) {
            case 'M':
            case 'm':
                move_room(&game_state);
                break;
                
            case 'I':
            case 'i':
                inspect_room(&game_state);
                if (game_state.rooms_decrypted == 12) {
                    quit = 1;
                }
                break;
                
            case 'T':
            case 't':
                take_item(&game_state);
                break;
                
            case 'U':
            case 'u':
                printf("[1]Use Lens  [2]Use Key: ");
                char use_choice;
                scanf(" %c", &use_choice);
                if (use_choice == '1') {
                    use_lens(&game_state);
                } else if (use_choice == '2') {
                    use_key(&game_state);
                }
                break;
                
            case 'V':
            case 'v':
                display_stats();
                break;
                
            case 'S':
            case 's':
                show_map();
                break;
                
            case 'Q':
            case 'q':
                printf("Thanks for playing!\n");
                quit = 1;
                break;
                
            default:
                printf("Invalid option!\n");
                break;
        }
    }
    
    if (game_state.lives <= 0) {
        printf("\n===== GAME OVER =====\n");
        printf("You lost all your lives. The dungeon claims you.\n");
    } else if (game_state.rooms_decrypted == 12) {
        printf("\n===== VICTORY =====\n");
        printf("All rooms decrypted! Congratulations!\n");
        printf("You have broken the cipher and escaped the dungeon.\n");
    } else {
        printf("\n===== GAME ENDED =====\n");
        printf("You chose to quit. Thanks for playing!\n");
    }
    
    for (int i = 0; i < 12; i++) {
        if (room_array[i] != NULL) {
            free(room_array[i]);
        }
        if (room_plaintext[i] != NULL) {
            free(room_plaintext[i]);
        }
    }
}
