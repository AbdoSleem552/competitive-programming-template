class MedianFinder {
private:
    // Max-Heap for the smaller half of numbers
    priority_queue<int> left_half; 
    
    // Min-Heap for the larger half of numbers
    priority_queue<int, vector<int>, greater<int>> right_half; 

public:
    MedianFinder() {}
    
    // Time Complexity: O(log N)
    void addNum(int num) {
        // 1. Always push to the max-heap first
        left_half.push(num);
        
        // 2. Ensure every element in left is <= every element in right
        if (!left_half.empty() && !right_half.empty() && left_half.top() > right_half.top()) {
            right_half.push(left_half.top());
            left_half.pop();
        }
        
        // 3. Balance the sizes: left_half can have at most 1 more element than right_half
        if (left_half.size() > right_half.size() + 1) {
            right_half.push(left_half.top());
            left_half.pop();
        } else if (right_half.size() > left_half.size()) {
            left_half.push(right_half.top());
            right_half.pop();
        }
    }
    
    // Time Complexity: O(1)
    double findMedian() {
        if (left_half.size() > right_half.size()) {
            return left_half.top(); // Odd total elements
        } else {
            // Even total elements, return the average of both tops
            return (left_half.top() + right_half.top()) / 2.0; 
        }
    }
};
