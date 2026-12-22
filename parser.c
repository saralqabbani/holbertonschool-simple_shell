#include "shell.h"

/**
 * store - Add a character to the text of the words
 * @words: Words being built
 * @character: Character to add
 */
static void store(words_t *words, char character)
{
	char *new;

	if (words->length == words->size)
	{
		new = malloc(words->size * 2 + WORDS_SIZE);
		if (new == NULL)
		{
			words->failed = 1;
			return;
		}
		copy_characters(new, words->text, words->length);
		free(words->text);
		words->text = new;
		words->size = words->size * 2 + WORDS_SIZE;
	}

	words->text[words->length] = character;
	words->length++;
}

/**
 * add_character - Add a character to the current word
 * @words: Words being built
 * @character: Character to add
 * @quote: Quote around the character or '\0' if there is none
 *
 * Description: A blank that is not between quotes ends the word. A quote
 * starts a word, even if there is nothing between the quotes
 */
static void add_character(words_t *words, char character, char quote)
{
	if (quote == '\0' && contains(BLANKS, character))
	{
		if (words->open)
			store(words, '\0');
		words->open = 0;
		return;
	}

	if (!words->open)
		words->count++;
	words->open = 1;
	if (character != '\0')
		store(words, character);
}

/**
 * add_variable - Add the value of a variable to the current word
 * @words: Words being built
 * @text: Text that follows the $
 * @quote: Quote around the variable or '\0' if there is none
 * @shell: State of the shell
 *
 * Return: Number of characters in the name of the variable
 */
static size_t add_variable(words_t *words, char *text, char quote,
	shell_t *shell)
{
	char number[32], *value = number, saved;
	size_t size = 1;

	if (*text == '?')
		sprintf(number, "%d", shell->status);
	else if (*text == '$')
		sprintf(number, "%lu", (unsigned long)getpid());
	else
	{
		size = 0;
		while (text[size] == '_' ||
		       (text[size] >= 'a' && text[size] <= 'z') ||
		       (text[size] >= 'A' && text[size] <= 'Z') ||
		       (size > 0 && text[size] >= '0' && text[size] <= '9'))
			size++;

		saved = text[size];
		text[size] = '\0';
		value = size == 0 ? "$" : get_variable(text);
		text[size] = saved;
	}

	for (; value != NULL && *value != '\0'; value++)
		add_character(words, *value, quote);

	return (size);
}

/**
 * split_words - Make the array of arguments from the words
 * @words: Words, one after the other
 *
 * Return: Array of arguments or NULL on failure
 */
static char **split_words(words_t *words)
{
	char **args = NULL, *text = words->text;
	size_t i;

	if (!words->failed)
		args = malloc((words->count + 1) * sizeof(char *));
	if (args == NULL || words->count == 0)
		free(words->text);
	if (args == NULL)
		return (NULL);

	for (i = 0; i < words->count; i++)
	{
		args[i] = text;
		text += string_length(text) + 1;
	}

	args[i] = NULL;
	return (args);
}

/**
 * parse_command - Split a command into arguments
 * @text: Text of the command
 * @shell: State of the shell
 *
 * Description: Quotes are removed and variables are replaced. All the
 * arguments are in one allocated block, which starts at the first one
 *
 * Return: Array of arguments or NULL on failure
 */
char **parse_command(char *text, shell_t *shell)
{
	words_t words = {NULL, 0, 0, 0, 0, 0};
	char quote = '\0';

	for (; *text != '\0' && !words.failed; text++)
	{
		if (quote != '\0' && *text == quote)
			quote = '\0';
		else if (quote == '\0' && contains(QUOTES, *text))
		{
			quote = *text;
			add_character(&words, '\0', quote);
		}
		else if (*text == '$' && quote != '\'')
			text += add_variable(&words, text + 1, quote, shell);
		else
			add_character(&words, *text, quote);
	}

	/* A blank ends the last word */
	add_character(&words, ' ', '\0');
	return (split_words(&words));
}
