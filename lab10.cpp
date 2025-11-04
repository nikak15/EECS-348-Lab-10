#include <iostream>
#include <fstream>
#include <string>
// needed for isdigit, got from AI
#include <cctype>
// needed for stringstream and to parse the lines, got from AI
#include <sstream>
// needed for std::reverse, got from AI
#include <algorithm>

bool isDouble(std::string str) {
    // Check for empty string
    // got from AI
    if (str.empty()) {
        return false;
    }
    int i = 0;
    // check if the first character is a sign
    if (str[0] == '-' || str[0] == '+') {
        i = 1;
    }
    // get the length of the string, got .length() from AI
    if (i == str.length()) {
        return false;
    }
    bool dec = false;
    bool digit = false;
    bool digitAfterDec = false;
    bool digitBeforeDec = false;

    // checks length again 
    for (; i < str.length(); i++) {
        // look at the character at position i
        char c = str[i];
        // check if it's a digit, got from AI
        if (isdigit(c)) {
            digit = true;
            if (dec) {
                digitAfterDec = true;
            }else {
                digitBeforeDec = true;
            }
        } else if (c == '.') {
            if (dec || ! digitBeforeDec){
                return false;
            }
            dec = true;
        } else {
            return false;
        }
    }

    if (!digit) {
        return false;
    }
    if (dec && !digitAfterDec) {
        return false;
    }
    return true;
}


std::string addStrings(std::string str1, std::string str2) {
    // Find the decimal points if they exist, they return type size_t
    // .find from AI
    size_t dec1_pos = str1.find('.');
    size_t dec2_pos = str2.find('.');
    std::string whole1, frac1, whole2, frac2;

    // Split str1 into whole and fractional parts
    // see if there was a decimal point or not
    // got npos from AI, which is returned if .find does not find anything
    if (dec1_pos != std::string::npos) {
        // go from index 0 to the decimal point
        whole1 = str1.substr(0, dec1_pos);
        // go from the decimal point + 1 to the end
        frac1 = str1.substr(dec1_pos + 1);
    } else {
        whole1 = str1;
        frac1 = "";
    }
    // Split str2 into whole and fractional parts
    // see if there was a decimal point or not
    if (dec2_pos != std::string::npos) {
        // go from index 0 to the decimal point
        whole2 = str2.substr(0, dec2_pos);
        // go from the decimal point + 1 to the end
        frac2 = str2.substr(dec2_pos + 1);
    } else {
        whole2 = str2;
        frac2 = "";
    }

    // Pad fraction parts with trailing zeros to make them equal length
    while (frac1.length() < frac2.length()) {
        frac1 += '0';
    }
    while (frac2.length() < frac1.length()) {
        frac2 += '0';
    }

    // Pad whole parts with leading zeros to make them equal length
    while (whole1.length() < whole2.length()) {
        whole1 = '0' + whole1;
    }
    while (whole2.length() < whole1.length()) {
        whole2 = '0' + whole2;
    }

    // create result strings and carry variable
    std::string result_frac = "";
    std::string result_whole = ""; 
    int carry = 0;

    // Add fractional parts (from right to left)
    // find the length of the fractional part
    for (int i = frac1.length() - 1; i >= 0; i--) {
        // sum the digits and the carry 
        int digit_sum = (frac1[i] - '0') + (frac2[i] - '0') + carry;
        // calculate the new carry
        carry = digit_sum / 10;
        // update the result string
        result_frac = char((digit_sum % 10) + '0') + result_frac;
    }

    // Add the decimal point if there was a fractional part
    if (frac1.length() > 0) {
        result_frac = '.' + result_frac;
    }

    // Add whole parts (from right to left), using the leftover carry
    // find the length of the whole number
    for (int i = whole1.length() - 1; i >= 0; i--) {
        // sum the digits and the carry
        int digit_sum = (whole1[i] - '0') + (whole2[i] - '0') + carry;
        // calculate the new carry
        carry = digit_sum / 10;
        // update the result string
        result_whole = char((digit_sum % 10) + '0') + result_whole;
    }

    // If there's a final carry, add it
    if (carry > 0) {
        result_whole = char(carry + '0') + result_whole;
    }

    // Combine the whole and fractional parts
    std::string final_result = result_whole + result_frac;

    // Remove leading zeros (ex: 00123.45 -> 123.45)
    // set start equal to 0
    size_t start = 0;
    //makes sure theres at least 2 characters, and that the first character is a 0, and that the second character is not a decimal point
    while (start < final_result.length() - 1 && final_result[0] == '0' && final_result[1] != '.') {
        // remove the leading zero if conditions are met
        final_result = final_result.substr(1);
    }
    
    // ex: .45 -> 0.45
    if(final_result[0] == '.'){
        // if the first character is a decimal point, add a leading zero
        final_result = '0' + final_result;
    }
    
    // Handle case where result is empty (ex: 0 + 0)
    if (final_result.empty()) {
        return "0";
    }

    // Return the final, combined string
    return final_result;
}
    
// finds the sign of the number and removes it from the string
char sign(std::string& num) {
    // if the string is empty, return +
    if (num.empty()) return '+';

    // check the first character for a negative sign
    if (num[0] == '-'){
        // remove the negative sign from the string
        num = num.substr(1);
        // return a negative sign
        return '-';
    }
    // check the first character for a positive sign
    if (num[0] == '+'){
        // remove the positive sign from the string
        num = num.substr(1);
    }
    // return a positive sign
    return '+';
}

// takes in whole and fractional parts of two numbers and pads them with zeros to make them equal length
void setNums(std::string& whole1, std::string& frac1, std::string& whole2, std::string& frac2) {
    // if either fractional part is bigger than the other then add zeros to the end of the smaller one
    while (frac1.length() < frac2.length()) frac1 += '0';
    while (frac2.length() < frac1.length()) frac2 += '0';

    // if either whole part is bigger than the other then add zeros to the front of the smaller one
    while (whole1.length() < whole2.length()) whole1 = '0' + whole1;
    while (whole2.length() < whole1.length()) whole2 = '0' + whole2;
}

// check which number is greater, needed for subtraction
bool isGreater(std::string num1, std::string num2) {
    // find where the decimal points are
    size_t dec1_pos = num1.find('.');
    size_t dec2_pos = num2.find('.');
    // creates variables to hold whole and fractional parts for both numbers
    std::string whole1, frac1, whole2, frac2;

    // was a number found before a decimal point
    if (dec1_pos != std::string::npos) {
        // set the number before the decimal point to whole1
        whole1 = num1.substr(0, dec1_pos);
        // set the number after the decimal point to frac1
        frac1 = num1.substr(dec1_pos + 1);
    } else {
        // if no decimal point found, set whole1 to the entire number and frac1 to empty string
        whole1 = num1;
        frac1 = "";
    }
    // was a number found before a decimal point
    if (dec2_pos != std::string::npos) {
        // set the number before the decimal point to whole2
        whole2 = num2.substr(0, dec2_pos);
        // set the number after the decimal point to frac2
        frac2 = num2.substr(dec2_pos + 1);
    } else {
        // if no decimal point found, set whole2 to the entire number and frac2 to empty string
        whole2 = num2;
        frac2 = "";
    }
    // pad the numbers with zeros to make them equal length
    setNums(whole1, frac1, whole2, frac2);
    
    // connects the whole and fractional parts back together, after adding the zeroes
    std::string n1 = whole1 + frac1;
    std::string n2 = whole2 + frac2;

    // compare the two numbers digit by digit
    for (int i = 0; i < n1.length(); i++) {
        // sees which digit is greater
        if (n1[i] > n2[i]) return true;
        // returns true if n2 is smaller, false if n1 is smaller
        if (n1[i] < n2[i]) return false;
    }
    // if they are equal, return true
    return true; 
}

// subtraction function, when num1 is greater than num2
std::string subtractStrings(std::string num1, std::string num2) {
    // find where the decimal points are
    size_t dec1_pos = num1.find('.');
    size_t dec2_pos = num2.find('.');
    std::string whole1, frac1, whole2, frac2;

    // split num1 into whole and fractional parts
    if (dec1_pos != std::string::npos) {
        whole1 = num1.substr(0, dec1_pos);
        frac1 = num1.substr(dec1_pos + 1);
    } else {
        whole1 = num1;
        frac1 = "";
    }
    // split num2 into whole and fractional parts
    if (dec2_pos != std::string::npos) {
        whole2 = num2.substr(0, dec2_pos);
        frac2 = num2.substr(dec2_pos + 1);
    } else {
        whole2 = num2;
        frac2 = "";
    }

    // pad the numbers with zeros to make them equal length
    setNums(whole1, frac1, whole2, frac2);


    std::string result = "";
    int borrow = 0;

    // combine whole and fractional parts after padding
    std::string n1 = whole1 + frac1;
    std::string n2 = whole2 + frac2;

    // subtract from right to left
    for (int i = n1.length() - 1; i >= 0; i--) {
        // set d1 and d2 to the current digit being processed
        int d1 = n1[i] - '0';
        int d2 = n2[i] - '0';
        
        // subtract d2 from d1 and account for any borrow from previous digit
        int diff = d1 - d2 - borrow;
        
        // if diff is negative, we need to borrow from the next digit
        if (diff < 0) {
            // add 10 to diff to make it positive
            diff += 10;
            // set borrow to 1 for the next digit
            borrow = 1;
        } else {
            // otherwise, no borrow is needed
            borrow = 0;
        }
        // append the result digit to the front of the result string
        result += (char)(diff + '0');
    }
    // check if the fractional part exists and insert decimal point
    if (!frac1.empty()) {
        // place decimal point at the correct position
        result.insert(frac1.length(), ".");
    }
    // got reverse from AI
    // reverse the result string to get the correct order
    std::reverse(result.begin(), result.end());

    size_t start = 0;
    // while loop to remove leading zeros
    while (start < result.length() - 1 && result[0] == '0' && result[1] != '.') {
        result = result.substr(1);
    }
    // adds a leading zero if the first character is a decimal point
    if(result[0] == '.'){
        result = '0' + result;
    }
    // if it is empty, return 0
    if (result.empty()) return "0";
    return result;
}
// runs the program
int main() {
    // declare variables, mostly for opening the file
    std::string filename;
    std::ifstream inputFile;
    std::string line;
    std::cout << "Enter the file: ";
    std::cin >> filename;

    // opens the file
    inputFile.open(filename);

    // make sure it can open, if not print an error message
    if (!inputFile.is_open()) {
        std::cout << "Error: Unable to open file." << std::endl;
        return 1;
    }

    // read each line from the file
    while (std::getline(inputFile, line)) {
        // use stringstream to parse the line into two numbers
        // got stringstream from AI
        std::stringstream ss(line);
        std::string num1_str, num2_str;

        // makes sure the line is not empty before parsing
        if (!(ss >> num1_str >> num2_str)) {
            if (!line.empty()) {
                 std::cout << "Error parsing line: " << line << std::endl;
            }
            continue;
        }
        
        // test if both numbers are valid doubles
        bool test1 = isDouble(num1_str);
        bool test2 = isDouble(num2_str);

        // if both are valid, proceed with addition
        if (test1 && test2) {
            std::cout << "Line VALID: '" << num1_str << "' and '" << num2_str << "'" << std::endl;
            
            // make copies of the original strings to work with
            std::string num1_unsigned = num1_str;
            std::string num2_unsigned = num2_str;
            
            // get the signs and remove them from the strings
            char sign1 = sign(num1_unsigned);
            char sign2 = sign(num2_unsigned);

            // create a variable to hold the sum
            std::string sum = "";

            // perform addition or subtraction based on the signs
            if (sign1 == sign2) {
                // use addition if both signs are the same
                sum = addStrings(num1_unsigned, num2_unsigned);
                if (sign1 == '-') {
                    sum = "-" + sum;
                }
            } else {
                // otherwise use subtraction, determine which number is greater
                if (isGreater(num1_unsigned, num2_unsigned)) {
                    // num1 is greater, so subtract num2 from num1
                    sum = subtractStrings(num1_unsigned, num2_unsigned);
                    if (sign1 == '-') {
                        sum = "-" + sum;
                    }
                } else {
                    // num2 is greater, so subtract num1 from num2
                    sum = subtractStrings(num2_unsigned, num1_unsigned);
                    if (sign2 == '-') {
                        sum = "-" + sum;
                    }
                }
            }
            // handle negative zero cases, for better output
            if (sum == "-0" || sum == "-0.0" || sum == "-0.00") sum = "0";
            
            // format the result
            std::cout << "Sum: " << sum << std::endl;

        } else {
            // runs if the numbers were not valid
            std::cout << "Line INVALID: " << line << std::endl;
            // sees if its because number 1 or number 2 is invalid
            if (!test1) {
                std::cout << "  -> '" << num1_str << "' is not a valid double." << std::endl;
            }
            if (!test2) {
                std::cout << "  -> '" << num2_str << "' is not a valid double." << std::endl;
            }
        }
        std::cout << std::endl;
    }
    // close the file when done
    inputFile.close();
    return 0;
}