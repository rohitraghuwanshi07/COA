#include <iostream>
#include <string>
using namespace std;

// Function to perform binary addition or subtraction
string addSubBinary(const string &value1, string value2, int length, bool subtract) {
    string result = "";
    char carry = subtract ? '1' : '0';

    // Modify the copy of value2
    for (int i = 0; i < length; ++i) {
        value2[i] = ((value2[i] - '0') ^ subtract) + '0';
    }

    for (int i = length - 1; i >= 0; --i) {
        int sum = (value1[i] - '0') + (value2[i] - '0') + (carry - '0');
        result = (char)((sum % 2) + '0') + result;
        carry = (char)((sum / 2) + '0');
    }

    return result;
}

// Function to perform a left shift on A and Q
void shiftLeft(string &A, string &Q) {
    A = A.substr(1) + Q[0];
    Q = Q.substr(1) + "0";
}

// Function to check if the binary number represents a negative value (two's complement)
bool isNegative(const string &binary) {
    return binary[0] == '1';
}

// Function to compute the two's complement of a binary number
string twosComplement(const string &binary, int length) {
    string complement = binary;
    for (int i = 0; i < length; ++i) {
        complement[i] = (binary[i] == '0') ? '1' : '0';
    }
    string one(length, '0');
    one[length - 1] = '1';
    return addSubBinary(complement, one, length, false);
}

// Function to process the division algorithm
void binaryDivision(string &A, string &Q, string &M, int n) {
    int count = n;

    while (count > 0) {
        // Step 1: Shift left A and Q
        shiftLeft(A, Q);

        // Step 2: Subtract M from A (A = A - M)
        A = addSubBinary(A, M, n, true);

        // Step 3: Check if A is negative (Most significant bit of A is 1)
        if (isNegative(A)) {
            Q[n - 1] = '0';  // Set the LSB of Q to 0
            A = addSubBinary(A, M, n, false); // Restore A by adding M back
        } else {
            Q[n - 1] = '1';  // Set the LSB of Q to 1
        }

        // Step 4: Decrement the count
        --count;
    }
}

// Main function to execute the binary division
int main() {
    int n;
    cout << "Enter the number of bits (n): ";
    cin >> n;

    string A(n, '0'); // Initialize A to 0
    string M, Q;      // Divisor and Dividend

    cout << "Enter divisor (M) in binary: ";
    cin >> M;

    cout << "Enter dividend (Q) in binary: ";
    cin >> Q;

    // Check if M or Q are negative and convert them to positive if necessary
    bool M_negative = isNegative(M);
    bool Q_negative = isNegative(Q);

    if (M_negative) {
        M = twosComplement(M, n);
    }

    if (Q_negative) {
        Q = twosComplement(Q, n);
    }

    // Perform the binary division
    binaryDivision(A, Q, M, n);

    // Adjust quotient and remainder if the signs were different
    if (M_negative != Q_negative) {
        Q = twosComplement(Q, n);
    }

    if (Q_negative) {
        A = twosComplement(A, n);
    }

    // Display the final quotient and remainder
    cout << "Quotient (Q): " << Q << endl;
    cout << "Remainder (A): " << A << endl;

    return 0;
}
