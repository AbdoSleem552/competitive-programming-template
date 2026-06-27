pair<string, int> divide_by_int(string num, int divisor) {
    if (divisor == 0) {
        throw invalid_argument("Division by zero");
    }

    string quotient = "";
    int remainder = 0;

    for (char digit : num) {
        int current = remainder * 10 + (digit - '0');
        quotient += (current / divisor) + '0';
        remainder = current % divisor;
    }

    // Remove leading zeros
    size_t first_non_zero = quotient.find_first_not_of('0');
    if (first_non_zero != string::npos)
        quotient = quotient.substr(first_non_zero);
    else
        quotient = "0";

    return {quotient, remainder}; // Quotient and Remainder
}
