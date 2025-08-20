/*
 * Imperativ programmering (C)
 * Spring 25
 * Mastery test 9
 *
 * File:         mp9.c
 * Description:  A simple implementation of Conway's Game of Life.
 * Author:	 Jerry Cheung
 * CS username:	 hed21jcg
 * Date:	 2025-03-24
 * Input:        Input file, Output file and then instruction
 *               to step or exit.
 * Output:       Prints the game field in each step.
 * 		 Prints the final version of the field
 * 		 to output file
 * Version:	 1.1
 *		*Added better code file description on all other code files
 *		 which is similar to mp9.c
 *		*Moved function decription comments from .c files to .h files
 *		*Editted allocate_field parameters so it doesnt return field pointer
 *		 edditted both game_of_life.h and game_of_life.c for allocate_field
 *		*Editted load_config_from_file function definition so
 *		 that it doesnt use a temporary field pointer
 *		*Writer doesnt rly understand why i got red mark on fclose()
 *		 check_prog_params and load_config_from_file both use fclose
 *		 at needed positions and at error managements. Both functions
 *		 are called in main function.
 */


#include "game_of_life.h"
#include "game_of_life_file_handler.h"

int check_prog_params(int argc, const char *argv[], FILE **in_file_p, FILE **out_file_p);

/* Description: Start and run games, interact with the user.
 * Input:       initial structure from input file, output file to write to
 *		and whether to step or exit.
 * Output:      Prints information to the user, and the game field in
 *              each step. Save latest field to output file.
 */

int main(int argc, char *argv[])
{
	FILE *in_file_p;
	FILE *out_file_p;

	// exit if files cannot be opened or wrong number of arguments
	if (check_prog_params(argc, (const char **)argv, &in_file_p, &out_file_p) != 0)
	{
		return 1;
	}
	
	field *the_field = malloc(sizeof(field));
	
	// read from input file and update the field
	// exit in case of error
	
	if (load_config_from_file(the_field, in_file_p) != 0)
	{
		free(the_field);
		return 1;
	}

	char choice;
	// main loop
	// run long as user didnt choose to exit
	do
	{

		// Print field
		print_field(the_field);

		// Print menu
		print_menu();

		// Read User's choice
		choice = getchar();

		// if choice is to progress
		if (choice == '\n')
		{

			// update next generation and the field
			update_next_generation(the_field);
			update_field_with_next_generation(the_field);
		}
	} while (choice == '\n');

	if (save_config_to_file(*the_field, out_file_p) != 0)
	{
		fprintf(stderr, "save_config_to_file error.\n");
	}
	destroy_field(the_field);

	return 0;
}

/* Description:	Checks the parameters to the program. Checks if the
 * 		call to the program has the right number of
 * 		parameters. Open the input and output files.
 * Input:	The parameters to the program and two pointers
 * 		to file pointers.
 * Output:	Returns 0 when the files are correctly opened.
 * 		Returns a none-zero value on failure.
 */

int check_prog_params(int argc, const char *argv[], FILE **in_file_p, FILE **out_file_p)
{

	// check if the call to the program has the right number of parameters.
	if (argc != 3)
	{
		fprintf(stderr, "Usage: %s <input configuration file> <output configuration file>\n", argv[0]);
		return 1;
	}

	// open the input file in read mode
	*in_file_p = fopen(argv[1], "r");
	
	// check whether input file is openable
	if (*in_file_p == NULL)
	{
		fprintf(stderr, "Could not open the file: %s\n", argv[1]);
		return 1;
	}

	// open the output file in write mode
	*out_file_p = fopen(argv[2], "w");
	
	// check whether output file is openable
	if (*out_file_p == NULL)
	{
		fprintf(stderr, "Could not open the file: %s\n", argv[2]);
		fclose(*in_file_p);
		return 1;
	}

	return 0;
}
