/*
GOAT_SEARCH.H

The bounded, allocation-free-at-search-time settings matcher.
*/

#ifndef GOAT_SEARCH_H
#define GOAT_SEARCH_H

struct goat_search_row
{
	char const *id, *label, *layperson;
	char const *const *tags;
	long tag_count;
	char const *const *values;
	long value_count;
};

struct goat_search_symptom
{
	char const *symptom;
	char const *const *phrases;
	long phrase_count;
	char const *const *ids;
	long id_count;
};

struct goat_search_index;

/* builds the immutable index in one malloc'd block; returns NULL if it cannot */
struct goat_search_index *goat_search_build(struct goat_search_row const *rows, long row_count,
	struct goat_search_symptom const *symptoms, long symptom_count);
void goat_search_free(struct goat_search_index *index);

struct goat_search_result { long row, score; };
struct goat_search_value { long row, value, score; };
struct goat_search_fix { long symptom, score; };

struct goat_search_output
{
	struct goat_search_result *results;
	long result_count;
	struct goat_search_result *did_you_mean;
	long did_you_mean_count;
	struct goat_search_value *values;
	long value_count;
	struct goat_search_fix *fixes;
	long fix_count;
};

/* searches an index without allocating; every supplied array has capacity cap */
void goat_search(struct goat_search_index const *index, char const *query, long cap,
	struct goat_search_output *out);

#endif
