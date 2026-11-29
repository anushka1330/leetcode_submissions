class Solution {
public:
    vector<string> summaryRanges(vector<int>& nums) {
        int n = nums.size();
        vector<string> ans;
        if (n == 0) {
            return ans;
        }
        int st = nums[0];
        // Scan and detect where consecutive continuity breaks
        for (int i = 1; i < n; i++) {
            // Note: Use long long or subtraction to avoid 32-bit signed overflow if nums[i-1] + 1 overflows INT_MAX
            if (1LL * nums[i] != 1LL * nums[i - 1] + 1) {
                if (st == nums[i - 1]) {
                    ans.push_back(to_string(st));
                } else {
                    ans.push_back(to_string(st) + "->" + to_string(nums[i - 1]));
                }
                st = nums[i];
            }
        }
        // Flush the trailing segment
        if (st == nums.back()) {
            ans.push_back(to_string(st));
        } else {
            ans.push_back(to_string(st) + "->" + to_string(nums.back()));
        }
        return ans;
    }
};