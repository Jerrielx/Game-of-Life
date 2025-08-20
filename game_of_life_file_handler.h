/*
 * Imperativ programmering (C)
 * Spring 25
 * Mastery test 9
 *
 * File:         game_of_life_file_handler.c
 * Description:  Declaration of 2 new function that take care of files
 * Author:	 Jerry Cheung
 * CS username:	 hed21jcg
 * Date:	 2025-03-25
 * Input:        Nothing
 * Output:       Nothing
 *
 *
 *
 */

#ifndef game_of_life_file_handler_h
#define game_of_life_file_handler_h

#include <stdio.h>
#include <stdlib.h>
#include "game_of_life.h"

// function declarations


/* Description:	Loads a configuration to the field structure from a
 * 		file. It is the responsibility of the caller to
 * 		deallocate the dynamically allocated memory in the field
 * 		structure through a call to the function destroy_field.
 * 		The file pointed to by fp is closed.
 * Input:	A pointer to where the created field structure should be
 * 		assigned and a file pointer to the file with the initial
 * 		configuration.
 * Output:	Returns 0 on success, the field structure is created
 * 		with the configuration from the file.
 * 		Returns a none-zero value on failure.
 */

int load_config_from_file(field *the_field, FILE *fp);


/* Description:	Saves the current configuration of the field to a
 * 		specified file. The file pointed to by fp is closed.
 * Input:	The field structure and a file pointer to the file
 * 		where the final configuration should be saved.
 * Output:	Returns 0 on success, the current configuration in the
 * 		field is written to the file.
 * 		Returns a none-zero value on failure.
 */

int save_config_to_file(const field the_field, FILE *fp);

#endif