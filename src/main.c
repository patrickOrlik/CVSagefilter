#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define LINE_MAX 100
#define DELIM "," // CSV delimiter

char *ifile, *ofile;
unsigned filter_age_max;
FILE *istream, *ostream;

//#define USAGE                                                                 \

const char USAGE[] =
    R"(Filters CSV rows, keeping only those with provided maximum age
%1$s max-age [input-file] [output-file]
Example: 
%1$s max-age input.csv output.csv
%1$s max-age input.csv (output to stdout)
%1$s max-age           (input from stdin, output to stdout)
)";

void filter_stream(FILE *istream, FILE *ostream) {
  char line[LINE_MAX];
  char *fgets_return;
  char *name, *age_str;
  unsigned int line_no = 0;

  while ((fgets_return = fgets(line, LINE_MAX, istream))
         // Read a line from `istream` and assign the return value to
         // `fgets_return`

  ) {
    ++line_no;

    if (fgets_return && *fgets_return != '\n') {
      if (strlen(line) > 1) {
        // Assign `name` and `age_str` using `strtok`.m.
        name = strtok(line, DELIM);
        age_str = strtok(NULL, DELIM);

        if (!age_str) {
          // Error message
          fprintf(stderr, "Error:age missing on line No. %u\n", line_no);
          continue;
        }
        if (!name) {
          fprintf(stderr, "Error:Name missing on line No. %u \n", line_no);
          continue;
        }
      }
    } else {
      fprintf(stderr, "Error: line %u is missing\n", line_no);
      continue;
    }

    // Age processing
    unsigned age;
    if (sscanf(age_str, "%u", &age) != 1) {
      fprintf(stderr, "error invalid age at line No. %u\n", line_no);
    }

    auto recognized_count = sscanf(age_str, "%d", &age);
    if (recognized_count == 1) {
      if (age <= filter_age_max) {
        // Forward input line to `ostream`
        fprintf(ostream, "%s,%u\n", name, age);
      }
    } else {
      // Error message
      fprintf(stderr, "Error: Age invalid\n");
      continue;
    }
  }
}

int main(int argc, char *argv[]) {
  switch (argc) {
  case 4:
    // max-age ifile ofile
    ofile = argv[3];
  case 3:
    // max-age ifile
    ifile = argv[2];
  case 2:
    // max-age
    if (!sscanf(argv[1], "%d", &filter_age_max)) {
      puts("First argument is not an age.");
      exit(EXIT_FAILURE);
    }
    break;
  default:
    printf(USAGE, argv[0]);
    return EXIT_SUCCESS;
  }

  if (ifile) {
    // Open `ifile` and assign it to `istream`
    istream = fopen(ifile, "r");
    if (!istream) {
      fprintf(stderr, "could not open the file: %s \n", ifile);
      exit(EXIT_FAILURE);
    }
    // Exit program with an error message if file cannot be opened

  } else {
    // Set `istream` if no file provided
    istream = stdin;
  }

  if (ofile) {
    // Open `ofile` and assign it to `ostream`
    ostream = fopen(ofile, "w");
    if (!ostream) {
      fprintf(stderr, "could not open the file %s \n", ofile);
    }

    // Exit program with an error message if file cannot be opened
    //
  } else {
    // Set `ostream` if no file provided
    ostream = stdout;
  }

  filter_stream(istream, ostream);
}