class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();
        vector<pair<int, int>> prefix(n), suffix(n);
        prefix[0] = {1, nums[1]-nums[0]};

        for(int i=1; i<n; i++) {
            int pl = prefix[i-1].first;
            int pd = prefix[i-1].second;

            if(nums[i]-nums[i-1] == pd) {
                prefix[i] = {pl+1, pd};
            }
            else {
                prefix[i] = {2, nums[i]-nums[i-1]};
            }
        }

        suffix[n-1] = {1, nums[n-1]-nums[n-2]};
        for(int i=n-2; i>=0; i--) {
            int nl = suffix[i+1].first;
            int nd = suffix[i+1].second;

            if(nums[i+1]-nums[i] == nd) {
                suffix[i] = {nl+1, nd};
            }
            else {
                suffix[i] = {2, nums[i+1]-nums[i]};
            }
        }

        int ans = 2;
        for(int i=0; i<n; i++) {
            if(i < n-1) {
                ans = max(ans, suffix[i+1].first+1);
            }
            if(i > 0) {
                ans = max(ans, prefix[i-1].first+1);
            }

            if(i == 0 || i == n-1) continue;

            if(abs(nums[i+1]-nums[i-1]) % 2 == 0) ans = max(ans, 3);
            if(nums[i+1]-nums[i-1] == 2*prefix[i-1].second) ans = max(ans, prefix[i-1].first+2);
            if(nums[i+1]-nums[i-1] == 2*suffix[i+1].second) ans = max(ans, suffix[i+1].first+2);

            if(nums[i-1]+prefix[i-1].second == nums[i+1]-suffix[i+1].second) {
                if(prefix[i-1].second == suffix[i+1].second) ans = max(ans, 1+prefix[i-1].first+suffix[i+1].first);
            }
        }

        return ans;
    }
};