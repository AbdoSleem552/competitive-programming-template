enum class NumSystem {
    STANDARD,  // Base-10, Binary, Hex (Leading zeros are removed, standard carry)
    BIJECTIVE  // Excel Columns, (Length matters, modified carry)
};

struct BigNumericBase {
    vector<int> digits; 
    int base;                
    NumSystem system;

    // 1. CONSTRUCTOR: From an existing vector
    BigNumericBase(const vector<int>& d, int b, NumSystem sys = NumSystem::STANDARD) 
        : digits(d), base(b), system(sys) {
        if (base < 2) throw invalid_argument("Base must be at least 2.");
        if (digits.empty()) digits = {0};
        
        // Only strip leading zeros in Standard math
        if (system == NumSystem::STANDARD) cleanLeadingZeros();
    }

    // 2. CONSTRUCTOR: Generate the K-th sequence element mathematically
    BigNumericBase(ll k, int b, NumSystem sys = NumSystem::STANDARD) 
        : base(b), system(sys) {
        if (base < 2) throw invalid_argument("Base must be at least 2.");
        
        if (system == NumSystem::STANDARD) {
            if (k == 0) { digits = {0}; return; }
            ll temp = abs(k);
            while (temp > 0) {
                digits.push_back(temp % base);
                temp /= base;
            }
        } else {
            // Bijective mapping (1-based index)
            // If K = 1 -> returns [0] (e.g. 'A')
            // If K = 27 in Base-26 -> returns [0, 0] (e.g. 'AA')
            if (k <= 0) throw invalid_argument("Bijective sequences start at index 1.");
            ll temp = k;
            while (temp > 0) {
                temp -= 1; // The bijective shift
                digits.push_back(temp % base);
                temp /= base;
            }
        }
        reverse(digits.begin(), digits.end());
    }

    // 3. ADDITION: Add an integer offset (Highly Optimized)
    BigNumericBase operator+(ll k) const {
        vector<int> result = digits;
        reverse(result.begin(), result.end()); // Reverse so index 0 is the smallest digit
        
        ll carry = abs(k);
        
        // Add to existing string length
        for (size_t i = 0; i < result.size() && carry > 0; i++) {
            ll sum = result[i] + carry;
            result[i] = sum % base;
            carry = sum / base;
        }

        // Expand the string length if carry remains
        while (carry > 0) {
            if (system == NumSystem::BIJECTIVE) {
                carry -= 1; // The bijective shift for new leading characters
            }
            result.push_back(carry % base);
            carry /= base;
        }
        
        reverse(result.begin(), result.end()); // Reverse back to normal
        return BigNumericBase(result, base, system);
    }

    // 4. ADDITION: Vector + Vector
    BigNumericBase operator+(const BigNumericBase& other) const {
        if (system == NumSystem::BIJECTIVE) {
            throw logic_error("Adding two strings together in Bijective math is invalid. Use + K instead.");
        }
        if (base != other.base) throw invalid_argument("Base mismatch!");
        
        vector<int> result;
        int carry = 0;
        int i = digits.size() - 1, j = other.digits.size() - 1;

        while (i >= 0 || j >= 0 || carry > 0) {
            int sum = carry;
            if (i >= 0) sum += digits[i--];
            if (j >= 0) sum += other.digits[j--];
            result.push_back(sum % base);
            carry = sum / base;
        }
        reverse(result.begin(), result.end());
        return BigNumericBase(result, base, system);
    }

    // Helper to print the vector mapped to characters if needed
    void print(string charMap = "") const {
        cout << (system == NumSystem::STANDARD ? "[STD] " : "[BIJ] ");
        for (int digit : digits) {
            if (charMap.empty()) cout << digit << " ";
            else cout << charMap[digit];
        }
        cout << "\n";
    }

private:
    void cleanLeadingZeros() {
        int start = 0;
        while (start < digits.size() - 1 && digits[start] == 0) start++;
        if (start > 0) digits = vector<int>(digits.begin() + start, digits.end());
    }
};
