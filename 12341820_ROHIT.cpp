#include <iostream>
#include <vector>
#include <string>

using namespace std;

vector<int> binaryAdd(const vector<int>& bin1, const vector<int>& bin2) {
    vector<int> result(bin1.size());
    int carry = 0;
    
    for (int i = bin1.size() - 1; i >= 0; i--) {
        int sum = bin1[i] + bin2[i] + carry;
        result[i] = sum % 2;
        carry = sum / 2;
    }
    return result;
}

void arithmeticRightShift(vector<int>& binNum) {
    int signBit = binNum[0];
    for (int i = binNum.size() - 1; i > 0; i--) {
        binNum[i] = binNum[i - 1];
    }
    binNum[0] = signBit;
}

vector<int> twoComplement(const vector<int>& binNum) {
    vector<int> complement = binNum;
    for (int i = 0; i < complement.size(); i++) {
        complement[i] = 1 - complement[i];
    }
    vector<int> one(complement.size(), 0);
    one[one.size() - 1] = 1;
    return binaryAdd(complement, one);
}

vector<int> boothAlgorithm(int size, const vector<int>& multiplicand, const vector<int>& multiplier) {
    vector<int> m = multiplicand;
    vector<int> q = multiplier;
    vector<int> acc(size, 0);
    int prevBit = 0;
    
    for (int step = 0; step < size; step++) {
        int currentBit = q[size - 1];
        
        if (currentBit == 1 && prevBit == 0) {
            vector<int> negM = twoComplement(m);
            acc = binaryAdd(acc, negM);
        }
        else if (currentBit == 0 && prevBit == 1) {
            acc = binaryAdd(acc, m);
        }
        
        prevBit = q[size - 1];
        arithmeticRightShift(q);
        q[0] = acc[size - 1];
        arithmeticRightShift(acc);
    }
    
    vector<int> final(size * 2);
    for (int i = 0; i < size; i++) {
        final[i] = acc[i];
        final[i + size] = q[i];
    }
    
    return final;
}

int main() {
    int n;
    string operand1, operand2;
    
    cout << "enter the number of bit ";
    cin >> n;
    
    cout << "enter " << n << " first number in binary  ";
    cin >> operand1;
    cout << "enter " << n << " second number in binary  ";
    cin >> operand2;
    
    vector<int> num1(n), num2(n);
    for(int i = 0; i < n; i++) {
        num1[i] = operand1[i] - '0';
        num2[i] = operand2[i] - '0';
    }
    
    vector<int> result = boothAlgorithm(n, num1, num2);
    
    cout << "Result in binary ";
    for(int bit : result) {
        cout << bit;
    }
    cout << endl;
    
    return 0;
}
