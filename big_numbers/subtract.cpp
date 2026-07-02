string subtract(string a, string b) {
    // Make sure a >= b
    if (a.length() < b.length()) swap(a, b);
    else if (a.length() == b.length() && a < b) swap(a, b);

    // Pad b with leading zeros
    while (b.length() < a.length())
        b = '0' + b;

    string result = "";
    int carry = 0;

    for (int i = a.length() - 1; i >= 0; i--) {
        int digitA = a[i] - '0';
        int digitB = b[i] - '0' + carry;

        if (digitA < digitB) {
            digitA += 10;
            carry = 1;
        } else {
            carry = 0;
        }

        result += (digitA - digitB) + '0';
    }

    // Remove leading zeros
    while (result.size() > 1 && result.back() == '0')
        result.pop_back();

    reverse(result.begin(), result.end());
    return result;
}
