#include <iostream>
#include <string>
using namespace std;

// Converts a binary string to an integer considering 2's complement representation
int binarytoint(const string& binary) {
    int n = binary.length();
    int value = 0;

    // If the most significant bit is 1, the number is negative in 2's complement
    if (binary[0] == '1') {
        value = - (1 << n);
        for (int i = 1; i < n; i++) {
            if (binary[i] == '1') {
                value += (1 << (n - 1 - i));
            }
        }
    } else {
        for (int i = 0; i < n; i++) {
            if (binary[i] == '1') {
                value += (1 << (n - 1 - i));
            }
        }
    }
    return value;
}
// Converts an integer to a binary string of length n (2's complement for negative numbers)
string inttobinary(int value, int n) {
    string binary = "";

    if (value < 0) {
        value += (1 << n);
    }
    for (int i = n - 1; i >= 0; i--) {
        if (value & (1 << i)) {
            binary += '1';
        } else {
            binary += '0';
        }
    }
    return binary;
}
// Adds or subtracts two binary strings based on the operation
string AddSub(const string& A, const string& B, const string& operation) {
    int n = A.length();

    // Convert binary strings to integers
    int A_int = binarytoint(A);
    int B_int = binarytoint(B);
    int result_int;

    // Perform the operation
    if (operation == "add") {
        result_int = A_int + B_int;
    } else if (operation == "sub") {
        result_int = A_int - B_int;
    } else {
        return "Error: Invalid operation!";
    }

    // Convert the result back to binary and return it
    return inttobinary(result_int, n);
}

void userinput(string& A, string& B, string& operation) {
    cout << "Enter the first n-bit binary number in 2's complement ";
    cin >> A;
    cout << "Enter the second n-bit binary number in 2's complement ";
    cin >> B;

    // Check if both binary numbers have the same length
    if (A.length() != B.length()) {
        cout << "Error: Both binary numbers must have the same length." << endl;
        return;
    }

    // Get the operation from the user
    cout << "Enter operation ('add' for addition, 'sub' for subtraction) ";
    cin >> operation;
    if (operation != "add" && operation != "sub") {
        cout << "Invalid operation." << endl;
    }
}
int main() {
    string A, B, operation;
    userinput(A, B, operation);
    if (A.empty() || B.empty() || operation.empty()) {
        cout << "Invalid input." << endl;
        return 0;
    }
    string result = AddSub(A, B, operation);
    cout << "The result of " << operation << " is " << result << endl;

    return 0;
}


