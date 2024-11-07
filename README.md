<a name="readme-top"></a>

# Homework - Working with the Pthread Library

THIS IS A LINUX ASSIGNMENT, not an Xv6 assignment.
CS-3100 Homework - Working with Pthreads

This is an introduction to Pthreads.
Purpose:

This program is designed to show you how to create threads and the functions that are used to create threads using the Pthread library.
Gist

Threads are used by GUI's more than any other type of application.

We will launch new threads based on the user input. However, it will be through the command prompt.
The program

Your C program will get input from the user (e.g. using scanf, fgets, etc.).

This program will accept valid input from the user (only positives integers greater than zero) and return the answer. If the user input anything other than a positive integer then immediately print out an error message, but continue operating.

The program has three menu options, which are the following:

1) Print out your name.

2) Print out the i-th Fibonacci number. 

3) Exit the program. However, before doing so, terminate all existing pthreads that are currently running before exiting. This is accomplished by exiting the "main thread" of the program, which terminates the process and all associated threads.

In the first two cases it spawns a new thread to either print your name or print out the i-th Fibonacci number (see https://www.tutorialspoint.com/data_structures_algorithms/fibonacci_recursive_program_in_c.htm

Links to an external site.). You will add the code to the program program so the Fibonacci sequence starts with 1, though you should use the value of Fibonacci(0) for the recursive function.

For your homework enjoyment, please use the following code, You will need to provide some code in both of the thread functions.  One printf statement in printname, and a variable declaration with initialization and a printf statement in fibonacci:

 

// Homework:  Working with Pthreads
// CS 3100

#include 
#include 
#include 
// define the maximum input string size
#define STRSZ 256

// All threads are functions that return a void pointer and take a 
// void pointer as the ONLY parameter.  To pass multiple parameters, 
// create a struct (record) to store all the values

// The first thread has a name as the parameter and just prints the name
void *printname (void * params) {
	// add a line to print out the value of the passed parameter as a string


	// NOTE: you need to cast the void pointer parameter to a char 
	// pointer to treat it as a string
}

// The fibonacci thread function takes an integer, num, argument and returns 
// the "numth" fibonacci number in the sequence.... fibonacc(5) == 5
void *fibonacci(void *args) {
	// Declare a local integer variable and give it the value of the location 
    // indicated by the passed parameter  
    // You will need to cast it as an integer pointer, then use the '*' to get 
    // the contents of the memory location into the variable
    // NOTE: we CAN'T use the memory location during execution as it might change
    
	
    
	// fibo ia a _local_ function to the function fibonacci and is the 
	// recursive implementation of the fibonacci sequence
	long fibo (int n) {
		if (n <  2) {
			return n;
		} else {
			return fibo(n-1) + fibo(n-2);
		}
	}

	// place an output statement here to print out the resulting Fibonnaci value
    
}

int main (int argc, char *argv[]) {
	pthread_t tid; // thread id returned by pthread_create
	char instr[STRSZ] = {0};   // initially a blank string
	char namestr[STRSZ] = {0}; // a second blank string
	int menu = 0;  // the menu choice the user enters
	int i; // This is the number read in for the call to fibonacci
	
	printf("Welcome to the Pthreads homework, choose fib or name...\n\n");
	
	printf("Please enter your name: ");
	fgets(namestr, STRSZ, stdin);  // read the input and remove the newline from 
    							   // the input buffer
	namestr[strlen(namestr)-1] = 0; // remove the new line from the string
	
	// while loop to get the menu choice and create the appropriate
	// thread, as long as the option is not 3
	while (menu != 3) {
		printf("\n\nPlease choose from the following menu:\n");
		printf("\t 1 - Print the name\n");
		printf("\t 2 - Compute a Fibonacci number\n");
		printf("\t 3 - Exit the program\n\n");
		printf("\t\t Choice? ");
		
		// Get a complete line so we remove the newline character
		fgets(instr, STRSZ, stdin); // read the newline too
		// scanf("%s", instr); This would leave a newline in the buffer so
		// we use the fgets instead to get the menu choice of 1, 2, or 3
		if (sscanf(instr, "%d", &menu) < 1) menu = 0; // get the integer 
		memset(instr,0,STRSZ); // reset instr to a null string
		if (menu == 1) { // print the name entered above
			pthread_create(&tid, NULL, printname, (void *) namestr);
			// pthread returns tid, NULL is a set of options we are not using
			// printname is the function we wrote avoe, and the last argument
			// is a cast of the string address to a void pointer to match 
			// the pthread call
		} else if (menu == 2) {
			printf("\nWhich Fibonacci number to compute (ex. F(2)=1): ");
			fgets(instr, STRSZ, stdin); // read the newline too
			sscanf(instr, "%d", &i);  // read the number from the user
			while (i < 1) { // error checking, Fibonacci sequence starts at one
				printf(" Need a positive value, try again: ");
				fgets(instr, STRSZ, stdin);
				sscanf(instr, "%d", &i);  // read the number from the user
			} // only stop when we get a good value for i
			pthread_create(&tid, NULL, fibonacci, (void *) &i);
		} else if (menu !=3) {
			printf("Invalid menu choice, please try again\n");
		}
	}  // quit the while when menu == 3
	printf("Bye, thanks for your time\n");
	return 0;  // No need to join as all children are terminated
}

 

When you run the code, do not wait for the answer to be generated before typing new input to either print the name or determine a Fibonacci number.

Continue to get input from the user until the user enters "3" then exit the program.

 
Example Output

Welcome to the Pthreads homework, choose fib or name...

Please enter your name: Waldo Wildcat


Please choose from the following menu:
         1 - Print the name
         2 - Compute a Fibonacci number
         3 - Exit the program

                 Choice? 1


Please choose from the following menu:
         1 - Print the name
         2 - Compute a Fibonacci number

 Hello there! My name is Waldo Wildcat.
         3 - Exit the program

                 Choice? 2

Which Fibonacci number to compute (ex. F(2)=1): 0
 Need a positive value, try again: 5


Please choose from the following menu:
         1 - Print the name
         2 - Compute a Fibonacci number
         3 - Exit the program

                 Choice?
Fibonacci(5) = 5
2

Which Fibonacci number to compute (ex. F(2)=1): 53


Please choose from the following menu:
         1 - Print the name
         2 - Compute a Fibonacci number
         3 - Exit the program

                 Choice? 1


Please choose from the following menu:
         1 - Print the name
         2 - Compute a Fibonacci number
         3 - Exit the program

                 Choice?
 Hello there! My name is Waldo Wildcat.
2

Which Fibonacci number to compute (ex. F(2)=1): 8


Please choose from the following menu:
         1 - Print the name
         2 - Compute a Fibonacci number
         3 - Exit the program

                 Choice?
Fibonacci(8) = 21
3
Bye, thanks for your time

 

 

NOTE:  We never get the answer for the 47th Fibonacci number. 

Do not try to get the exact intermingling from above - every time the program is run it will produce a slightly different output.
What to turn in

Please provide your modified program file and example of its execution (a text file).

One way to capture the output is to use the script command.  This command line program captures all console interaction (including control characters, so backspaces and other things may cause some strange output) and outputs it to either a named file, using the command:

script mylog.txt

where the output would be written to "mylog.txt", or to a file named typescript with the command:

script

You can press Ctrl-D, or type exit to stop the script and create the output file.

--------------------------------------------------------------------------------------------------------------------------
== We're Using GitHub Under Protest ==

This project is currently hosted on GitHub.  This is not ideal; GitHub is a
proprietary, trade-secret system that is not Free and Open Souce Software
(FOSS).  We are deeply concerned about using a proprietary system like GitHub
to develop our FOSS project. I have a [website](https://bellKevin.me) where the
project contributors are actively discussing how we can move away from GitHub
in the long term.  We urge you to read about the [Give up GitHub](https://GiveUpGitHub.org) campaign 
from [the Software Freedom Conservancy](https://sfconservancy.org) to understand some of the reasons why GitHub is not 
a good place to host FOSS projects.

If you are a contributor who personally has already quit using GitHub, please
email me at **bellKevin@pm.me** for how to send us contributions without
using GitHub directly.

Any use of this project's code by GitHub Copilot, past or present, is done
without our permission.  We do not consent to GitHub's use of this project's
code in Copilot.

![Logo of the GiveUpGitHub campaign](https://sfconservancy.org/img/GiveUpGitHub.png)

<p align="right">(<a href="#readme-top">back to top</a>)</p>
