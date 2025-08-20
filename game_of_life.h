/*
 * Imperativ programmering (C)
 * Spring 25
 * Mastery test 9
 *
 * File:         game_of_life.h
 * Description:  Declaration of structures/constants and 
 * 		 functions from mp7 and 2 new dynamic memory functions
 * Author:	 Jerry Cheung
 * CS username:	 hed21jcg
 * Date:	 2025-03-25
 * Input:        Nothing
 * Output:       Nothing
 *
 *
 *
 */

#ifndef game_of_life_h
#define game_of_life_h

#include <stdio.h>
#include <stdlib.h>

/* Constants, representation of states */
#define ALIVE 'X'
#define DEAD '.'

/* Declaration of data structure */
typedef struct
{
	char current;
	char next;
} cell;

typedef struct
{
	int rows;
	int cols;
	cell **cells;
} field;

// Function declarations

/* Description:	Print out the field
 *
 * Input:	Pointer to field
 * Output:	Nothing
 */

void print_field(field *the_field);


/* Description: count number of alive neighbors of a certain cell
 *
 * Input:	 row och column of a cell, pointer to field
 * Output:	 number of alive neighbors a cell has
 */

int count_alive_neighbors(int row, int col, field *the_field);


/* Description:	Update the field's next generation according to rules
 *
 * Input:		The field array and its size
 * Output:		Nothing
 */

void update_next_generation(field *the_field);


/* Description:	Update the field with next generation
 *
 * Input:	The field array and its size
 * Output:	Nothing
 */

void update_field_with_next_generation(field *the_field);


/* Description:	Print the menu
 *
 * Input:	Nothing
 * Output:	Nothing
 */

void print_menu(void);


/* Description:	Allocate memory for data thats read from the file
 * Input:	Pointer to a field, number of rows and columns
 * Output:	Nothing
 */

void allocate_field(field *the_field, int rows, int cols);


/* Description:	Deallocate memory of a field
 * Input:	Pointer to the field
 * Output:	Nothing
 */

void destroy_field(field *the_field);

#endif