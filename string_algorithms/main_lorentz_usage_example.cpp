int main() {
    string test1 = "abb";
    string test2 = "abxb";
    string test3 = "banana"; // Has 2 squares: "anan", "nana"

    total_squares = 0;
    main_lorentz(test1);
    cout << "Squares in '" << test1 << "': " << total_squares << "\n"; // Outputs 1

    total_squares = 0;
    main_lorentz(test2);
    cout << "Squares in '" << test2 << "': " << total_squares << "\n"; // Outputs 0
    
    total_squares = 0;
    main_lorentz(test3);
    cout << "Squares in '" << test3 << "': " << total_squares << "\n"; // Outputs 2

    return 0;
}
