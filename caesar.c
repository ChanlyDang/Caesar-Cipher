#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

char rotation(int key, char plaintext[]);

int main(int argc, char *argv[])
{
    // Secret Key command-line input and error handling
    printf("Your key is %s\n", argv[1]);
    if (argc == 2)
    {
        // check for command line argument, convert command line input (alpha data type) to usable integer date type
        int key = atoi(argv[1]);
        // store key validity
        bool key_valid = false;
        // check validity of key, take length of command line input and make sure it is a number, need to know what this means - argv[1][i]
        for (int i=0; i < strlen(argv[1]); i++)
        {
            // convert key to int
            if (isdigit(argv[1][i]))
            {
                key_valid = true;
            }
            else
            {
                printf("Usage: %s key\n", argv[0]);
                return 1;
            }
        }
        //check for upper and lowercase letters and apply formula
        if (key_valid == true)
        {
            //call variable for input
            char plaintext[100];
            printf("plaintext: ");
            // take user input
            fgets(plaintext, sizeof(plaintext), stdin);
            // call function
            rotation(key, plaintext);
            //print output of function
            printf("ciphertext: %s", plaintext);
        }
    }
    // display usage and terminate program
    else
    {
        printf("Usage: %s key\n", argv[0]);
        return 1; //terminate program if this else statement is run
    }

}

// Rotation - parameters are key from command line input, and plaintext input from user in terminal
char rotation(int key, char plaintext[])
{
    // for loop means to take the length of the string from the user input
    for (int i = 0; i < strlen(plaintext); i++)
    {
        if (isupper(plaintext[i]))
        {
            // Use ASCII table to see how this works. Ex. A(65) - 65 = 0, 0 + 3(key) = 3, 3 % 26 = 3, 3 + 65 = 68, 68 = D on ASCII table
            plaintext[i] = ((plaintext[i] - 65 + key) % 26) + 65;
        }
        else if (islower(plaintext[i]))
        {
            // Use ASCII table to see how this works. Ex. b(98) - 97 = 1, 1 + 3(key) = 4, 4 % 26 = 4, 4 + 97 = 101, 101 = e on ASCII table
            plaintext[i] = ((plaintext[i] - 97 + key) % 26) + 97; 
        }
    }
}
/*
What did I learn
- Functions should take variables as their parameters when used correctly, maybe in some cases they'll take a specified number
- A long if statement is valid to use, such as nesting if statements, putting loops in if statements, or putting if statements in for loops
- return 1 means to indicate an error, which ideally would terminiate the program
- return 0 means that the function was run successfully, which tells other functions to run based on that outcome
- the formula for caesar cipher is "encryptedTex(index)) = (plainText(index) + key) % 26", index being the iteration through the string
- you can treat ASCII letters, or the alphabet in this case, like numbers, to add or subtract or perform any operation on them to get another result
- Variable placement is important, Ex. It was better to have the plaintext[100] variable in the main function instead of the rotation function
- argc in the main function means the number of arguments (Ex. ./caesar is one argument and 3 is the second argument in ./caesar 3)
- *argv[] in the main function means the strings in the command line are treated individually as pointers, treat as a pointer
-- (ex. ./caesar is one string in the array, 3 (the key) is the next string)
- This is how you use the command line when programming in C = int main(int argc, char *argv[]){}
- atoi function converts ascii characters (string) to an integer
- This is how you make a string that will be filled later: char plaintext[] (in  those brackets must be some kind of number or length variable), 
-- and this how you make a string with a set expected size: char plaintext[100]
- fgets is another way to get input (ex. fgets(variable, sizeof(variable), stdin))
*/