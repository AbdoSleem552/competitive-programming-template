int main() {
    int n = 4;
    vector<int> perm = {2, 3, 1, 4};
    
    cout << "The rank of the permutation is: " << getPermutationRank(n, perm) << "\n";
    // Output: 9
    
    return 0;
}
