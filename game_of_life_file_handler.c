/*
 * Imperativ programmering (C)
 * Spring 25
 * Mastery test 9
 *
 * File:         game_of_life_file_handler.c
 * Description:  Definition of functions in game_of_life_file_handler.h
 * Author:	 Jerry Cheung
 * CS username:	 hed21jcg
 * Date:	 2025-03-25
 * Input:        Nothing
 * Output:       Nothing
 *
 *
 *
 */

#include "game_of_life_file_handler.h"
#include "game_of_life.h"

// Function definitions


int load_config_from_file(field *the_field, FILE *fp)
{
	
	int rows, cols;

	// check config file format on first row of the file
	if (fscanf(fp, "%d,%d", &rows, &cols) != 2)
	{
		fprintf(stderr, "Incorrect configuration file format\n");
		fclose(fp);
		return 1;
	}

	// allocate memory for the field
	allocate_field(the_field, rows, cols);

	for (int i = 0; i < (*the_field).rows; i++)
	{
		for (int j = 0; j < (*the_field).cols; j++)
		{

			char ch;
			fscanf(fp, " %c", &ch);

			// convert from * to X and from 0 to .
			if (ch == '*')
			{
				(*the_field).cells[i][j].current = ALIVE;
			}
			else if (ch == '0')
			{
				(*the_field).cells[i][j].current = DEAD;
			}
		}
	}

	// close file pointer
	fclose(fp);

	return 0;
}


int save_config_to_file(const field the_field, FILE *fp)
{
	// first row of the file
	fprintf(fp, "%d,%d\n", the_field.rows, the_field.cols);

	// print the field
	for (int i = 0; i < the_field.rows; i++)
	{
		for (int j = 0; j < the_field.cols; j++)
		{
			if (the_field.cells[i][j].current == ALIVE)
			{
				fprintf(fp, "*");
			}
			else
			{
				fprintf(fp, "0");
			}
			// fprintf(fp, "%2c", the_field.cells[i][j].current);
		}

		// submit new row
		fprintf(fp, "\n");
	}

	// close the file pointer
	fclose(fp);

	return 0;
}
