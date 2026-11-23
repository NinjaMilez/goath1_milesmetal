/*
GOAT_SEARCH_DRIVER.C

The asset-free harness driver for goat_search.c.  The data loader may allocate;
the noalloc mode counts only allocator calls made while goat_search runs.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static long goat_driver_allocations;

static void *goat_driver_real_malloc(size_t size) { return malloc(size); }
static void *goat_driver_real_calloc(size_t count, size_t size) { return calloc(count, size); }
static void *goat_driver_real_realloc(void *at, size_t size) { return realloc(at, size); }
static void goat_driver_real_free(void *at) { free(at); }
static void *goat_driver_malloc(size_t size) { goat_driver_allocations++; return goat_driver_real_malloc(size); }
void *goat_driver_calloc(size_t count, size_t size) { goat_driver_allocations++; return goat_driver_real_calloc(count, size); }
void *goat_driver_realloc(void *at, size_t size) { goat_driver_allocations++; return goat_driver_real_realloc(at, size); }
static void goat_driver_free(void *at) { goat_driver_allocations++; goat_driver_real_free(at); }

#define malloc(size) goat_driver_malloc(size)
#define calloc(count, size) goat_driver_calloc(count, size)
#define realloc(at, size) goat_driver_realloc(at, size)
#define free(at) goat_driver_free(at)
#include "goat_search.c"
#undef malloc
#undef calloc
#undef realloc
#undef free

struct goat_driver_data
{
	struct goat_search_row *rows;
	long row_count;
	struct goat_search_symptom *symptoms;
	long symptom_count;
};

/* duplicates a narrow or UTF-8 string for the test data model */
static char *goat_driver_copy(char const *text)
{
	char *copy = malloc(strlen(text) + 1);

	if (!copy)
		return NULL;
	strcpy(copy, text);
	return copy;
}

/* splits a unit-separator list, owning both its pointer array and strings */
static char const **goat_driver_list(char const *text, long *count)
{
	char *copy = goat_driver_copy(text);
	char *at = copy, *next;
	char const **list = NULL;

	*count = 0;
	if (!copy || !copy[0])
	{
		free(copy);
		return NULL;
	}
	for (;;)
	{
		next = strchr(at, 0x1f);
		if (next)
			*next = 0;
		list = (char const **)realloc((void *)list, (size_t)(*count + 1) * sizeof(*list));
		if (!list)
			return NULL;
		list[*count] = goat_driver_copy(at);
		(*count)++;
		if (!next)
			break;
		at = next + 1;
	}
	free(copy);
	return list;
}

/* returns the fields of one tab-separated loader line, including empty fields */
static int goat_driver_fields(char *line, char **fields, int maximum)
{
	int count = 0;

	fields[count++] = line;
	while (*line && count < maximum)
	{
		if (*line == '\t')
		{
			*line = 0;
			fields[count++] = line + 1;
		}
		line++;
	}
	return count;
}

/* reads the R and S records made by test_goat_search.py */
static int goat_driver_read_data(char const *name, struct goat_driver_data *data)
{
	FILE *file = fopen(name, "rb");
	char line[65536];

	memset(data, 0, sizeof(*data));
	if (!file)
		return 0;
	while (fgets(line, sizeof(line), file))
	{
		char *fields[6];
		int count;
		long length = (long)strlen(line);

		while (length && (line[length - 1] == '\n' || line[length - 1] == '\r'))
			line[--length] = 0;
		count = goat_driver_fields(line, fields, 6);
		if (count == 6 && !strcmp(fields[0], "R"))
		{
			struct goat_search_row *row;

			data->rows = (struct goat_search_row *)realloc(data->rows,
				(size_t)(data->row_count + 1) * sizeof(*data->rows));
			if (!data->rows)
				return 0;
			row = &data->rows[data->row_count++];
			memset(row, 0, sizeof(*row));
			row->id = goat_driver_copy(fields[1]);
			row->label = goat_driver_copy(fields[2]);
			row->layperson = goat_driver_copy(fields[3]);
			row->tags = goat_driver_list(fields[4], &row->tag_count);
			row->values = goat_driver_list(fields[5], &row->value_count);
		}
		else if (count == 4 && !strcmp(fields[0], "S"))
		{
			struct goat_search_symptom *symptom;

			data->symptoms = (struct goat_search_symptom *)realloc(data->symptoms,
				(size_t)(data->symptom_count + 1) * sizeof(*data->symptoms));
			if (!data->symptoms)
				return 0;
			symptom = &data->symptoms[data->symptom_count++];
			memset(symptom, 0, sizeof(*symptom));
			symptom->symptom = goat_driver_copy(fields[1]);
			symptom->phrases = goat_driver_list(fields[2], &symptom->phrase_count);
			symptom->ids = goat_driver_list(fields[3], &symptom->id_count);
		}
	}
	fclose(file);
	return 1;
}

/* frees the test-only data model after its index has gone away */
static void goat_driver_free_data(struct goat_driver_data *data)
{
	long row, item;

	for (row = 0; row < data->row_count; row++)
	{
		free((void *)data->rows[row].id);
		free((void *)data->rows[row].label);
		free((void *)data->rows[row].layperson);
		for (item = 0; item < data->rows[row].tag_count; item++) free((void *)data->rows[row].tags[item]);
		for (item = 0; item < data->rows[row].value_count; item++) free((void *)data->rows[row].values[item]);
		free((void *)data->rows[row].tags);
		free((void *)data->rows[row].values);
	}
	for (row = 0; row < data->symptom_count; row++)
	{
		free((void *)data->symptoms[row].symptom);
		for (item = 0; item < data->symptoms[row].phrase_count; item++) free((void *)data->symptoms[row].phrases[item]);
		for (item = 0; item < data->symptoms[row].id_count; item++) free((void *)data->symptoms[row].ids[item]);
		free((void *)data->symptoms[row].phrases);
		free((void *)data->symptoms[row].ids);
	}
	free(data->rows);
	free(data->symptoms);
}

/* reads the query lines without treating an empty query as absent */
static char **goat_driver_queries(char const *name, long *count)
{
	FILE *file = fopen(name, "rb");
	char line[65536];
	char **queries = NULL;

	*count = 0;
	if (!file)
		return NULL;
	while (fgets(line, sizeof(line), file))
	{
		long length = (long)strlen(line);

		while (length && (line[length - 1] == '\n' || line[length - 1] == '\r')) line[--length] = 0;
		queries = (char **)realloc(queries, (size_t)(*count + 1) * sizeof(*queries));
		if (!queries)
			return NULL;
		queries[*count] = goat_driver_copy(line);
		(*count)++;
	}
	fclose(file);
	return queries;
}

/* prints one search in the line-oriented protocol expected by the Python test */
static void goat_driver_print(struct goat_driver_data const *data, char const *query, struct goat_search_output const *out)
{
	long index, item;

	printf("Q\t%s\n", query);
	for (index = 0; index < out->result_count; index++)
		printf("r\t%s\t%ld\n", data->rows[out->results[index].row].id, out->results[index].score);
	for (index = 0; index < out->did_you_mean_count; index++)
		printf("d\t%s\t%ld\n", data->rows[out->did_you_mean[index].row].id, out->did_you_mean[index].score);
	for (index = 0; index < out->value_count; index++)
		printf("v\t%s\t%s\t%ld\n", data->rows[out->values[index].row].id,
			data->rows[out->values[index].row].values[out->values[index].value], out->values[index].score);
	for (index = 0; index < out->fix_count; index++)
	{
		struct goat_search_symptom const *symptom = &data->symptoms[out->fixes[index].symptom];

		printf("f\t%s\t%ld\t", symptom->symptom, out->fixes[index].score);
		for (item = 0; item < symptom->id_count; item++) printf("%s%s", item ? "," : "", symptom->ids[item]);
		printf("\n");
	}
	printf(".\n");
}

int main(int argc, char **argv)
{
	char const *mode = "run", *data_name, *query_name;
	struct goat_driver_data data;
	struct goat_search_index *index;
	char **queries;
	long query_count, query, repeat;
	struct goat_search_result results[20], dym[20];
	struct goat_search_value values[20];
	struct goat_search_fix fixes[20];
	struct goat_search_output out;
	clock_t started;

	if (argc == 4)
	{
		mode = argv[1]; data_name = argv[2]; query_name = argv[3];
	}
	else if (argc == 3)
	{
		data_name = argv[1]; query_name = argv[2];
	}
	else
	{
		fprintf(stderr, "usage: goat_search [bench|noalloc] data queries\n");
		return 2;
	}
	if (!goat_driver_read_data(data_name, &data)) return 2;
	index = goat_search_build(data.rows, data.row_count, data.symptoms, data.symptom_count);
	queries = goat_driver_queries(query_name, &query_count);
	if (!index || !queries) return 2;
	out.results = results; out.did_you_mean = dym; out.values = values; out.fixes = fixes;
	if (!strcmp(mode, "bench"))
	{
		started = clock();
		for (repeat = 0; repeat < 200; repeat++) for (query = 0; query < query_count; query++) goat_search(index, queries[query], 20, &out);
		printf("%.3f microseconds per query\n", query_count ? (double)(clock() - started) * 1000000.0 /
			(CLOCKS_PER_SEC * query_count * 200) : 0.0);
	}
	else
	{
		for (query = 0; query < query_count; query++)
		{
			goat_driver_allocations = 0;
			goat_search(index, queries[query], 20, &out);
			if (!strcmp(mode, "noalloc") && goat_driver_allocations)
			{
				fprintf(stderr, "allocated %ld times while searching\n", goat_driver_allocations);
				return 1;
			}
			goat_driver_print(&data, queries[query], &out);
		}
	}
	for (query = 0; query < query_count; query++) free(queries[query]);
	free(queries);
	goat_search_free(index);
	goat_driver_free_data(&data);
	return 0;
}
