#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <climits>
#include <cstdint>
using namespace std;

class BigInt {
    string number;    // Stores the number as a string
    bool isNegative;  // True if number is negative

    // ==================== START MEMBER 1 (Core & Setup) ====================
    // Remove unnecessary leading zeros from the number string
    void removeLeadingZeros() {
        int i = 0;
        while (i < (int)number.length() - 1 && number[i] == '0') {
            i++;
        }
        number.erase(0, i);
        if (number == "0") {
            isNegative = false;
        }
    }

    // Compare absolute values of two BigInts (ignore signs)
    // Returns: 1 if |this| > |other|, 0 if equal, -1 if |this| < |other|
    int compareMagnitude(const BigInt& other) const {
        if (number.length() != other.number.length()) {
            return (number.length() > other.number.length()) ? 1 : -1;
        }
        if (number == other.number) return 0;
        return (number > other.number) ? 1 : -1;
    }

public:
    // Default constructor - initialize to zero
    BigInt() {
        number = "0";
        isNegative = false;
    }

    // Constructor from 64-bit integer
    BigInt(int64_t value) {
        if (value == 0) {
            number = "0";
            isNegative = false;
        } else {
            if (value < 0) {
                isNegative = true;
                if (value == INT64_MIN) {
                    number = "9223372036854775808";
                    return;
                }
                value = -value;
            } else {
                isNegative = false;
            }
            number = to_string(value);
        }
    }

    // Constructor from string representation
    BigInt(const string& str) {
        if (str.empty()) {
            throw invalid_argument("Invalid BigInt: empty string");
        }
        int startIdx = 0;
        isNegative = false;

        if (str[0] == '-') {
            isNegative = true;
            startIdx = 1;
        } else if (str[0] == '+') {
            startIdx = 1;
        }

        if (startIdx == (int)str.length()) {
            throw invalid_argument("Invalid BigInt: sign with no digits");
        }
        for (int i = startIdx; i < (int)str.length(); i++) {
            if (!isdigit(str[i])) {
                throw invalid_argument("Invalid BigInt: non-digit character found");
            }
        }

        number = str.substr(startIdx);
        removeLeadingZeros();
    }

    // Copy constructor
    BigInt(const BigInt& other) {
        number = other.number;
        isNegative = other.isNegative;
    }

    // Destructor
    ~BigInt() {}

    // Assignment operator
    BigInt& operator=(const BigInt& other) {
        if (this != &other) {
            number = other.number;
            isNegative = other.isNegative;
        }
        return *this;
    }
    // ===================== END MEMBER 1 (Core & Setup) =====================


    // ================= START MEMBER 2 (Streams & Unary - Part 1) =================
    // Unary negation operator (-x)
    BigInt operator-() const {
        BigInt result(*this);
        if (result.number != "0")
            result.isNegative = !result.isNegative;
        return result;
    }

    // Unary plus operator (+x)
    BigInt operator+() const {
        return BigInt(*this);
    }
    // ================== END MEMBER 2 (Streams & Unary - Part 1) ==================


    // ==================== START MEMBER 4 (Addition - Part 1) ====================
    // Addition assignment operator (x += y)
    BigInt& operator+=(const BigInt& other) {
        string result;

        if (isNegative == other.isNegative) {
            int i = static_cast<int>(number.size()) - 1;
            int j = static_cast<int>(other.number.size()) - 1;
            int carry = 0;

            while (i >= 0 || j >= 0 || carry != 0) {
                int sum = carry;

                if (i >= 0)
                    sum += number[i--] - '0';

                if (j >= 0)
                    sum += other.number[j--] - '0';

                result = char('0' + sum % 10) + result;
                carry = sum / 10;
            }
        } else {
            int comparison = compareMagnitude(other);

            if (comparison == 0) {
                number = "0";
                isNegative = false;
                return *this;
            }

            const string& larger = comparison > 0 ? number : other.number;
            const string& smaller = comparison > 0 ? other.number : number;
            bool resultNegative = comparison > 0 ? isNegative : other.isNegative;
            int i = static_cast<int>(larger.size()) - 1;
            int j = static_cast<int>(smaller.size()) - 1;
            int borrow = 0;

            while (i >= 0) {
                int digit = larger[i--] - '0' - borrow;

                if (j >= 0)
                    digit -= smaller[j--] - '0';

                borrow = 0;

                if (digit < 0) {
                    digit += 10;
                    borrow = 1;
                }

                result = char('0' + digit) + result;
            }

            isNegative = resultNegative;
        }

        number = result;
        removeLeadingZeros();
        return *this;
    }
    // ===================== END MEMBER 4 (Addition - Part 1) =====================


    // =================== START MEMBER 5 (Subtraction - Part 1) ===================
    // Subtraction assignment operator (x -= y)
    BigInt& operator-=(const BigInt& other) {
        int c = compareMagnitude(other);
        string nums1 = number;
        string nums2 = other.number;
        int s1 = nums1.size(), s2 = nums2.size();
        int borrow = 0;

            if(isNegative == other.isNegative){
                if(c>=0){
                    for(int i = 1; i<=s2; i++){
                        int digit1 = nums1[s1-i] - '0';
                        int digit2 = nums2[s2-i] - '0';
                        int diff = digit1 - digit2;

                        if(diff>=0){
                            nums1[s1-i] = diff + '0';
                        }else{
                            diff+=10;
                            borrow++;
                            while(nums1[s1-i-borrow]=='0'){
                                nums1[s1-i-borrow] = '9';
                                borrow++;
                            }
                            nums1[s1-i-borrow] = nums1[s1-i-borrow] - 1;
                            nums1[s1-i] = diff + '0';
                            borrow = 0;
                        }
                    }
                    number = nums1;
                }else{
                    for(int i = 1; i<=s1; i++){
                        int digit1 = nums1[s1-i] - '0';
                        int digit2 = nums2[s2-i] - '0';
                        int diff = digit2 - digit1;

                        if(diff>=0){
                            nums2[s2-i] = diff + '0';
                        }else{
                            diff+=10;
                            borrow++;
                            while(nums2[s2-i-borrow]=='0'){
                                nums2[s2-i-borrow] = '9';
                                borrow++;
                            }
                            nums2[s2-i-borrow] = nums2[s2-i-borrow] - 1;
                            nums2[s2-i] = diff + '0';
                            borrow = 0;
                        }
                    }
                    number = nums2;
                    isNegative = !isNegative;
                    }

            }else if(isNegative){
                *this = -*this;
                *this += other;
                *this = -*this;
            }else{
                *this += -other;
            }


        removeLeadingZeros();
        return *this;
    }
    // ==================== END MEMBER 5 (Subtraction - Part 1) ====================


    // ================= START MEMBER 6 (Multiplication - Part 1) =================
    // Multiplication assignment operator (x *= y)
    BigInt& operator*=(const BigInt& other) {
    // If either operand is zero, the result is zero
    if (number == "0" || other.number == "0") {
        number = "0";
        isNegative = false;
        return *this;
    }

    // XOR sign rule
    bool resultNegative = (isNegative != other.isNegative);

    int len1 = static_cast<int>(number.size());
    int len2 = static_cast<int>(other.number.size());
    vector<int> result(len1 + len2, 0);

    for (int i = len1 - 1; i >= 0; i--) {
        for (int j = len2 - 1; j >= 0; j--) {
            result[i + j + 1] += (number[i] - '0') * (other.number[j] - '0');
        }
    }

    for (int k = len1 + len2 - 1; k > 0; k--) {
        result[k - 1] += result[k] / 10;
        result[k] %= 10;
    }

    string product;
    for (int d : result) {
        product += static_cast<char>('0' + d);
    }

    number = product;
    isNegative = resultNegative;
    removeLeadingZeros();
    return *this;
}
    // ================== END MEMBER 6 (Multiplication - Part 1) ==================


    // ================= START MEMBER 7 (Division & Mod - Part 1) =================
    // Division assignment operator (x /= y)
    BigInt& operator/=(const BigInt& other) {
        // TODO: Implement this operator
        return *this;
    }
    // Modulus assignment operator (x %= y)
    BigInt& operator%=(const BigInt& other) {
        // TODO: Implement this operator
        return *this;
    }
    // ================== END MEMBER 7 (Division & Mod - Part 1) ==================


    // ==================== START MEMBER 4 (Addition - Part 2) ====================
    // Pre-increment operator (++x)
    BigInt& operator++() {
        *this += BigInt(1);
        return *this;
    }

    // Post-increment operator (x++)
    BigInt operator++(int) {
        BigInt temp(*this);
        ++(*this);
        return temp;
    }
    // ===================== END MEMBER 4 (Addition - Part 2) =====================


    // =================== START MEMBER 5 (Subtraction - Part 2) ===================
    // Pre-decrement operator (--x)
    BigInt& operator--() {
        *this -= BigInt(1);
        return *this;
    }

    // Post-decrement operator (x--)
    BigInt operator--(int) {
        BigInt temp;
        temp = *this;
        --(*this);
        return temp;
    }
    // ==================== END MEMBER 5 (Subtraction - Part 2) ====================


    // ================= START MEMBER 2 (Streams & Unary - Part 2) =================
    // Convert BigInt to string representation
    string toString() const {
        if (isNegative && number != "0")
            return "-" + number;
        return number;
    }

    // Output stream operator (for printing)
    friend ostream& operator<<(ostream& os, const BigInt& num) {
        return os << num.toString();
    }

    // Input stream operator (for reading from input)
    friend istream& operator>>(istream& is, BigInt& num) {
        string token;
        if (is >> token)
            num = BigInt(token);
        return is;
    }
    // ================== END MEMBER 2 (Streams & Unary - Part 2) ==================

    // Friend declarations for comparison operators
    friend bool operator==(const BigInt& lhs, const BigInt& rhs);
    friend bool operator<(const BigInt& lhs, const BigInt& rhs);
};


// ==================== START MEMBER 4 (Addition - Part 3) ====================
// Binary addition operator (x + y)
BigInt operator+(BigInt lhs, const BigInt& rhs) {
    lhs += rhs;
    return lhs;
}
// ===================== END MEMBER 4 (Addition - Part 3) =====================


// =================== START MEMBER 5 (Subtraction - Part 3) ===================
// Binary subtraction operator (x - y)
BigInt operator-(BigInt lhs, const BigInt& rhs) {
    lhs -= rhs;
    return lhs;
}
// ==================== END MEMBER 5 (Subtraction - Part 3) ====================


// ================= START MEMBER 6 (Multiplication - Part 2) =================
// Binary multiplication operator (x * y)
BigInt operator*(BigInt lhs, const BigInt& rhs) {
    lhs *= rhs;
    return lhs;
}
// ================== END MEMBER 6 (Multiplication - Part 2) ==================

// ================= START MEMBER 7 (Division & Mod - Part 2) =================
// Binary division operator (x / y)
BigInt operator/(BigInt lhs, const BigInt& rhs) {
    BigInt result;
    // TODO: Implement this operator
    return result;
}

// Binary modulus operator (x % y)
BigInt operator%(BigInt lhs, const BigInt& rhs) {
    BigInt result;
    // TODO: Implement this operator
    return result;
}
// ================== END MEMBER 7 (Division & Mod - Part 2) ==================


// ======================= START MEMBER 3 (Comparisons) =======================
// Equality comparison operator (x == y)
bool operator==(const BigInt& lhs, const BigInt& rhs) {
    if (lhs.isNegative != rhs.isNegative) {
        return false;
    }
    return lhs.number == rhs.number;
}

// Inequality comparison operator (x != y)
bool operator!=(const BigInt& lhs, const BigInt& rhs) {
    return !(lhs == rhs);
}

// Less-than comparison operator (x < y)
bool operator<(const BigInt& lhs, const BigInt& rhs) {
    if (lhs.isNegative && !rhs.isNegative) {
        return true;
    }
    if (!lhs.isNegative && rhs.isNegative) {
        return false;
    }

    if (!lhs.isNegative && !rhs.isNegative) {
        if (lhs.number.length() != rhs.number.length()) {
            return lhs.number.length() < rhs.number.length();
        }
        return lhs.number < rhs.number;
    }

    if (lhs.number.length() != rhs.number.length()) {
        return lhs.number.length() > rhs.number.length();
    }
    return lhs.number > rhs.number;
}

// Less-than-or-equal comparison operator (x <= y)
bool operator<=(const BigInt& lhs, const BigInt& rhs) {
    return (lhs < rhs) || (lhs == rhs);
}

// Greater-than comparison operator (x > y)
bool operator>(const BigInt& lhs, const BigInt& rhs) {
    return !(lhs <= rhs);
}

// Greater-than-or-equal comparison operator (x >= y)
bool operator>=(const BigInt& lhs, const BigInt& rhs) {
    return !(lhs < rhs);
}
// ======================== END MEMBER 3 (Comparisons) ========================


int main() {
    cout << "=== BigInt Class Test Program ===" << endl << endl;
    cout << "NOTE: All functions are currently empty." << endl;
    cout << "Your task is to implement ALL the functions above." << endl;
    cout << "The tests below will work once you implement them correctly." << endl << endl;

    /*
    // Test 1: Constructors and basic output
    cout << "1. Constructors and output:" << endl;
    BigInt a(12345);              // Should create BigInt from integer
    BigInt b("-67890");           // Should create BigInt from string
    BigInt c("0");                // Should handle zero correctly
    BigInt d = a;                 // Should use copy constructor
    cout << "a (from int): " << a << endl;        // Should print "12345"
    cout << "b (from string): " << b << endl;     // Should print "-67890"
    cout << "c (zero): " << c << endl;            // Should print "0"
    cout << "d (copy of a): " << d << endl << endl; // Should print "12345"

    // Test 2: Arithmetic operations
    cout << "2. Arithmetic operations:" << endl;
    cout << "a + b = " << a + b << endl;          // Should calculate 12345 + (-67890)
    cout << "a - b = " << a - b << endl;          // Should calculate 12345 - (-67890)
    cout << "a * b = " << a * b << endl;          // Should calculate 12345 * (-67890)
    cout << "b / a = " << b / a << endl;          // Should calculate (-67890) / 12345
    cout << "a % 100 = " << a % BigInt(100) << endl << endl; // Should calculate 12345 % 100

    // Test 3: Relational operators
    cout << "3. Relational operators:" << endl;
    cout << "a == d: " << (a == d) << endl;       // Should be true (12345 == 12345)
    cout << "a != b: " << (a != b) << endl;       // Should be true (12345 != -67890)
    cout << "a < b: " << (a < b) << endl;         // Should be false (12345 < -67890)
    cout << "a > b: " << (a > b) << endl;         // Should be true (12345 > -67890)
    cout << "c == 0: " << (c == BigInt(0)) << endl << endl; // Should be true (0 == 0)

    // Test 4: Unary operators and increments
    cout << "4. Unary operators and increments:" << endl;
    cout << "-a: " << -a << endl;                 // Should print "-12345"
    cout << "++a: " << ++a << endl;               // Should increment and print "12346"
    cout << "a--: " << a-- << endl;               // Should print "12346" then decrement
    cout << "a after decrement: " << a << endl << endl; // Should print "12345"

    // Test 5: Large number operations
    cout << "5. Large number operations:" << endl;
    BigInt num1("12345678901234567890");
    BigInt num2("98765432109876543210");
    cout << "Very large addition: " << num1 + num2 << endl;
    cout << "Very large multiplication: " << num1 * num2 << endl << endl;

    // Test 6: Edge cases and error handling
    cout << "6. Edge cases:" << endl;
    BigInt zero(0);
    BigInt one(1);
    try {
        BigInt result = one / zero;               // Should throw division by zero error
        cout << "Division by zero succeeded (unexpected)" << endl;
    } catch (const runtime_error& e) {
        cout << "Division by zero correctly threw error: " << e.what() << endl;
    }
    cout << "Multiplication by zero: " << one * zero << endl;        // Should be "0"
    cout << "Negative multiplication: " << BigInt(-5) * BigInt(3) << endl;  // Should be "-15"
    cout << "Negative division: " << BigInt(-10) / BigInt(3) << endl;       // Should be "-3"
    cout << "Negative modulus: " << BigInt(-10) % BigInt(3) << endl;        // Should be "-1"
    */

    return 0;
}
