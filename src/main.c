#include <stdio.h>               // Standard liberery for input/output functions(printf, fgets, FILE, etc)
#include <stdlib.h>              // Standard liberery for exit (),EXIT_FAILURE, EXIT_SUCCESS
#include <string.h>              // standard liberery for strlen(), strtok(), etc.

#define LINE_MAX 100               // Maximum number of characters allowed in on CSV line.
#define DELIM ","                 // CSV delimiter used in the CSV file to separate name and age.

char *ifile, *ofile;             // Global vaiables holding file names (input files name or output files name) or null if not provided.
unsigned filter_age_max;         // Maximum number allowed age (command line).
FILE *istream, *ostream;         // Input and output streams (files or stdin/stdout).

   // Usage text that is printed when the argument are wrong.
const char USAGE[] =
    R"(Filters CSV rows, keeping only those with provided maximum age
%1$s max-age [input-file] [output-file]

Example: 
%1$s max-age 17 input.csv output.csv
%1$s max-age 10 input.csv (outputs to stdout)
%1$s max-age 54           (inputs from stdin, outputs to stdout)
)";

  // Function that reads from istream (input stream) and writes filtered or valid rows to ostream (output stream).
void filter_stream(FILE *istream, FILE *ostream) {
  char line[LINE_MAX];                               // Buffer for one CSV line or buffuer to hold each line from the file.
  char *fgets_return;                               // Return value from fgets (will hold the value returned by fgets())
  char *name, *age_str;                            // Pointers to age or to the separated CSV tokens.
  size_t line_no = 0;                             // Line counter (for showing error messages).

       // Read the file line by line.
  while (
      // Read a line from `istream` and assign the return value to
      // `fgets_return`
      //--------------YOUR CODE HERE----------------//
      (fgets_return = fgets(line, LINE_MAX, istream)) != NULL
  ) {
    ++line_no;                  // Count current line (starting from 1), means that keep tracking of which line we are reading.

           // Check if the line is NOT blank (only '\n' or empty)
    if (fgets_return && *fgets_return != '\n') {
      if (strlen(line) > 1) {                  // this checks if the line contain more then just a newline.

        // Assign `name` and `age_str` using `strtok`
        // Split the line into name and using the comma delimiter
        name = strtok(line, DELIM);                  // First token: name  
        age_str = strtok(NULL, DELIM);              // Sencond token becomes the age as text.

        // Alternative to strtok:
        // sscanf(line, "%*[^,],%d", &age);

        if (!age_str) {        // If there is no second token, (missing age)
          // Error message
          // -----------------YOUR CODE HERE------//

          fprintf(stderr, "Line %zu: Age missing.\n", line_no);     //then print "age is missing".
          continue;                                                 // skip this invalid line.
        }
      }
    } else {
      // Error message
      //----------------------YOUR CODE HERE --------//
      fprintf(stderr, "Line %zu: Whole line missing.\n", line_no);  // print this text "whole ine missing"
      continue;                                                    //skip blank
    }

    // Age processing or converting the age text to an integer.
    unsigned age;
    auto recognized_count = sscanf(age_str, "%d", &age);
    if (recognized_count == 1) {                        // Check if conversion from text to number worked.
      if (age <= filter_age_max) {                      // Check if age is within allowed range, 
        // Forward input line to `ostream`
        //----------------------YOUR CODE HERE --------//
        fprintf(ostream, "%s,%s", name, age_str);      // write the row to output
      }
    } else {
      // Error message
      //----------------------YOUR CODE HERE --------//
      fprintf(stderr, "Line %zu: Age not recognized.\n", line_no); // otherwise Print "Age not recognized"
    }
  }
}

int main(int argc, char *argv[]) {
  switch (argc) {                               // Process the command-line arguments
  case 4:
    // max-age ifile ofile
    ofile = argv[3];                          // 3rd. argument is output file
    // fallthrough
  case 3:
    // max-age ifile
    ifile = argv[2];                         // 2nd. argument is inpu file
    // fallthrough
  case 2:
    // max-age     1st argument is the age limit                                                                                                                                   
    if (!sscanf(argv[1], "%d", &filter_age_max)) {
      puts("First argument is not an age.");
      exit(EXIT_FAILURE);
    }
    break;
  default:                                  // wrong usage; print help text
    printf(USAGE, argv[0]); 
    return EXIT_SUCCESS;
  }
           // If user provided an input file, try to open it.
  if (ifile) {
    // Open `ifile` and assign it to `istream`
    //----------------------YOUR CODE HERE --------//

    istream = fopen(ifile, "r");                 // Open file for reading.

    // Exit program with an error message if file cannot be opened
    //----------------------YOUR CODE HERE --------//

    if (!istream) {                                // Check if opening failed
      fprintf(stderr, "Could not open input file '%s'.\n", ifile);
      exit(EXIT_FAILURE);
    }
  } else {
    // Set `istream` if no file provided
    //----------------------YOUR CODE HERE --------//
    istream = stdin;                           // No output file name given -> wite to stanard output.
  }

  if (ofile) {
    // Open `ofile` and assign it to `ostream`
    ostream = fopen(ofile, "w");                // Open file for writing.

    // Exit program with an error message if file cannot be opened
    //----------------------YOUR CODE HERE --------//
    if (!ostream) {                                          // Check if opening failed.
      fprintf(stderr, "Could not open output file '%s'.\n", ofile);
      exit(EXIT_FAILURE);
    }
  } else {
    // Set `ostream` if no file provided
    //----------------------YOUR CODE HERE --------//

    ostream = stdout;                        // No output file name given -> wite to stanard output.
  }

  filter_stream(istream, ostream);          // Run the filtering function

  return EXIT_SUCCESS;                   // Program finishe whithout any errors.
}
