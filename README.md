### Filter CSV by Age

Author: Hamidullah Nasrat

This program reads a CSV file with people and their ages, and writes those rows,
 where the age is **less than or equal to** a given maximum age.
It prints all error messages to 'stderr' and ensures that **no error messages** 
are written to the output CSV file.

This program was built from a provided assignment template written in C.
I only completed the missing code section marked with '// YOUR CODE HERE' as instructed.

## Input formate
Each line in the CSV file should have the form:

Name,     age  
Nuvi Vål, 18

Aeral Körn
Lumio Satō, 29
Veski Ruañ, 12

Line 1. valid line.             
Line 2. a blank (messing) line
Line 3. a line missing the age
Line 4. additional valid lines

## Error detction
The program identifies and reports three kinds of malformed lines:
 1.)In line 2, whole line missing, because the line is empty or contains only a newline.

2.) In line, Age is missing, which means that there is no second token after the comma.
3.) Age not recognized, as there is a second token, but it connot be converted to an 
integer (Anna, twelve).

### Building the program
Compile the program using GCC:
Example:
![alt text](image-1.png)

Run the program using terminal with the following commands:
1.) Filter file -> file   -----*** ./main.exe 15 people-with-age.csv out.csv**--
2.) Filter file -> terminal ----*** ./main.exe 17 people-with-age.csv**--
3.) Read from stdin        ----- *** echo "Anna, 12" | ./main.exe 15**--
Example:
![alt text](image.png)

Flowchart:
A separated flowchart file submited with this project, which shows the processing logic.

Note: Program is written in standard C and built from the assignment template. 
Only the the missing code section marked with // YOUR CODE HERE in the template were filled in. 

The output CSV contains only valid rows and the error messages go strictly to stderr.


