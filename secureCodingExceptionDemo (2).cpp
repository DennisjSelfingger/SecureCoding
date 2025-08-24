// secureCodingExceptionDemo.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>

#include <stdexcept>    // for std::runtime_error, std::invalid_argument
#include <exception>    // for std::exception
#include <string>       // for std::string

// Custom exception class derived from std::exception
class CustomException : public std::exception {
public:
    explicit CustomException(const std::string& message)
        : msg_(message) {}
    const char* what() const noexcept override {
        return msg_.c_str();
    }
private:
    std::string msg_;
};

bool do_even_more_custom_application_logic()
{
    // Throw a standard exception to simulate a failure deep in the logic
    throw std::runtime_error("Standard exception from do_even_more_custom_application_logic");

    // This line will never be reached, but shows normal operation
    std::cout << "Running Even More Custom Application Logic.You will never see this so i can tell you my social??" << std::endl;
    return true;
}

void do_custom_application_logic()
{
    std::cout << "Running Custom Application Logic." << std::endl;

    // Wrap the call in a try‑block to catch std::exception only
    try {
        if (do_even_more_custom_application_logic()) {
            std::cout << "Even More Custom Application Logic Succeeded." << std::endl;
        }
    }
    catch (const std::exception& e) {
        // Display the exception message, then continue
        std::cout << "Caught standard exception in do_custom_application_logic: "
            << e.what() << std::endl;
    }

    // Throw a custom exception to signal a higher‑level error
    std::cout << "Leaving Custom Application Logic." << std::endl;
    throw CustomException("Error encountered in custom application logic");
}

float divide(float num, float den)
{
    // Protect against divide‑by‑zero by throwing a standard exception
    if (den == 0.0f) {
        throw std::invalid_argument("Division by zero");
    }
    return num / den;
}

void do_division() noexcept
{
    float numerator = 10.0f;
    float denominator = 0.0f;

    // Catch only the exception thrown by divide (std::invalid_argument)
    try {
        float result = divide(numerator, denominator);
        std::cout << "divide(" << numerator << ", " << denominator
            << ") = " << result << std::endl;
    }
    catch (const std::invalid_argument& e) {
        std::cout << "Error in division: " << e.what() << std::endl;
    }
}

int main()
{
    std::cout << "Exceptions Tests!" << std::endl;

    // Top‑level exception handlers, in the required order:
    try {
        do_division();
        do_custom_application_logic();
    }
    catch (const CustomException& ce) {
        std::cout << "Caught custom exception in main: " << ce.what() << std::endl;
    }
    catch (const std::exception& e) {
        std::cout << "Caught std::exception in main: " << e.what() << std::endl;
    }
    catch (...) {
        std::cout << "Caught unknown exception in main." << std::endl;
    }

    return 0;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
