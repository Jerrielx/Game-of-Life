/*
 * Imperativ programmering (C)
 * Spring 25
 * Mastery test 9
 *
 * File:         game_of_life.c
 * Description:  Definition of functions in game_of_life.h
 * Author:	 Jerry Cheung
 * CS username:	 hed21jcg
 * Date:	 2025-03-25
 * Input:        Nothing
 * Output:       Nothing
 *
 *
 *
 */

#include "game_of_life.h"

// Function Definitions


void print_field(field *the_field)
{
	for (int i = 0; i < the_field->rows; i++)
	{
		for (int j = 0; j < the_field->cols; j++)
		{
			printf("%2c", the_field->cells[i][j].current);
		}
		printf("\n");
	}
}


int count_alive_neighbors(int row, int col, field *the_field)
{

	int count = 0;

	// go through all 8 potential neighbors
	for (int i = -1; i <= 1; i++)
	{
		for (int j = -1; j <= 1; j++)
		{
			// coordinate of neighbor cell
			int neighbor_row = row + i;
			int neighbor_col = col + j;

			// exclude the case when neighbor is cell itself
			if (neighbor_row != row || neighbor_col != col)
			{
				// check whether neighbor cell exist
				if (neighbor_row >= 0 && neighbor_row < the_field->rows &&
				    neighbor_col >= 0 && neighbor_col < the_field->cols)
				{

					// check if neighbor cell is alive
					if (the_field->cells[neighbor_row][neighbor_col].current == ALIVE)
					{
						count++;
					}
				}
			}
		}
	}
	return count;
}


void update_next_generation(field *the_field)
{

	// go through current field
	for (int i = 0; i < the_field->rows; i++)
	{
		for (int j = 0; j < the_field->cols; j++)
		{
			// number of alive neighbors
			int alive_neighbors = count_alive_neighbors(i, j, the_field);

			// rules
			if (the_field->cells[i][j].current == ALIVE)
			{

				// En individ som har 0 eller 1 levande granne dör i nästa generation.
				// En individ som har 4 eller fler levande grannar dör i nästa generation.
				if (alive_neighbors <= 1 || alive_neighbors >= 4)
				{
					the_field->cells[i][j].next = DEAD;
				}

				// En individ som har 2 eller 3 levande grannar överlever in i nästa generation.
				else if (alive_neighbors == 2 || alive_neighbors == 3)
				{
					the_field->cells[i][j].next = ALIVE;
				}
			}
			else
			{

				// I en tom cell som har exakt 3 levande grannar föds en ny individ i nästa generation.
				if (alive_neighbors == 3)
				{
					the_field->cells[i][j].next = ALIVE;
				}
				else
				{
					the_field->cells[i][j].next = DEAD;
				}
			}
		}
	}
}


void update_field_with_next_generation(field *the_field)
{
	for (int i = 0; i < the_field->rows; i++)
	{
		for (int j = 0; j < the_field->cols; j++)
		{
			the_field->cells[i][j].current = the_field->cells[i][j].next;
		}
	}
}


void print_menu(void)
{
	printf("Select one of the following options:\n");
	printf("         (enter) Step\n");
	printf("         (any)   Save and exit\n");
}


void allocate_field(field *the_field, int rows, int cols)
{

	the_field->rows = rows;
	the_field->cols = cols;
	the_field->cells = calloc(rows, sizeof(cell *));

	for (int i = 0; i < rows; i++)
	{
		the_field->cells[i] = calloc(cols, sizeof(cell));
	}

}


void destroy_field(field *the_field)
{
	for (int i = 0; i < (*the_field).rows; i++)
	{
		free((*the_field).cells[i]);
	}
	free((*the_field).cells);
	free(the_field);
}