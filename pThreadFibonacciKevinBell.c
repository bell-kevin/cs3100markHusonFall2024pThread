// Kevin Bell
// Dr. Mark Huson
// CS 3100 - Operating Systems
// Fall 2024
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define STRSZ 256

// Thread function to print the name
void *printname(void *params) {
    char *name = (char *)params;
    printf("Hello there! My name is %s.\n", name);
    pthread_exit(NULL); // Exit the thread
}

// Thread function to compute Fibonacci number recursively
void *fibonacci(void *args) {
    int n = *(int *)args;

    // Local recursive Fibonacci function
    long fibo(int n) {
        if (n < 2) return n;
        return fibo(n - 1) + fibo(n - 2);
    }

    // Compute and print Fibonacci result
    long result = fibo(n);
    printf("Fibonacci(%d) = %ld\n", n, result);
    pthread_exit(NULL); // Exit the thread
}

int main() {
    pthread_t tid; // Thread identifier
    char instr[STRSZ] = {0};   // For user input
    char namestr[STRSZ] = {0}; // Stores user name
    int menu = 0;              // Menu choice from user
    int i;                     // For Fibonacci input

    printf("Welcome to the Pthreads homework, choose fib or name...\n\n");

    // Get the user's name
    printf("Please enter your name: ");
    fgets(namestr, STRSZ, stdin);
    namestr[strlen(namestr) - 1] = 0; // Remove the newline character

    // Main menu loop
    while (menu != 3) {
        printf("\n\nPlease choose from the following menu:\n");
        printf("\t 1 - Print the name\n");
        printf("\t 2 - Compute a Fibonacci number\n");
        printf("\t 3 - Exit the program\n\n");
        printf("\t\t Choice? ");

        fgets(instr, STRSZ, stdin); // Read user input
        if (sscanf(instr, "%d", &menu) < 1) menu = 0; // Parse input as integer

        if (menu == 1) { 
            // Create a thread to print the name
            pthread_create(&tid, NULL, printname, (void *)namestr);
            pthread_detach(tid); // Detach thread for asynchronous operation

        } else if (menu == 2) {
            // Ask for Fibonacci number
            printf("\nWhich Fibonacci number to compute (ex. F(2)=1): ");
            fgets(instr, STRSZ, stdin);
            if (sscanf(instr, "%d", &i) < 1 || i < 1) {
                printf("Invalid input. Please enter a positive integer.\n");
                continue;
            }

            // Create a thread to compute Fibonacci
            pthread_create(&tid, NULL, fibonacci, (void *)&i);
            pthread_detach(tid); // Detach thread for asynchronous operation

        } else if (menu != 3) {
            printf("Invalid menu choice, please try again\n");
        }
    }

    // Exit the program
    printf("Bye, thanks for your time\n");
    return 0; 
}
