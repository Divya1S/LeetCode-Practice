//Two pass solution
// class Solution {
// private: 
//     //Finds the index of the Next Smaller Element for each bar(n if none exists)
//     vector<int> findNSE(vector<int>& heights) {
//         int n = heights.size();
//         vector<int> nse(n);
//         stack<int> st;

//         for (int i = n - 1; i >= 0; i--) {
//             while(!st.empty() && heights[st.top()] >= heights[i]) {
//                 st.pop();
//             }
//             nse[i] = st.empty() ? n : st.top();
//             st.push(i);
//         }
//         return nse;
//     }

//     //Finds the index of the Previous Smaller Element for each bar (-1 if none exists) 
//     vector<int> findPSE(vector<int>& heights) {
//         int n = heights.size();
//         vector<int> pse(n);
//         stack<int> st;

//         for (int i = 0; i < n; i++) {
//             while(!st.empty() && heights[st.top()] >= heights[i]) {
//                 st.pop();
//             }
//             pse[i] = st.empty() ? -1 : st.top();
//             st.push(i);
//         }
//         return pse;
//     }
// public:
//     int largestRectangleArea(vector<int> &heights) {
//         int n = heights.size();
//         vector<int> nse = findNSE(heights);
//         vector<int> pse = findPSE(heights);

//         int maxArea = 0;
//         for (int i = 0; i < n; i++) {
//             int width = nse[i] - pse[i] - 1;
//             maxArea = max(maxArea, heights[i] * width);
//         }
//         return maxArea;
//     }
// };

// TC: O(N)
// findNSE takes O(2N) each index is pushed and popped from the stack atmost once 
// findPSE takes O(2N) for the same reason 
// The final area loop takes O(N) 
// Total: O(5N) ~ O(N)

// SC: O(N)
// nse and pse arrays take O(N) each and each stack holds atmost O(N)

//Single Pass (On the fly)
class Solution {
private: 
public:
    int largestRectangleArea(vector<int> &heights) {
        int n = heights.size();
        stack<int> st;
        int maxArea = 0;

        for (int i = 0; i < n; i++) {
            while(!st.empty() && heights[st.top()] > heights[i]) {
                int element = st.top();
                st.pop();
                int nse = i;
                int pse = st.empty() ? -1 : st.top();
                maxArea = max(maxArea, heights[element] * (nse - pse - 1));
            }
            st.push(i);
        }

        //Process leftover elements (no smaller element to their right)
        while(!st.empty()) {
            int element = st.top();
            st.pop();
            int nse = n;
            int pse = st.empty() ? -1 : st.top();
            maxArea = max(maxArea, heights[element] * (nse - pse - 1));
        }

        return maxArea;
    }
};

// TC: O(N)
// each index is pushed once and popped at most once across both loops giving O(2N) ~ O(N) 

// SC: O(N)
// Only single stack 