//----------------------------------------------------------------------------------------------------------------------
/// The strategy game Teeko
/// The game is played on a 5x5 grid where each player gets four pieces and has to try, to put them in one of the
/// winning patterns
///
/// Author: 1258117
//----------------------------------------------------------------------------------------------------------------------

#include "framework.h"
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>

#define ENABLED "enabled"
#define DISABLED "disabled"
#define QUIT "quit"
#define ASCII_UPPER_TO_LOWER 32
#define BOARD_SIZE 5
#define PLAYER_1 1
#define PLAYER_2 2
#define INITIAL_PIECES 4
#define PHASE_1 1
#define PHASE_2 2

typedef struct _GameState_
{
  int current_player_;
  int move_number_;
  bool color_status_;
  int board_[BOARD_SIZE][BOARD_SIZE];
  int winner_;
} GameState;

int checkCommandLineParsing(int argument_count, char* argument_value[], bool* color_status);
void initializeGameState(GameState* game);
void printGame(GameState* game, int phase, int remaining1, int remaining2);
int placingPhase(GameState* game);
int shiftingPhase(GameState* game);
int getInputPosition(int board[BOARD_SIZE][BOARD_SIZE], int phase, int player);
char getCoordinates(char character, char input[], int max_input_size);
int checkErrors(char* coordinate1, char* coordinate2, int board[BOARD_SIZE][BOARD_SIZE], int phase, int player);
int checkPlacingErrors(char* coordinate1, char* coordinate2, int board[BOARD_SIZE][BOARD_SIZE], int player);
int checkShiftingErrors(char* coordinate1, char* coordinate2, int board[BOARD_SIZE][BOARD_SIZE], int player);
int checkWinner(int board[BOARD_SIZE][BOARD_SIZE], int winner);
void gameWon(GameState* game);
int isAdjacent(int row1, int column1, int row2, int column2);
int isOnBoard(char* coordinate);
int checkQuit(char* final_input);
int isValid(char* coordinate);
char ignoreWhitespace(char character);
char* stringLower(char *string);
void clearInputBuffer(void);

//----------------------------------------------------------------------------------------------------------------------
/// @brief The main function initializes the struct "Gamestate", prints the welcome message and starts the Placing
///        phase and later the shifting phase. Once a player has won it calls gameWon and return the winning player
/// @param argument_count tracks the number of command line arguments
/// @param argument_value stores the command line arguments in an array of strings
/// @return the winning player or 0 if one of the player types quit or EOF
int main(int argument_count, char* argument_value[])
{
  int placing_phase_result = 0;
  GameState game;
  initializeGameState(&game);
  int command_line_parsing = checkCommandLineParsing(argument_count, argument_value, &game.color_status_);

  if (command_line_parsing == -1)
  {
    return -1;
  }
  
  printf("===| Welcome to       |===\n===| [I]ntricate      ");
  printf("|===\n===| [S]quare         |===\n===| [P]lacement      |===\n\n");
  placing_phase_result = placingPhase(&game);
  if (placing_phase_result == 0)
  {
    return 0;
  }
  else if (placing_phase_result == 1)
  {
    gameWon(&game);
    return game.winner_;
  }
  if (shiftingPhase(&game) == 0)
  {
    return 0;
  }
  gameWon(&game);
  return game.winner_;
}

//----------------------------------------------------------------------------------------------------------------------
/// @brief Checks the command line arguments to see if they either enable or disable color, or if they are invalid
/// @param argument_count tracks the number of command line arguments
/// @param argument_value array of strings containing the arguments
/// @param color_status either true or false depending on if the player wants color or not
/// @return 1 if color enabled, 0 if color disabled, -1 if the argument was invalid
int checkCommandLineParsing(int argument_count, char* argument_value[], bool* color_status)
{
  if (argument_count > 2)
    {
      printf("\n[ERROR] Usage: ./a2 [optional: color_enabled]\n\n");
      return -1;
    }
    else if (argument_count == 2)
    {
      char* argument_lower_case = stringLower(argument_value[1]);
      if (strcmp(argument_lower_case, ENABLED) == 0)
      {
        *color_status = true;
        return 1;
      }
      else if (strcmp(argument_lower_case, DISABLED) == 0)
      {
        *color_status = false;
        return 0;
      }
      else 
      {
        printf("\n[ERROR] (Optional) color output argument can either be \"disabled\" or \"enabled\".\n\n");
        return -1;
      }
    }
  else
  {
    *color_status = false;
    return 0;
  }
}

//----------------------------------------------------------------------------------------------------------------------
/// @brief Sets the value of the variables in the struct at the beginning of the game
/// @param game the deftyped struct containing all important game information
void initializeGameState(GameState* game)
{
  game->current_player_ = 1;
  game->move_number_ = 1;
  game->color_status_ = false;
  game->winner_ = 0;
  for (int row = 0; row < BOARD_SIZE; row++)
  {
    for (int column = 0; column < BOARD_SIZE; column++)
    {
      game->board_[row][column] = 0;
    }
  }
}

//----------------------------------------------------------------------------------------------------------------------
/// @brief prints one round of the game, so one turn the players make
/// @param game struct containing important gameplay information
/// @param phase phase of the game, can be 1 for placing or 2 for shifting
/// @param remaining1 keeps track of remaining pieces for player 1
/// @param remaining2 keeps track of remaining pieces for player 2
void printGame(GameState* game, int phase, int remaining1, int remaining2)
{
  printf("\n===| Move %d: Player %d |===\n\n", game->move_number_, game->current_player_);
  printBoard(BOARD_SIZE, game->board_, game->color_status_, PLAYER_1, PLAYER_2);
  if (phase == 1)
  {
    printf("---| Remaining Pieces |---\n\nPlayer 1: %d\nPlayer 2: %d\n\n", remaining1, remaining2);
  }
}

//----------------------------------------------------------------------------------------------------------------------
/// @brief handles first phase of the game, where players input one coordinate and the piece gets placed there
///        keeps track of remaining pieces, move numbers and checks if there is a winner after the placing phase
/// @param game struct containing important gameplay information
/// @return 0 if the user wants to quit, 1 if there is a winner, 2 if there is no winner
int placingPhase(GameState* game)
{
  int remaining_pieces1 = INITIAL_PIECES;
  int remaining_pieces2 = INITIAL_PIECES;
  do 
  {
    for(int counter = 0; counter < 2; counter++)
    {
      printGame(game, PHASE_1, remaining_pieces1, remaining_pieces2);
      int valid_input = 0;
      do
      {
        printf("P%d > ", game->current_player_);
        valid_input = getInputPosition(game->board_, PHASE_1, game->current_player_);
        if (valid_input == 0)
        {
          return 0;
        }
      } while (valid_input != 1);
      if ((remaining_pieces1 <= 1) || (remaining_pieces2 <= 1))
      {
        game->winner_ = checkWinner(game->board_, game->current_player_);
      }
      if (game->current_player_ == 1)
      {
        game->current_player_ = 2;
        remaining_pieces1--;
      }
      else{
        game->current_player_ = 1;
        remaining_pieces2--;
      }
      if (game->winner_ != 0)
      {
        return 1;
      }
    }
    game->move_number_++;
  } while (game->move_number_ <= INITIAL_PIECES);
  return 2;
}

//----------------------------------------------------------------------------------------------------------------------
/// @brief handles second phase of the game, where players input two coordinates, calls the checkWinner function to see
///        if there is a winner after each move
/// @param game struct containing important gameplay information
/// @return 0 if user wants to quit, 1 if there is a winner
int shiftingPhase(GameState* game)
{
  do 
  {
    for(int counter = 0; counter < 2; counter++)
    {
      printGame(game, PHASE_2, 0, 0);
      int valid_input = 0;
      do
      {
        printf("P%d > ", game->current_player_);
        valid_input = getInputPosition(game->board_, PHASE_2, game->current_player_);
        if (valid_input == 0)
        {
          return 0;
        }
      } while (valid_input != 1);
      game->winner_ = checkWinner(game->board_, game->current_player_);
      if (game->current_player_ == 1)
      {
        game->current_player_ = 2;
      }
      else{
        game->current_player_ = 1;
      }
      if (game->winner_ != 0)
      {
        break;
      }
    }
    game->move_number_++;
  } while (game->winner_ == 0);
  return 1;
}

//----------------------------------------------------------------------------------------------------------------------
/// @brief manages input1 and input2, two strings containing the coordinate, calls functions to clear whitespace,
///        read characters and check for errors.
/// @param board the array containing the board
/// @param phase current phase of the game
/// @param player current player
/// @return 0 if user wants to quit, 1 if the input was valid and the piece was placed/moved, -1 if there is an error
int getInputPosition(int board[BOARD_SIZE][BOARD_SIZE], int phase, int player)
{
  char input1[5];
  char input2[3];
  int character = ' ';
  
  character = ignoreWhitespace(character);
  if (character == EOF)
  {
    return 0;
  }

  character = getCoordinates(character, input1, sizeof(input1));
  if (checkQuit(input1))
  {
    return 0;
  }

  character = ignoreWhitespace(character);
  if (character == EOF)
  {
    return 0;
  }

  character = getCoordinates(character, input2, sizeof(input2));

  while ((character != '\n') && (character != '\0'))
  {
    if (character == EOF)
    {
      return 0;
    }
    else if ((character != ' ') && (character != '\n'))
    {
      printf("\n[ERROR] Unknown command.\n\n");
      clearInputBuffer();
      return -1;
    }
    character = getchar();
  }
  return checkErrors(input1, input2, board, phase, player);
}

//----------------------------------------------------------------------------------------------------------------------
/// @brief reads in valid characters for the coordinates and stores them in a pointer
/// @param character current character from the previous function
/// @param input string that should store the final coordinate (or the keyword "quit")
/// @param max_input_size maximum size of the input string, prevents segfault
/// @return character so the next function knows which character was the last
char getCoordinates(char character, char input[], int max_input_size)
{
  int input_length = 0;
  while ((character != ' ') && (character != '\n') && (character != EOF) && (input_length < max_input_size))
  {
    input[input_length] = character;
    character = getchar();
    input_length++;
  }
  input[input_length] = '\0';
  input = stringLower(input);
  return character;
}

//----------------------------------------------------------------------------------------------------------------------
/// @brief checks current phase to see which error check to call.
/// @param coordinate1 first entered coordinate
/// @param coordinate2 second entered coordinate
/// @param board array containing the board
/// @param phase current phase of the game
/// @param player current player
/// @return -1 if there is an error, 1 if the input was valid and the piece was placed/moved
int checkErrors(char* coordinate1, char* coordinate2, int board[BOARD_SIZE][BOARD_SIZE], int phase, int player)
{
  if ((isValid(coordinate1) == 1) && phase == 1)
  {
    return checkPlacingErrors(coordinate1, coordinate2, board, player);
  }
  else if (((strlen(coordinate1) == 2) && isValid(coordinate1) == 1) && (strlen(coordinate2) == 0) && phase == 2)
  {
    printf("\n[ERROR] You must specify a piece to shift and a target field.\n\n");
    return -1;
  }
  if ((isValid(coordinate1) == 1) && (isValid(coordinate2) == 1) && phase == 2)
  {
    return checkShiftingErrors(coordinate1, coordinate2, board, player);
  }
  else
  {
    printf("\n[ERROR] Unknown command.\n\n");
    return -1;
  }
  return -1;
}

//----------------------------------------------------------------------------------------------------------------------
/// @brief checks for errors in the placing phase, if there arent any, it places the piece on the correct position
/// @param coordinate1 first coordinate
/// @param coordinate2 second coordinate (important for a certain error)
/// @param board array containing the board
/// @param player current player
/// @return -1 if there is an error, 1 if the input was valid and the piece was placed
int checkPlacingErrors(char* coordinate1, char* coordinate2, int board[BOARD_SIZE][BOARD_SIZE], int player)
{
  int column1 = coordinate1[0] - 'a';
  int row1 = coordinate1[1] - '1';

  if (isValid(coordinate2) == 1)
    {
      printf("\n[ERROR] You must first place all your remaining pieces.\n\n");
      return -1;
    }
  else if (strlen(coordinate2) > 0)
  {
    printf("\n[ERROR] Unknown command.\n\n");
    return -1;
  }
  if (isOnBoard(coordinate1) == 0)
  {
    printf("\n[ERROR] Coordinates not within board.\n\n");
    return -1;
  }
  else if ((isOnBoard(coordinate1) == 1) && board[row1][column1] != 0)
  {
    printf("\n[ERROR] Field at coordinates occupied.\n\n");
    return -1;
  }
  else if ((isOnBoard(coordinate1) == 1) && board[row1][column1] == 0)
  {
    board[row1][column1] = player;
    return 1;
  }
  return -1;
}

//----------------------------------------------------------------------------------------------------------------------
/// @brief checks for errors in the shifting phase, if there arent any, it shifts the piece to the correct position
/// @param coordinate1 first coordinate
/// @param coordinate2 second coordinate
/// @param board array containg the board
/// @param player current player
/// @return -1 if there is an error, 1 if the input was valid and the piece was shifted
int checkShiftingErrors(char* coordinate1, char* coordinate2, int board[BOARD_SIZE][BOARD_SIZE], int player)
{
  int column1 = coordinate1[0] - 'a';
  int row1 = coordinate1[1] - '1';
  int column2 = coordinate2[0] - 'a';
  int row2 = coordinate2[1] - '1';

  if ((isOnBoard(coordinate1) == 0) || (isOnBoard(coordinate2) == 0))
  {
    printf("\n[ERROR] Coordinates not within board.\n\n");
    return -1;
  }
  else if (board[row1][column1] != player)
  {
    printf("\n[ERROR] No shiftable piece at coordinates.\n\n");
    return -1;
  }
  else if (board[row2][column2] != 0)
  {
    printf("\n[ERROR] Field at coordinates occupied.\n\n");
    return -1;
  }
  else if (isAdjacent(row1, column1, row2, column2) == 0)
  {
    printf("\n[ERROR] Field at coordinates not adjacent to chosen piece.\n\n");
    return -1;
  }
  else
  {
    board[row1][column1] = 0;
    board[row2][column2] = player;
    return 1;
  }
}

//----------------------------------------------------------------------------------------------------------------------
/// @brief checks if there is a winning pattern on the board
/// @param board array containing the board
/// @param player current player
/// @return 1 or 2 depending which player has the winning pattern, 0 if there is none
int checkWinner(int board[BOARD_SIZE][BOARD_SIZE], int player)
{
  for (int row_counter = 0; row_counter < BOARD_SIZE; row_counter++) 
  {
    for (int column_counter = 0; column_counter < BOARD_SIZE; column_counter++)
    {
      if ((board[row_counter][column_counter] == player) && (column_counter <= 1)) //checks rows then diagonals
      {
        if ((board[row_counter][column_counter + 1] == player)
         && (board[row_counter][column_counter + 2] == player)
         && (board[row_counter][column_counter + 3] == player))
        {
          return player;
        }
        else if (row_counter <= 1) //checks if we are in the top left 2x2 square for diagonals
        {
          if ((board[row_counter + 1][column_counter + 1] == player)
           && (board[row_counter + 2][column_counter + 2] == player)
           && (board[row_counter + 3][column_counter + 3] == player))
          {
            return player;
          }
        }
        else if (row_counter >= 3) //checks if we are in the top right 2x2 square for diagonals
        {
          if ((board[row_counter - 1][column_counter + 1] == player)
           && (board[row_counter - 2][column_counter + 2] == player)
           && (board[row_counter - 3][column_counter + 3] == player))
          {
            return player;
          }
        }
      }
      if ((board[row_counter][column_counter] == player) && (column_counter < 4) && (row_counter < 4)) //checks blocks
      {
        if ((board[row_counter + 1][column_counter] == player)
         && (board[row_counter][column_counter + 1] == player)
         && (board[row_counter + 1][column_counter + 1] == player))
        {
          return player;
        }
      }
    }
  }
  for (int column_counter = 0; column_counter < BOARD_SIZE; column_counter++) //checks columns
  {
    for (int row_counter = 0; row_counter < BOARD_SIZE; row_counter++)
    {
      if ((board[row_counter][column_counter] == player) && (row_counter <= 1))
      {
        if ((board[row_counter + 1][column_counter] == player)
         && (board[row_counter + 2][column_counter] == player)
         && (board[row_counter + 3][column_counter] == player))
        {
          return player;
        }
      }
    }
  }
  return 0;
}

//----------------------------------------------------------------------------------------------------------------------
/// @brief prints the game won message at the end
/// @param game struct containing gameplay information
void gameWon(GameState* game)
{
  printf("\n===| Final Game State |===\n\n");
  printBoard(BOARD_SIZE, game->board_, game->color_status_, PLAYER_1, PLAYER_2);
  printf("===| Winner: Player %d |===\n", game->winner_);
}

//----------------------------------------------------------------------------------------------------------------------
/// @brief checks if the entered coordinate is on the board
/// @param coordinate the coordinate to check
/// @return 1 if it is, 0 if it isnt
int isOnBoard(char* coordinate)
{
  if (((coordinate[0] >=  'a') && (coordinate[0] <= 'e')) && ((coordinate[1] >= '1') && (coordinate[1] <= '5')))
  {
    return 1;
  }
  else
  {
    return 0;
  }
}

//----------------------------------------------------------------------------------------------------------------------
/// @brief checks if the coordinate is valid (doesnt have to be on the board)
/// @param coordinate the coordinate to check
/// @return 1 if it is, 0 if it isnt
int isValid(char* coordinate)
{
  if (strlen(coordinate) > 2)
  {
    return 0;
  }
  else if (((coordinate[0] >= 'a') && (coordinate[0] <= 'z'))
        && ((coordinate[1] >= '0') && (coordinate[1] <= '9')))
  {
    return 1;
  }
  else
  {
    return 0;
  }
}

//----------------------------------------------------------------------------------------------------------------------
/// @brief checks if the player wants to quit the game
/// @param final_input string containing the lowered first input
/// @return 0 if the user wants to quit, 1 if not
int checkQuit(char* final_input)
{
  if (strcmp(final_input, QUIT) == 0)
  {
    return 1;
  }
  else
  {
    return 0;
  }
}

//----------------------------------------------------------------------------------------------------------------------
/// @brief checks the coordinates for adjacency to each other
/// @param row1 part of first coordinate
/// @param column1 part of first coordinate
/// @param row2 part of second coordinate
/// @param column2 part of second coordinate
/// @return 1 if they are adjacent, 0 if not
int isAdjacent(int row1, int column1, int row2, int column2)
{
  int absolute_distance_rows = abs(row2 - row1);
  int absolute_distance_columns = abs(column2 - column1);
  if ((absolute_distance_rows == 0) && (absolute_distance_columns == 1))
  {
    return 1;
  }
  else if ((absolute_distance_rows == 1) && (absolute_distance_columns == 0))
  {
    return 1;
  }
  else if ((absolute_distance_rows == 1) && (absolute_distance_columns == 1))
  {
    return 1;
  }
  else
  {
    return 0;
  }
}

//----------------------------------------------------------------------------------------------------------------------
/// @brief ignores all the whitespace the user can enter
/// @param character takes in the current character from the previous function
/// @return returns the first character that wasnt a whitespace
char ignoreWhitespace(char character)
{
  while (character == ' ')
  {
    character = getchar();
    if (character == EOF)
    {
      return character;
    }
  }
  return character;
}

//----------------------------------------------------------------------------------------------------------------------
/// @brief transforms an input string into lower characters
/// @param string the inpout string
/// @return the lowered string
char* stringLower(char* string)
{
  for(int counter = 0; string[counter] != '\0'; counter++)
  {
    if (string[counter] >= 'A' && string[counter] <= 'Z')
    {
      string[counter] = string[counter] + ASCII_UPPER_TO_LOWER;
    }
  }
  return string;
}

//----------------------------------------------------------------------------------------------------------------------
/// @brief clears the input buffer, for example once an error has already fired and there is more input after that
void clearInputBuffer(void)
{
  int character;
  while ((character = getchar()) != '\n' && character != EOF)
  {

  }
}
