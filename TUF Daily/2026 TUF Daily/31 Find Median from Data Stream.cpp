//Two Heaps(Max-Heap + Min Heap) balancing technique:
class MedianFinder {
public:
    priority_queue<int> left_max_heap;
    priority_queue<int, vector<int>, greater<int>> right_min_heap;

    MedianFinder() {}

    void addNum(int num) {
        if (left_max_heap.empty() || num <= left_max_heap.top()) {
            left_max_heap.push(num);
        } else {
            right_min_heap.push(num);
        }

        if (left_max_heap.size() > right_min_heap.size() + 1) {
            right_min_heap.push(left_max_heap.top());
            left_max_heap.pop();
        } else if (right_min_heap.size() > left_max_heap.size()) {
            left_max_heap.push(right_min_heap.top());
            right_min_heap.pop();
        }
    }

    double findMedian() {
        if (left_max_heap.size() == right_min_heap.size()) {
            return left_max_heap.top() + (right_min_heap.top() - left_max_heap.top()) / 2.0;
        }
        return static_cast<double>(left_max_heap.top());
    }
};

// TC: 
// addNum(int num): O(logn) 
// where n is total number of elements added so far 
// pushing to a heap and rebalancing at most one element between heaps each takes O(logn) time 
// findMedian(): O(1) to inspect the top of heap 

// SC: O(n) 
// to store all n elements across the 2 heaps 