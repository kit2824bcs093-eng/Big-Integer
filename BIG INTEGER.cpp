#include <iostream>
#include <string>
#include <algorithm>
using namespace std;
class BigInteger {
public:
string value;
BigInteger(string val = "0") {
// Remove leading zeros
int i = 0;
while (i < val.size() - 1 && val[i] == '0') i++;
value = val.substr(i);
}
// Function to add two BigIntegers
BigInteger add(BigInteger other) {
string a = value;
string b = other.value;
string result = "";
int carry = 0;
// Reverse both strings to start from least significant digit
reverse(a.begin(), a.end());
reverse(b.begin(), b.end());
int n = max(a.size(), b.size());
for (int i = 0; i < n; i++) {
int digitA = (i < a.size()) ? (a[i] - '0') : 0;
int digitB = (i < b.size()) ? (b[i] - '0') : 0;
int sum = digitA + digitB + carry;
result.push_back((sum % 10) + '0');
carry = sum / 10;
}
if (carry) result.push_back(carry + '0');
reverse(result.begin(), result.end());
return BigInteger(result);
}
// Function to multiply two BigIntegers
BigInteger multiply(BigInteger other) {
string a = value;
string b = other.value;
int n = a.size(), m = b.size();
string result(n + m, '0');
for (int i = n - 1; i >= 0; i--) {
int carry = 0;
for (int j = m - 1; j >= 0; j--) {
int sum = (result[i + j + 1] - '0') +
(a[i] - '0') * (b[j] - '0') + carry;
result[i + j + 1] = (sum % 10) + '0';
carry = sum / 10;
}
result[i] += carry;
}
// Remove leading zeros
int start = result.find_first_not_of('0');
if (start == string::npos) return BigInteger("0");
return BigInteger(result.substr(start));
}
};
int main() {
BigInteger num1("9876543210123456789");
BigInteger num2("1234567890987654321");
BigInteger sum = num1.add(num2);
BigInteger product = num1.multiply(num2);
cout << "Number 1: " << num1.value << endl;
cout << "Number 2: " << num2.value << endl;
cout << "Sum: " << sum.value << endl;
cout << "Product: " << product.value << endl;
return 0;
}
