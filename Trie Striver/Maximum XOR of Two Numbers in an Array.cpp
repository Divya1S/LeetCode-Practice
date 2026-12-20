Problem Statement: 
Given an integer array nums of size N. return the maximum result of nums[i] ^ nums[j] (bitwise XOR) where
0 <= i <= j < N. 

Constraints: 
1 <= N <= 2 * 10^5
0 <= nums[i] <= 2^31 - 1

Examples
Example 1
Input: nums = [3, 10, 5, 25, 2, 8]
Output: 28
Explanation: The maximum XOR comes from 5 ^ 25:
5 = {00101}_2 
25 = {11001}_2 
