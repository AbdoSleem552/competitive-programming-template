string add(string a, string b) {
    if (a.length() < b.length()) swap(a, b);

    int carry = 0;
    string result = "";

    int diff = a.length() - b.length();
    for (int i = b.length() - 1; i >= 0; i--) {
        int sum = (a[i + diff] - '0') + (b[i] - '0') + carry;
        carry = sum / 10;
        result += (sum % 10 + '0');
    }

    for (int i = diff - 1; i >= 0; i--) {
        int sum = (a[i] - '0') + carry;
        carry = sum / 10;
        result += (sum % 10 + '0');
    }

    if (carry) result += (carry + '0');
    reverse(result.begin(), result.end());
    return result;
}
