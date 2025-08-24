#include <iostream>
#include <limits>
#include <typeinfo>

// Struct to hold result and error flag type name is placeholder so input can be int,float, double or unsigned int
template <typename T>
struct Result {
    T value;
    bool error;
};

// ADD NUMBERS with overflow detection
template <typename T>
Result<T> add_numbers(T const& start, T const& increment, unsigned long int const& steps)
{
    T result = start;
    bool error = false;
    for (unsigned long int i = 0; i < steps; ++i)
    {
        // For positive increment, check overflow
        if (increment > 0 && result > std::numeric_limits<T>::max() - increment) {
            error = true;
            break;
        }
        // For negative increment (shouldn't occur in this assignment but for completeness, just showing I am trying to think about every possible case? right future proof it)
        //Someone else (or me if this was real in the future) might reuse the function with negative numbers, maybe i am overthinking

        //You don’t want a hidden bug just because you “assumed” it would never happen.
        if (increment < 0 && result < std::numeric_limits<T>::min() - increment) {
            error = true;
            break;
        }
        result += increment;
    }
    return { result, error };
}

// SUBTRACT NUMBERS with underflow detection
template <typename T>
Result<T> subtract_numbers(T const& start, T const& decrement, unsigned long int const& steps)
{
    T result = start;
    bool error = false;
    for (unsigned long int i = 0; i < steps; ++i)
    {
        // For positive decrement, check underflow
        if (decrement > 0 && result < std::numeric_limits<T>::min() + decrement) {
            error = true;
            break;
        }
        // For negative decrement (shouldn't occur in this assignment but for completeness)
        if (decrement < 0 && result > std::numeric_limits<T>::max() + decrement) {
            error = true;
            break;
        }
        result -= decrement;
    }
    return { result, error };
}

//  NOTE:
//    You will see the unary ('+') operator used in front of the variables in the test_XXX methods.
//    This forces the output to be a number for cases where cout would assume it is a character. 

template <typename T>
void test_overflow()
{
    // TODO: The add_numbers template function will overflow in the second method call
    //        You need to change the add_numbers method to:
    //        1. Detect when an overflow will happen
    //        2. Prevent it from happening
    //        3. Return the correct value when no overflow happened or
    //        4. Return something to tell test_overflow the addition failed
    //        NOTE: The add_numbers method must remain a template in the NumericFunctions header.
    //
    //        You need to change the test_overflow method to:
    //        1. Detect when an add_numbers failed
    //        2. Inform the user the overflow happened
    //        3. A successful result displays the same result as before you changed the method
    //        NOTE: You cannot change anything between START / END DO NOT CHANGE
    //              The test_overflow method must remain a template in the NumericOverflows source file
    //
    //  There are more than one possible solution to this problem. 
    //  The solution must work for all of the data types used to call test_overflow() in main().

    // START DO NOT CHANGE
    //  how many times will we iterate
    const unsigned long int steps = 5;
    // how much will we add each step (result should be: start + (increment * steps))
    const T increment = std::numeric_limits<T>::max() / steps;
    // whats our starting point
    const T start = 0;

    std::cout << "Overflow Test of Type = " << typeid(T).name() << std::endl;
    // END DO NOT CHANGE

    // Changed: Now uses Result struct to show overflow
    Result<T> result = add_numbers<T>(start, increment, steps);
    std::cout << "\tAdding Numbers Without Overflow (" << +start << ", " << +increment << ", " << steps << ") = ";
    std::cout << +result.value;
    if (result.error) std::cout << " [OVERFLOW]";
    std::cout << std::endl;

    result = add_numbers<T>(start, increment, steps + 1);
    std::cout << "\tAdding Numbers With Overflow (" << +start << ", " << +increment << ", " << (steps + 1) << ") = ";
    std::cout << +result.value;
    if (result.error) std::cout << " [OVERFLOW]";
    std::cout << std::endl;
}

template <typename T>
void test_underflow()
{
    // TODO: The subtract_numbers template function will underflow in the second method call
    //        You need to change the subtract_numbers method to:
    //        1. Detect when an underflow will happen
    //        2. Prevent it from happening
    //        3. Return the correct value when no underflow happened or
    //        4. Return something to tell test_underflow the subtraction failed
    //        NOTE: The subtract_numbers method must remain a template in the NumericFunctions header.
    //
    //        You need to change the test_underflow method to:
    //        1. Detect when an subtract_numbers failed
    //        2. Inform the user the underflow happened
    //        3. A successful result displays the same result as before you changed the method
    //        NOTE: You cannot change anything between START / END DO NOT CHANGE
    //              The test_underflow method must remain a template in the NumericOverflows source file
    //
    //  There are more than one possible solution to this problem. 
    //  The solution must work for all of the data types used to call test_overflow() in main().

    // START DO NOT CHANGE
    //  how many times will we iterate
    const unsigned long int steps = 5;
    // how much will we subtract each step (result should be: start - (increment * steps))
    const T decrement = std::numeric_limits<T>::max() / steps;
    // whats our starting point
    const T start = std::numeric_limits<T>::max();

    std::cout << "Underflow Test of Type = " << typeid(T).name() << std::endl;
    // END DO NOT CHANGE

    // Changed: Now uses Result struct to show underflow
    Result<T> result = subtract_numbers<T>(start, decrement, steps);
    std::cout << "\tSubtracting Numbers Without Overflow (" << +start << ", " << +decrement << ", " << steps << ") = ";
    std::cout << +result.value;
    if (result.error) std::cout << " [UNDERFLOW]";
    std::cout << std::endl;

    result = subtract_numbers<T>(start, decrement, steps + 1);
    std::cout << "\tSubtracting Numbers With Overflow (" << +start << ", " << +decrement << ", " << (steps + 1) << ") = ";
    std::cout << +result.value;
    if (result.error) std::cout << " [UNDERFLOW]";
    std::cout << std::endl;
}

void do_overflow_tests(const std::string& star_line)
{
    std::cout << std::endl << star_line << std::endl;
    std::cout << "*** Running Overflow Tests ***" << std::endl;
    std::cout << star_line << std::endl;

    // Testing C++ primative times see: https://www.geeksforgeeks.org/c-data-types/
    // signed integers
    test_overflow<char>();
    test_overflow<wchar_t>();
    test_overflow<short int>();
    test_overflow<int>();
    test_overflow<long>();
    test_overflow<long long>();

    // unsigned integers
    test_overflow<unsigned char>();
    test_overflow<unsigned short int>();
    test_overflow<unsigned int>();
    test_overflow<unsigned long>();
    test_overflow<unsigned long long>();

    // real numbers
    test_overflow<float>();
    test_overflow<double>();
    test_overflow<long double>();
}

void do_underflow_tests(const std::string& star_line)
{
    std::cout << std::endl << star_line << std::endl;
    std::cout << "*** Running Undeflow Tests ***" << std::endl;
    std::cout << star_line << std::endl;

    // Testing C++ primative times see: https://www.geeksforgeeks.org/c-data-types/
    // signed integers
    test_underflow<char>();
    test_underflow<wchar_t>();
    test_underflow<short int>();
    test_underflow<int>();
    test_underflow<long>();
    test_underflow<long long>();

    // unsigned integers
    test_underflow<unsigned char>();
    test_underflow<unsigned short int>();
    test_underflow<unsigned int>();
    test_underflow<unsigned long>();
    test_underflow<unsigned long long>();

    // real numbers
    test_underflow<float>();
    test_underflow<double>();
    test_underflow<long double>();
}

int main()
{
    //  create a string of "*" to use in the console
    const std::string star_line = std::string(50, '*');

    std::cout << "Starting Numeric Underflow / Overflow Tests!" << std::endl;

    // run the overflow tests
    do_overflow_tests(star_line);

    // run the underflow tests
    do_underflow_tests(star_line);

    std::cout << std::endl << "All Numeric Underflow / Overflow Tests Complete!" << std::endl;

    return 0;
}
