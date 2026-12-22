#include "shell.h"

/**
 * string_length - Count the characters of a string
 * @string: String to measure
 *
 * Return: Number of characters
 */
size_t string_length(char *string)
{
	size_t length = 0;

	while (string[length] != '\0')
		length++;

	return (length);
}

/**
 * strings_equal - Compare two strings
 * @first: First string
 * @second: Second string
 *
 * Return: 1 if they are the same, 0 otherwise
 */
int strings_equal(char *first, char *second)
{
	while (*first != '\0' && *first == *second)
	{
		first++;
		second++;
	}

	return (*first == *second);
}

/**
 * contains - Look for a character in a string
 * @string: String to search
 * @character: Character to look for
 *
 * Return: 1 if the character is in the string, 0 otherwise
 */
int contains(char *string, char character)
{
	while (*string != '\0' && *string != character)
		string++;

	return (*string != '\0');
}

/**
 * copy_characters - Copy characters from one place to another
 * @destination: Where to write
 * @source: Where to read
 * @size: Number of characters to copy
 */
void copy_characters(char *destination, char *source, size_t size)
{
	size_t i;

	for (i = 0; i < size; i++)
		destination[i] = source[i];
}

/**
 * duplicate_string - Make an allocated copy of a string
 * @string: String to copy
 *
 * Return: Allocated copy or NULL on failure
 */
char *duplicate_string(char *string)
{
	size_t size = string_length(string) + 1;
	char *copy = malloc(size);

	if (copy != NULL)
		copy_characters(copy, string, size);

	return (copy);
}
