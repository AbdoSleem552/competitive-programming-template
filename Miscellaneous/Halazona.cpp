vector < int > Halazona(vector < vector < int > > matrix) {  
    vector < int > result;
    int rows = matrix.size(), cols = matrix[0].size();
    int left = 0, right = cols-1, top = 0, bottom = rows-1;
    
    while (left <= right and top <= bottom) {
        for (int i = left; i <= right; i++) result.push_back(matrix[top][i]);
        top++;
        
        for (int i = top; i <= bottom; i++) result.push_back(matrix[i][right]);
        right--;
        
        if (top <= bottom) {
            for (int i = right; i >= left; i--) result.push_back(matrix[bottom][i]);           
            bottom--;
        }
        if (left <= right) {
            for (int i = bottom; i >= top; i--) result.push_back(matrix[i][left]);
            left++;
        }
    }
    return result;
}

vector < vector < int > > generate_halazona(int n) {
        vector<vector<int>> matrix(n, vector<int>(n, 0));
        int left = 0, right = n-1, top = 0, bottom = n-1, num = 1;
        while (left <= right && top <= bottom) {
            for (int i = left; i <= right; i++) matrix[top][i] = num++;
            top++;
            for (int i = top; i <= bottom; i++) matrix[i][right] = num++;
            right--;
            if (top <= bottom) {
                for (int i = right; i >= left; i--) matrix[bottom][i] = num++;
                bottom--;
            }
            if (left <= right) {
                for (int i = bottom; i >= top; i--) matrix[i][left] = num++;
                left++;
            }
        }
        return matrix;
}
