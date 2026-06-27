string multiply_by_int(string num, int multiplier) {
    if (multiplier == 0 || num == "0") return "0";

    string result = "";
    int carry = 0;

    for (int i = num.size() - 1; i >= 0; --i) {
        int product = (num[i] - '0') * multiplier + carry;
        carry = product / 10;
        result += (product % 10) + '0';
    }

    while (carry > 0) {
        result += (carry % 10) + '0';
        carry /= 10;
    }

    reverse(result.begin(), result.end());
    return result;
}
