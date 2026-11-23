/*
GOAT_SEARCH.C

The GOAT H1 settings matcher.  Build makes one malloc'd, immutable block; the
per-keystroke function only uses its caller's arrays and fixed stack storage.
*/

#include "goat_search.h"

#include <stdlib.h>
#include <string.h>

#define GOAT_QUERY_LENGTH 127
#define GOAT_WORD_LENGTH 63
#define GOAT_TERMS 16
#define GOAT_ALTERNATIVES 8
#define GOAT_PHRASE_WORDS 16

#define GOAT_RESULT_CUT 70
#define GOAT_DESC_SCORE 72
#define GOAT_LABEL_WHOLE 120
#define GOAT_TAG_WHOLE 110
#define GOAT_LABEL_PHRASE 100
#define GOAT_TAG_PHRASE 90
#define GOAT_LABEL_WORD 95
#define GOAT_TAG_WORD 85
#define GOAT_WHOLE_PREFIX 80
#define GOAT_WORD_PREFIX 74
#define GOAT_FUZZY 40

struct goat_search_entry
{
	char *label_sq;
	char **label_words;
	long label_word_count;
	char **tag_sq;
	char ***tag_words;
	long *tag_word_count;
	long tag_count;
	char **all_words;
	long all_word_count;
	char **desc_words;
	long desc_word_count;
	int label;
};

struct goat_search_index
{
	struct goat_search_row const *rows;
	struct goat_search_symptom const *symptoms;
	long row_count, symptom_count, value_count;
	struct goat_search_entry *row_entries, *value_both, *value_only, *symptom_entries;
};

struct goat_search_term
{
	int phrase;
	char word[GOAT_WORD_LENGTH + 1];
	char phrase_words[GOAT_PHRASE_WORDS][GOAT_WORD_LENGTH + 1];
	long phrase_count;
};

struct goat_search_parsed
{
	struct goat_search_term terms[GOAT_TERMS];
	long alternatives[GOAT_ALTERNATIVES][GOAT_TERMS];
	long alternative_count[GOAT_ALTERNATIVES], alternatives_count;
	long excludes[GOAT_TERMS], exclude_count, term_count;
};

/* whether a byte is an ASCII letter or digit */
static int goat_search_alnum(int character)
{
	return (character >= 'a' && character <= 'z') || (character >= 'A' && character <= 'Z') ||
		(character >= '0' && character <= '9');
}

/* folds one UTF-8 character where Python lower makes it ASCII, otherwise a separator */
static int goat_search_fold(char const **at)
{
	unsigned char const *text = (unsigned char const *)*at;
	int character;

	if (!*text)
		return 0;
	if (*text < 0x80)
	{
		(*at)++;
		character = *text;
		return character >= 'A' && character <= 'Z' ? character - 'A' + 'a' : character;
	}
	/* Python lower maps KELVIN SIGN to k and LATIN CAPITAL I WITH DOT to i plus a dot. */
	if (text[0] == 0xe2 && text[1] && text[2] && text[1] == 0x84 && text[2] == 0xaa)
	{
		*at += 3;
		return 'k';
	}
	if (text[0] == 0xc4 && text[1] && text[1] == 0xb0)
	{
		*at += 2;
		return 'i';
	}
	/* A non-ASCII byte can never be an ASCII matcher character. */
	(*at)++;
	return 0;
}

/* copies a squeezed string, cut before its 64th matcher byte */
static char *goat_search_squeeze(char const *text, char **store)
{
	char *out = *store;
	char const *at = text ? text : "";
	long length = 0;

	while (*at)
	{
		int character = goat_search_fold(&at);

		if ((character >= 'a' && character <= 'z') || (character >= '0' && character <= '9'))
		{
			if (length < GOAT_WORD_LENGTH)
				out[length++] = (char)character;
		}
	}
	out[length++] = 0;
	*store += length;
	return out;
}

/* makes the slash and plus words of text, each cut before its 64th matcher byte */
static long goat_search_words(char const *text, char **words, char **store)
{
	char const *at = text ? text : "";
	long count = 0;

	while (*at)
	{
		char *out;
		long length = 0;
		int character;

		for (;;)
		{
			char const *before = at;

			character = goat_search_fold(&at);
			if (goat_search_alnum(character) || character == '/' || character == '+')
			{
				at = before;
				break;
			}
			if (!*before)
				return count;
		}
		out = *store;
		while (*at)
		{
			char const *before = at;

			character = goat_search_fold(&at);
			if (!(goat_search_alnum(character) || character == '/' || character == '+'))
			{
				at = before;
				break;
			}
			if (length < GOAT_WORD_LENGTH)
				out[length++] = (char)character;
			/* Python lower makes U+0130 an i then a combining dot, which ends the word. */
			if ((unsigned char)before[0] == 0xc4)
				break;
		}
		out[length++] = 0;
		words[count++] = out;
		*store += length;
	}
	return count;
}

/* whether a word belongs to the description stop set */
static int goat_search_stop(char const *word)
{
	static char const *const stops[] = { "which", "their", "there", "these", "those", "other", "about",
		"while", "where", "until", "after", "before", "makes", "sets", "shows", "every", "still",
		"being", "could", "would" };
	long index;

	for (index = 0; index < (long)(sizeof(stops) / sizeof(stops[0])); index++)
		if (!strcmp(word, stops[index]))
			return 1;
	return 0;
}

/* whether a pointer array already has this bytewise word */
static int goat_search_has(char **words, long count, char const *word)
{
	long index;

	for (index = 0; index < count; index++)
		if (!strcmp(words[index], word))
			return 1;
	return 0;
}

/* advances an arena cursor to an alignment suitable for pointers or longs */
static char *goat_search_align(char *at, size_t alignment)
{
	while ((size_t)at % alignment)
		at++;
	return at;
}

/* fills the compact data of one prepared search entry */
static void goat_search_entry(struct goat_search_entry *entry, char const *label, char const *const *tags,
	long tag_count, char const *desc, char ***pointers, char **store)
{
	long index, word, all_capacity;

	memset(entry, 0, sizeof(*entry));
	entry->label = label && label[0];
	entry->label_sq = goat_search_squeeze(label, store);
	*pointers = (char **)goat_search_align((char *)*pointers, sizeof(char *));
	entry->label_words = *pointers;
	*pointers += (label ? (long)strlen(label) + 1 : 1);
	entry->label_word_count = goat_search_words(label, entry->label_words, store);
	entry->tag_count = tag_count;
	*pointers = (char **)goat_search_align((char *)*pointers, sizeof(char *));
	entry->tag_sq = *pointers;
	*pointers += tag_count;
	*pointers = (char **)goat_search_align((char *)*pointers, sizeof(char **));
	entry->tag_words = (char ***)*pointers;
	*pointers += tag_count;
	*pointers = (char **)goat_search_align((char *)*pointers, sizeof(long));
	entry->tag_word_count = (long *)*pointers;
	*pointers = (char **)((char *)*pointers + tag_count * (long)sizeof(long));
	for (index = 0; index < tag_count; index++)
	{
		char const *tag = tags && tags[index] ? tags[index] : "";

		entry->tag_sq[index] = goat_search_squeeze(tag, store);
		*pointers = (char **)goat_search_align((char *)*pointers, sizeof(char *));
		entry->tag_words[index] = *pointers;
		*pointers += (long)strlen(tag) + 1;
		entry->tag_word_count[index] = goat_search_words(tag, entry->tag_words[index], store);
	}
	all_capacity = label ? (long)strlen(label) + 1 : 1;
	for (index = 0; index < tag_count; index++)
		all_capacity += (long)strlen(tags && tags[index] ? tags[index] : "") + 1;
	*pointers = (char **)goat_search_align((char *)*pointers, sizeof(char *));
	entry->all_words = *pointers;
	*pointers += all_capacity;
	for (word = 0; word < entry->label_word_count; word++)
		if (!goat_search_has(entry->all_words, entry->all_word_count, entry->label_words[word]))
			entry->all_words[entry->all_word_count++] = entry->label_words[word];
	for (index = 0; index < tag_count; index++)
		for (word = 0; word < entry->tag_word_count[index]; word++)
			if (!goat_search_has(entry->all_words, entry->all_word_count, entry->tag_words[index][word]))
				entry->all_words[entry->all_word_count++] = entry->tag_words[index][word];
	*pointers = (char **)goat_search_align((char *)*pointers, sizeof(char *));
	entry->desc_words = *pointers;
	*pointers += desc ? (long)strlen(desc) + 1 : 1;
	if (desc)
	{
		char **description;
		long descriptions;

		*pointers = (char **)goat_search_align((char *)*pointers, sizeof(char *));
		description = *pointers;
		*pointers += (long)strlen(desc) + 1;
		descriptions = goat_search_words(desc, description, store);
		for (word = 0; word < descriptions; word++)
			if (strlen(description[word]) >= 5 && !goat_search_stop(description[word]) &&
				!goat_search_has(entry->desc_words, entry->desc_word_count, description[word]))
				entry->desc_words[entry->desc_word_count++] = description[word];
	}
}

/* the restricted Damerau distance, with its Python early exits */
static long goat_search_osa(char const *a, char const *b, long limit)
{
	long prev2[GOAT_WORD_LENGTH + 1], prev[GOAT_WORD_LENGTH + 1], cur[GOAT_WORD_LENGTH + 1];
	long alen = (long)strlen(a), blen = (long)strlen(b), i, j;

	if (alen - blen > limit || blen - alen > limit)
		return limit + 1;
	for (j = 0; j <= blen; j++)
		prev[j] = j;
	for (i = 1; i <= alen; i++)
	{
		long smallest;

		cur[0] = i;
		smallest = cur[0];
		for (j = 1; j <= blen; j++)
		{
			long change = prev[j - 1] + (a[i - 1] != b[j - 1]);
			long insert = cur[j - 1] + 1;
			long remove = prev[j] + 1;

			cur[j] = change < insert ? change : insert;
			if (remove < cur[j])
				cur[j] = remove;
			if (i > 1 && j > 1 && a[i - 1] == b[j - 2] && a[i - 2] == b[j - 1] &&
				prev2[j - 2] + 1 < cur[j])
			{
				cur[j] = prev2[j - 2] + 1;
			}
			if (cur[j] < smallest)
				smallest = cur[j];
		}
		if (smallest > limit)
			return limit + 1;
		memcpy(prev2, prev, (blen + 1) * sizeof(long));
		memcpy(prev, cur, (blen + 1) * sizeof(long));
	}
	return prev[blen];
}

/* the typo allowance of a squeezed word */
static long goat_search_allow(char const *word)
{
	long length = (long)strlen(word);

	return length < 4 ? 0 : length < 8 ? 1 : 2;
}

/* whether phrase words occur next to each other in words */
static int goat_search_run(char **words, long count, struct goat_search_term const *term)
{
	long index, phrase;

	if (term->phrase_count > count)
		return 0;
	for (index = 0; index <= count - term->phrase_count; index++)
	{
		for (phrase = 0; phrase < term->phrase_count; phrase++)
			if (strcmp(words[index + phrase], term->phrase_words[phrase]))
				break;
		if (phrase == term->phrase_count)
			return 1;
	}
	return 0;
}

/* how one parsed term matches a prepared entry */
static long goat_search_term_score(struct goat_search_term const *term, struct goat_search_entry const *entry,
	int fuzzy, int desc)
{
	long index, word, allowance;
	char const *value = term->word;

	if (term->phrase)
	{
		if (entry->label && goat_search_run(entry->label_words, entry->label_word_count, term))
			return GOAT_LABEL_PHRASE;
		for (index = 0; index < entry->tag_count; index++)
			if (goat_search_run(entry->tag_words[index], entry->tag_word_count[index], term))
				return GOAT_TAG_PHRASE;
		return 0;
	}
	if (entry->label_sq[0] && !strcmp(value, entry->label_sq))
		return GOAT_LABEL_WHOLE;
	for (index = 0; index < entry->tag_count; index++)
		if (!strcmp(value, entry->tag_sq[index]))
			return GOAT_TAG_WHOLE;
	for (word = 0; word < entry->label_word_count; word++)
		if (!strcmp(value, entry->label_words[word]))
			return GOAT_LABEL_WORD;
	for (word = 0; word < entry->all_word_count; word++)
		if (!strcmp(value, entry->all_words[word]))
			return GOAT_TAG_WORD;
	if (strlen(value) >= 4)
	{
		if (entry->label_sq[0] && !strncmp(entry->label_sq, value, strlen(value)))
			return GOAT_WHOLE_PREFIX;
		for (index = 0; index < entry->tag_count; index++)
			if (!strncmp(entry->tag_sq[index], value, strlen(value)))
				return GOAT_WHOLE_PREFIX;
		for (word = 0; word < entry->all_word_count; word++)
			if (!strncmp(entry->all_words[word], value, strlen(value)))
				return GOAT_WORD_PREFIX;
	}
	if (desc)
		for (word = 0; word < entry->desc_word_count; word++)
			if (!strcmp(value, entry->desc_words[word]))
				return GOAT_DESC_SCORE;
	if (fuzzy && (allowance = goat_search_allow(value)) != 0)
	{
		for (word = 0; word < entry->all_word_count; word++)
			if (goat_search_osa(value, entry->all_words[word], allowance) <= allowance)
				return GOAT_FUZZY;
		for (index = 0; index < entry->tag_count; index++)
			if (goat_search_osa(value, entry->tag_sq[index], allowance) <= allowance)
				return GOAT_FUZZY;
	}
	return 0;
}

/* scores all alternatives, including non-fuzzy excludes and joined words */
static long goat_search_row_score(struct goat_search_parsed const *parsed, struct goat_search_entry const *entry,
	int fuzzy, char const *whole, int desc)
{
	long exclude, alternative, item, best = 0;

	for (exclude = 0; exclude < parsed->exclude_count; exclude++)
		if (goat_search_term_score(&parsed->terms[parsed->excludes[exclude]], entry, 0, 0))
			return 0;
	for (alternative = 0; alternative < parsed->alternatives_count; alternative++)
	{
		long count = parsed->alternative_count[alternative];
		long score = 1000000;
		char joined[GOAT_WORD_LENGTH + 1];
		long joined_length = 0;
		int joinable = count > 1;

		for (item = 0; item < count; item++)
		{
			struct goat_search_term const *term = &parsed->terms[parsed->alternatives[alternative][item]];

			if (term->phrase)
				joinable = 0;
			else if (joined_length < GOAT_WORD_LENGTH)
			{
				long length = (long)strlen(term->word);
				long copy = length < GOAT_WORD_LENGTH - joined_length ? length : GOAT_WORD_LENGTH - joined_length;

				memcpy(joined + joined_length, term->word, (size_t)copy);
				joined_length += copy;
			}
		}
		joined[joined_length] = 0;
		if (joinable && entry->label_sq[0] && !strcmp(joined, entry->label_sq))
		{
			if (GOAT_LABEL_WHOLE > best)
				best = GOAT_LABEL_WHOLE;
			continue;
		}
		if (joinable)
		{
			for (item = 0; item < entry->tag_count; item++)
				if (!strcmp(joined, entry->tag_sq[item]))
				{
					if (GOAT_TAG_WHOLE > best)
						best = GOAT_TAG_WHOLE;
					break;
				}
			if (item < entry->tag_count)
				continue;
		}
		for (item = 0; item < count; item++)
		{
			long found = goat_search_term_score(&parsed->terms[parsed->alternatives[alternative][item]], entry,
				fuzzy, desc);

			if (!found)
			{
				score = 0;
				break;
			}
			if (found < score)
				score = found;
		}
		if (score)
		{
			if (count > 1)
				score += 2;
			if (score > best)
				best = score;
		}
	}
	if (!best && fuzzy && whole && whole[0] && goat_search_allow(whole))
	{
		long allowance = goat_search_allow(whole);

		for (item = 0; item < entry->tag_count; item++)
			if (goat_search_osa(whole, entry->tag_sq[item], allowance) <= allowance)
				return GOAT_FUZZY;
		if (entry->label_sq[0] && goat_search_osa(whole, entry->label_sq, allowance) <= allowance)
			return GOAT_FUZZY;
	}
	return best;
}

/* the bytes of the white space at the start of text, as Python's str.isspace sees it (the query's tokens are
split at it), or 0 */
static long goat_search_space(char const *at)
{
	unsigned char const *text = (unsigned char const *)at;

	if ((*text >= 0x09 && *text <= 0x0d) || (*text >= 0x1c && *text <= 0x20))
		return 1;
	if (text[0] == 0xc2 && (text[1] == 0x85 || text[1] == 0xa0))
		return 2;
	if (text[0] == 0xe1 && text[1] == 0x9a && text[2] == 0x80)
		return 3;
	if (text[0] == 0xe2 && text[1] == 0x80 && ((text[2] >= 0x80 && text[2] <= 0x8a) || text[2] == 0xa8 ||
		text[2] == 0xa9 || text[2] == 0xaf))
		return 3;
	if (text[0] == 0xe2 && text[1] == 0x81 && text[2] == 0x9f)
		return 3;
	if (text[0] == 0xe3 && text[1] == 0x80 && text[2] == 0x80)
		return 3;
	return 0;
}

/* removes apostrophes and U+2019 before bounded parsing; a cut UTF-8 tail is only a separator */
static void goat_search_clean_query(char const *query, char *clean)
{
	long read = 0, written = 0;

	while (query && query[read] && read < GOAT_QUERY_LENGTH)
	{
		if (query[read] == '\'')
		{
			read++;
			continue;
		}
		if ((unsigned char)query[read] == 0xe2 && read + 2 < GOAT_QUERY_LENGTH && query[read + 1] &&
			query[read + 2] && (unsigned char)query[read + 1] == 0x80 && (unsigned char)query[read + 2] == 0x99)
		{
			read += 3;
			continue;
		}
		clean[written++] = query[read++];
	}
	clean[written] = 0;
}

/* stores a parsed word or phrase term if it has matcher letters */
static void goat_search_make_term(struct goat_search_parsed *parsed, char const *text, long length, int phrase,
	long alternative, int excluded)
{
	struct goat_search_term *term;
	char raw[GOAT_QUERY_LENGTH + 1];
	char made[GOAT_QUERY_LENGTH + 1];
	char *store = made;
	long index;

	if (parsed->term_count >= GOAT_TERMS)
		return;
	if (length > GOAT_QUERY_LENGTH)
		length = GOAT_QUERY_LENGTH;
	memcpy(raw, text, (size_t)length);
	raw[length] = 0;
	term = &parsed->terms[parsed->term_count];
	memset(term, 0, sizeof(*term));
	term->phrase = phrase;
	if (phrase)
	{
		char *temporary[GOAT_QUERY_LENGTH + 1];
		long count = goat_search_words(raw, temporary, &store);

		if (count > GOAT_PHRASE_WORDS)
			count = GOAT_PHRASE_WORDS;
		for (index = 0; index < count; index++)
			strcpy(term->phrase_words[index], temporary[index]);
		term->phrase_count = count;
	}
	else
	{
		char *squeezed = goat_search_squeeze(raw, &store);

		strcpy(term->word, squeezed);
	}
	if ((phrase && !term->phrase_count) || (!phrase && !term->word[0]))
		return;
	if (excluded)
		parsed->excludes[parsed->exclude_count++] = parsed->term_count;
	else if (alternative < GOAT_ALTERNATIVES && parsed->alternative_count[alternative] < GOAT_TERMS)
		parsed->alternatives[alternative][parsed->alternative_count[alternative]++] = parsed->term_count;
	else
		return;
	parsed->term_count++;
}

/* parses the Python regex tokens, retaining at most sixteen terms and eight alternatives */
static void goat_search_parse(char const *query, struct goat_search_parsed *parsed)
{
	char clean[GOAT_QUERY_LENGTH + 1];
	char const *at;
	long alternative = 0;

	memset(parsed, 0, sizeof(*parsed));
	goat_search_clean_query(query, clean);
	at = clean;
	while (*at)
	{
		char const *start;
		char const *quoted_end;
		long length;
		int excluded = 0, phrase = 0;

		while (*at && goat_search_space(at))
			at += goat_search_space(at);
		if (!*at)
			break;
		start = at;
		quoted_end = NULL;
		if (*at == '-' && at[1] == '"')
		{
			quoted_end = at + 2;
			while (*quoted_end && *quoted_end != '"')
				quoted_end++;
			if (!*quoted_end)
				quoted_end = NULL;
		}
		else if (*at == '"')
		{
			quoted_end = at + 1;
			while (*quoted_end && *quoted_end != '"')
				quoted_end++;
			if (!*quoted_end)
				quoted_end = NULL;
		}
		if (quoted_end)
			at = quoted_end + 1;
		else
			while (*at && !goat_search_space(at))
				at++;
		length = (long)(at - start);
		if (length == 2 && start[0] == 'O' && start[1] == 'R')
		{
			if (alternative + 1 < GOAT_ALTERNATIVES)
				alternative++;
			continue;
		}
		if (length > 1 && start[0] == '-')
		{
			excluded = 1;
			start++;
			length--;
		}
		if (length && start[0] == '"')
		{
			phrase = 1;
			start++;
			length--;
			if (length && start[length - 1] == '"')
				length--;
		}
		goat_search_make_term(parsed, start, length, phrase, alternative, excluded);
	}
	parsed->alternatives_count = alternative + 1;
	for (alternative = 0; alternative < parsed->alternatives_count; alternative++)
		if (parsed->alternative_count[alternative])
		{
			long place = 0;

			while (place < alternative && parsed->alternative_count[place])
				place++;
			if (place < alternative)
			{
				long item;

				parsed->alternative_count[place] = parsed->alternative_count[alternative];
				for (item = 0; item < parsed->alternative_count[alternative]; item++)
					parsed->alternatives[place][item] = parsed->alternatives[alternative][item];
				parsed->alternative_count[alternative] = 0;
			}
		}
	while (parsed->alternatives_count && !parsed->alternative_count[parsed->alternatives_count - 1])
		parsed->alternatives_count--;
}

/* inserts a row result in score-descending, row-ascending order */
static void goat_search_insert_result(struct goat_search_result *out, long *count, long cap, long row, long score)
{
	long place;

	if (cap <= 0)
		return;
	if (*count < cap)
		(*count)++;
	else if (score < out[*count - 1].score || (score == out[*count - 1].score && row > out[*count - 1].row))
		return;
	place = *count - 1;
	while (place > 0 && (out[place - 1].score < score ||
		(out[place - 1].score == score && out[place - 1].row > row)))
	{
		out[place] = out[place - 1];
		place--;
	}
	out[place].row = row;
	out[place].score = score;
}

/* inserts a value result in the Python tuple order */
static void goat_search_insert_value(struct goat_search_value *out, long *count, long cap, long row, long value,
	long score, struct goat_search_row const *rows)
{
	long place;

	if (cap <= 0)
		return;
	if (*count < cap)
		(*count)++;
	else
	{
		struct goat_search_value const *last = &out[*count - 1];
		int worse = score < last->score || (score == last->score && (row > last->row ||
			(row == last->row && (strcmp(rows[row].id, rows[last->row].id) > 0 ||
			(!strcmp(rows[row].id, rows[last->row].id) &&
			strcmp(rows[row].values[value], rows[last->row].values[last->value]) > 0)))));

		if (worse)
			return;
	}
	place = *count - 1;
	while (place > 0)
	{
		struct goat_search_value const *before = &out[place - 1];
		int later = before->score < score || (before->score == score && (before->row > row ||
			(before->row == row && (strcmp(rows[before->row].id, rows[row].id) > 0 ||
			(!strcmp(rows[before->row].id, rows[row].id) &&
			strcmp(rows[before->row].values[before->value], rows[row].values[value]) > 0)))));

		if (!later)
			break;
		out[place] = out[place - 1];
		place--;
	}
	out[place].row = row;
	out[place].value = value;
	out[place].score = score;
}

/* inserts a symptom result in score-descending, symptom-ascending order */
static void goat_search_insert_fix(struct goat_search_fix *out, long *count, long cap, long symptom, long score)
{
	long place;

	if (cap <= 0)
		return;
	if (*count < cap)
		(*count)++;
	else if (score < out[*count - 1].score ||
		(score == out[*count - 1].score && symptom > out[*count - 1].symptom))
		return;
	place = *count - 1;
	while (place > 0 && (out[place - 1].score < score ||
		(out[place - 1].score == score && out[place - 1].symptom > symptom)))
	{
		out[place] = out[place - 1];
		place--;
	}
	out[place].symptom = symptom;
	out[place].score = score;
}

/* the pointers and the characters goat_search_entry takes for one entry (its arrays' sizes with the alignment's
slack), added to the totals */
static void goat_search_entry_size(char const *label, char const *const *tags, long tag_count, char const *desc,
	size_t *pointers, size_t *characters)
{
	size_t label_length = label ? strlen(label) + 1 : 1;
	size_t tag_total = 0, desc_length = desc ? strlen(desc) + 1 : 1;
	long index;

	for (index = 0; index < tag_count; index++)
		tag_total += (tags && tags[index] ? strlen(tags[index]) : 0) + 1;
	/* the label's words, the tags' squeezed words, words' arrays and counts, their words, every word, and the
	description's words twice over */
	*pointers += label_length + 2 * (size_t)tag_count + (size_t)tag_count * sizeof(long) / sizeof(char *) + 1 +
		tag_total + label_length + tag_total + 2 * desc_length + 8;
	*characters += 2 * label_length + 2 * tag_total + desc_length + 8;
}

/* builds all row, value and symptom entries in a single owned allocation */
struct goat_search_index *goat_search_build(struct goat_search_row const *rows, long row_count,
	struct goat_search_symptom const *symptoms, long symptom_count)
{
	long row, value, symptom, values = 0;
	size_t entries, pointer_count = 0, character_bytes = 0, pointer_bytes, bytes;
	struct goat_search_index *index;
	char *at, *characters;
	char **pointers;

	if (!rows || row_count < 0 || symptom_count < 0)
		return NULL;
	for (row = 0; row < row_count; row++)
	{
		char const *one[1];

		goat_search_entry_size(rows[row].label, rows[row].tags, rows[row].tag_count, rows[row].layperson,
			&pointer_count, &character_bytes);
		for (value = 0; value < rows[row].value_count; value++)
		{
			values++;
			one[0] = rows[row].values[value];
			goat_search_entry_size(rows[row].label, one, 1, "", &pointer_count, &character_bytes);
			goat_search_entry_size("", one, 1, "", &pointer_count, &character_bytes);
		}
	}
	for (symptom = 0; symptom < symptom_count; symptom++)
		goat_search_entry_size(symptoms[symptom].symptom, symptoms[symptom].phrases, symptoms[symptom].phrase_count,
			"", &pointer_count, &character_bytes);
	entries = (size_t)(row_count + 2 * values + symptom_count);
	pointer_bytes = pointer_count * sizeof(char *) + sizeof(char *);
	character_bytes += 8;
	bytes = sizeof(*index) + entries * sizeof(struct goat_search_entry) + sizeof(void *) + pointer_bytes +
		character_bytes;
	index = (struct goat_search_index *)malloc(bytes);
	if (!index)
		return NULL;
	memset(index, 0, sizeof(*index));
	index->rows = rows;
	index->symptoms = symptoms;
	index->row_count = row_count;
	index->symptom_count = symptom_count;
	index->value_count = values;
	at = (char *)(index + 1);
	index->row_entries = (struct goat_search_entry *)at;
	at += row_count * (long)sizeof(*index->row_entries);
	index->value_both = (struct goat_search_entry *)at;
	at += values * (long)sizeof(*index->value_both);
	index->value_only = (struct goat_search_entry *)at;
	at += values * (long)sizeof(*index->value_only);
	index->symptom_entries = (struct goat_search_entry *)at;
	at += symptom_count * (long)sizeof(*index->symptom_entries);
	while ((size_t)at % sizeof(void *))
		at++;
	pointers = (char **)at;
	characters = at + pointer_bytes;
	for (row = 0; row < row_count; row++)
		goat_search_entry(&index->row_entries[row], rows[row].label, rows[row].tags, rows[row].tag_count,
			rows[row].layperson, &pointers, &characters);
	value = 0;
	for (row = 0; row < row_count; row++)
		for (symptom = 0; symptom < rows[row].value_count; symptom++, value++)
		{
			char const *one[1];

			one[0] = rows[row].values[symptom];
			goat_search_entry(&index->value_both[value], rows[row].label, one, 1, "", &pointers, &characters);
			goat_search_entry(&index->value_only[value], "", one, 1, "", &pointers, &characters);
		}
	for (symptom = 0; symptom < symptom_count; symptom++)
		goat_search_entry(&index->symptom_entries[symptom], symptoms[symptom].symptom, symptoms[symptom].phrases,
			symptoms[symptom].phrase_count, "", &pointers, &characters);
	return index;
}

void goat_search_free(struct goat_search_index *index)
{
	free(index);
}

/* searches prepared entries and writes the four independently ranked output groups */
void goat_search(struct goat_search_index const *index, char const *query, long cap, struct goat_search_output *out)
{
	struct goat_search_parsed parsed;
	char whole[GOAT_WORD_LENGTH + 1];
	char fix_whole[GOAT_WORD_LENGTH + 1];
	char *whole_store = whole;
	char *fix_store = fix_whole;
	long row, value, symptom, pair = 0;
	int plain;

	if (!out)
		return;
	out->result_count = out->did_you_mean_count = out->value_count = out->fix_count = 0;
	if (!index || !query || cap <= 0 || !out->results || !out->did_you_mean || !out->values || !out->fixes)
		return;
	goat_search_parse(query, &parsed);
	if (!parsed.alternatives_count)
		return;
	plain = !parsed.exclude_count && parsed.alternatives_count == 1;
	if (plain)
		for (value = 0; value < parsed.alternative_count[0]; value++)
			if (parsed.terms[parsed.alternatives[0][value]].phrase)
				plain = 0;
	whole[0] = 0;
	goat_search_squeeze(query, &fix_store);
	if (plain)
		goat_search_squeeze(query, &whole_store);
	for (row = 0; row < index->row_count; row++)
	{
		long score = goat_search_row_score(&parsed, &index->row_entries[row], 0, "", 0);

		if (score >= GOAT_RESULT_CUT)
			goat_search_insert_result(out->results, &out->result_count, cap, row, score);
	}
	if (!out->result_count)
		for (row = 0; row < index->row_count; row++)
		{
			long score = goat_search_row_score(&parsed, &index->row_entries[row], 0, "", 1);

			if (score >= GOAT_RESULT_CUT)
				goat_search_insert_result(out->results, &out->result_count, cap, row, score);
		}
	for (row = 0; row < index->row_count; row++)
	{
		long score;
		int present = 0;

		for (value = 0; value < out->result_count; value++)
			if (out->results[value].row == row)
				present = 1;
		if (present)
			continue;
		score = goat_search_row_score(&parsed, &index->row_entries[row], 1, whole, 0);
		if (score)
			goat_search_insert_result(out->did_you_mean, &out->did_you_mean_count, cap < 5 ? cap : 5, row, score);
	}
	for (row = 0; row < index->row_count; row++)
		for (value = 0; value < index->rows[row].value_count; value++, pair++)
		{
			long alternative, best = 0;
			int excluded = 0;

			for (alternative = 0; alternative < parsed.exclude_count; alternative++)
				if (goat_search_term_score(&parsed.terms[parsed.excludes[alternative]], &index->value_both[pair], 0, 0))
					excluded = 1;
			for (alternative = 0; alternative < parsed.alternatives_count; alternative++)
			{
				long item, minimum = 1000000;
				int hits_value = 0;

				for (item = 0; item < parsed.alternative_count[alternative]; item++)
				{
					long score = goat_search_term_score(&parsed.terms[parsed.alternatives[alternative][item]],
						&index->value_both[pair], 0, 0);
					if (!score)
					{
						minimum = 0;
						break;
					}
					if (score < minimum)
						minimum = score;
					if (goat_search_term_score(&parsed.terms[parsed.alternatives[alternative][item]],
						&index->value_only[pair], 0, 0))
						hits_value = 1;
				}
				if (minimum && hits_value && minimum > best)
					best = minimum;
			}
			if (!excluded && best >= GOAT_RESULT_CUT)
				goat_search_insert_value(out->values, &out->value_count, cap, row, value, best, index->rows);
		}
	for (symptom = 0; symptom < index->symptom_count; symptom++)
	{
		long score = goat_search_row_score(&parsed, &index->symptom_entries[symptom], 0, "", 0);

		if (!score)
			score = goat_search_row_score(&parsed, &index->symptom_entries[symptom], 1, fix_whole, 0);
		if (score)
			goat_search_insert_fix(out->fixes, &out->fix_count, cap, symptom, score);
	}
}
