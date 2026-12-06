#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

struct valcount {
	int value;
	int count;
};

void readfile(FILE *file, struct valcount **v_tab_ptr, size_t *count_ptr,
	      size_t *n_ptr)
{
	if (!v_tab_ptr || !count_ptr)
		return;

	char *line = NULL;
	size_t size = 0;
	size_t count = *count_ptr;
	struct valcount *v_tab = *v_tab_ptr;
	size_t n = *n_ptr;
	while (1) {
		ssize_t nread = 0;
		if ((nread = getline(&line, &size, file)) == -1) {
			if (!errno)
				break;
			perror("getline");
			fclose(file);
			free(v_tab);
			free(line);
			exit(EXIT_FAILURE);
		}
		int l = (int)strtol(line, NULL, 10);
		size_t i = 0;
		for (; i < n; i++) {
			if (v_tab[i].value == l){
				v_tab[i].count++;
				break ;
			}
		}
		if (i < n)
			continue ;
		if (i == count) {
			count += 1024;
			struct valcount *tmp =
			    calloc(count, sizeof(struct valcount));
			if (!tmp) {
				free(v_tab);
				free(line);
				perror("realloc");
				exit(EXIT_FAILURE);
			}
			memmove(tmp, v_tab,
				(count - 1024) * sizeof(struct valcount));
			free(v_tab);
			v_tab = tmp;
		}
		if (i == n) {
			n++;
			v_tab[i].value = l;
			v_tab[i].count = 1;
		}
	}
	free(line);
	*count_ptr = count;
	*v_tab_ptr = v_tab;
	*n_ptr = n;
}

struct valcount *winner(struct valcount *v_tab, size_t n)
{
	struct valcount *ret = v_tab;
	for (size_t i = 0; i < n; i++) {
		if (ret->count > v_tab[i].count && v_tab[i].count != 0)
			ret = v_tab + i;
	}
	return ret;
}

int main(int argc, char *argv[])
{
	if (argc != 2) {
		fprintf(stderr, "Usage:%s input.txt\n", argv[0]);
		exit(EXIT_FAILURE);
	}
	size_t count = 2048;
	size_t n = 0;
	struct valcount *v_tab = calloc(count, sizeof(struct valcount));
	if (!v_tab) {
		perror("calloc");
		exit(EXIT_FAILURE);
	}
	FILE *file = fopen(argv[1], "r");
	if (!file) {
		perror("fopen");
		free(v_tab);
		exit(EXIT_FAILURE);
	}
	readfile(file, &v_tab, &count, &n);
	struct valcount *win[3] = { };
	int ret = 1;
	for (size_t i = 0; i < 3; i++) {
		win[i] = winner(v_tab, n);
		printf("value:%d,count:%d\n", win[i]->value, win[i]->count);
		ret *= win[i]->value;
		win[i]->count = 0;
	}
	printf("ret = %d\n", ret);
	free(v_tab);
	fclose(file);
}
