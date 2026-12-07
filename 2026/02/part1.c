#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
	if (argc != 2) {
		fprintf(stderr, "Usage:%s input\n", argv[0]);
		exit(EXIT_FAILURE);
	}
	FILE *file = fopen(argv[1], "r");
	if (!file) {
		perror("fopen");
		exit(EXIT_FAILURE);
	}
	char *line = NULL;
	size_t size = 0;
	if (getline(&line, &size, file) == -1) {
		fclose(file);
		fprintf(stderr, "Error reading input file\n");
		exit(EXIT_FAILURE);
	}
	fclose(file);
	file = NULL;
	int len = 0;
	for (; line[len] && line[len] != '\n'; len++) {
		switch (line[len]) {
		case 'r':
			line[len] = 0;
			break;
		case 'o':
			line[len] = 1;
			break;
		case 'y':
			line[len] = 2;
			break;
		case 'g':
			line[len] = 3;
			break;
		case 'b':
			line[len] = 4;
			break;
		case 'v':
			line[len] = 5;
			break;
		default:
			fprintf(stderr, "Unknown character `%c`\n", line[len]);
			free(line);
			exit(EXIT_FAILURE);
			break;
		}
	}
	int dist = 0;
	int pos = 0;
	for (int i = 0; i < len; i++) {
		pos++;
		dist++;
		while (pos % 6 != (int)line[i]) {
			dist++;
			pos++;
		}
		printf("Move to %d\n", pos);
	}
	printf("Distance : %d\n", dist);

}
