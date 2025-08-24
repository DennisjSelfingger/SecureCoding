// BufferOverflow.cpp : This file contains the 'main' function. Program execution begins and ends there.
//


//************ ADD SOMETHING LIKE 19-20 CHARACTERS TO GHET THE ERROR TO SEE IT WORKS**********


#include <iomanip>
#include <iostream>
#include <cstring>  // Added for strlen

int main()
{
    std::cout << "Buffer Overflow Example" << std::endl;

    // TODO: The user can type more than 20 characters and overflow the buffer, resulting in account_number being replaced -
    //  even though it is a constant and the compiler buffer overflow checks are on.
    //  You need to modify this method to prevent buffer overflow without changing the account_number
    //  variable, and its position in the declaration. It must always be directly before the variable used for input.
    //  You must notify the user if they entered too much data.

    const std::string account_number = "CharlieBrown42";
    char user_input[20];
    std::cout << "Enter a value: ";

    // Use cin.get() with a limit instead of cin >> to prevent buffer overflow..so here is where a bad actor hacker
    //Advanced attackers can inject their own machine code into the buffer
   //Then use the overflow to jump to that code
   //then they,the hacker, would acually or could be running arbitrary commands on your system or gain admin or I guess whatever they want to a point,
    // cin.get() will read at most 19 characters (leaving room for null terminator) and this prevents the hacker at the source!!
    std::cin.get(user_input, 20);

    // Check if there are still characters in the input buffer
    // This means the user tried to enter more than 19 characters
    if (std::cin.peek() != '\n') {
        std::cout << "\nWARNING: Input too long! Maximum 19 characters allowed." << std::endl;
        std::cout << "Extra characters have been ignored." << std::endl;

        // Clear the remaining characters from the input buffer
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    std::cout << "You entered: " << user_input << std::endl;
    std::cout << "Account Number = " << account_number << std::endl;

    return 0;
}

// so above is more dirct and limmits input at the source without having or needing temp variables adn uses less memory and I think its more clear since it limits
//to 20 characters
// but in the real world i think a string method may be better from what i read a researched a little on my own,
// i found this overflow really interesting so I wanted to see and try other examples of validading input/sanitation seeing how using a different way to handle user input can ber done
//in real-world applications where you might need to process the full input,..........i wanted to practice c++ and this buffer overflow so i came up wit another solution
/*
// BufferOverflow.cpp : This file contains the 'main' function. Program execution begins and ends there.
//
#include <iomanip>
#include <iostream>
#include <string>
#include <cstring>  // For strncpy

int main()
{
  std::cout << "Buffer Overflow Example" << std::endl;

  // TODO: The user can type more than 20 characters and overflow the buffer, resulting in account_number being replaced -
  //  even though it is a constant and the compiler buffer overflow checks are on.
  //  You need to modify this method to prevent buffer overflow without changing the account_number
  //  variable, and its position in the declaration. It must always be directly before the variable used for input.
  //  You must notify the user if they entered too much data.

  const std::string account_number = "CharlieBrown42";
  char user_input[20];
  std::cout << "Enter a value: ";

  // Use a temporary string to safely read input
  std::string temp_input;
  std::getline(std::cin, temp_input);

  // Check if input is too long
  if (temp_input.length() >= 20) {
    std::cout << "\nWARNING: Input too long! Maximum 19 characters allowed." << std::endl;
    std::cout << "Your input has been truncated." << std::endl;

    // Copy only the first 19 characters to user_input
    strncpy(user_input, temp_input.c_str(), 19);
    user_input[19] = '\0';  // Ensure null termination
  } else {
    // Input is safe, copy it to user_input
    strcpy(user_input, temp_input.c_str());
  }

  std::cout << "You entered: " << user_input << std::endl;
  std::cout << "Account Number = " << account_number << std::endl;

  return 0;
}
*/