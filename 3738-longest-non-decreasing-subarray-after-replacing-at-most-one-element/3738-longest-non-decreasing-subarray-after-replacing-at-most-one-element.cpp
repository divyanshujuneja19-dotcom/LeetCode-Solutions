
class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();

        vector<int> left(n, 1), right(n, 1);

        for (int i = 1; i < n; i++) {
            if (nums[i] >= nums[i - 1]) {
                left[i] = left[i - 1] + 1;
            }
        }

        for (int i = n - 2; i >= 0; i--) {
            if (nums[i] <= nums[i + 1]) {
                right[i] = right[i + 1] + 1;
            }
        }

        int ans = 1;

        for (int x : left) {
            ans = max(ans, x);
        }

        for (int i = 0; i < n; i++) {
            int l = (i > 0) ? left[i - 1] : 0;
            int r = (i + 1 < n) ? right[i + 1] : 0;

            if (i > 0 && i + 1 < n &&
                nums[i - 1] > nums[i + 1]) {
                ans = max(ans, max(l, r) + 1);
            } else {
                ans = max(ans, l + r + 1);
            }
        }

        return ans;
    }
};