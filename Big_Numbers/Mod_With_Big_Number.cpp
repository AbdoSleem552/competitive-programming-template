// Big integer modulo: a % b
// O(n*m)
string mod(string a, string b) {
    string remainder = "";

    for (char digit : a) {
        remainder += digit;

        // Remove leading zeros
        while (remainder.size() > 1 && remainder[0] == '0')
            remainder.erase(remainder.begin());

        // Subtract b from remainder while remainder >= b
        while (compare(remainder, b) >= 0) {
            remainder = subtract(remainder, b);
        }
    }

    return remainder;
}
