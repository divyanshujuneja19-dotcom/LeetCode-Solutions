class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();

        vector<int> left(n, 2), right(n, 2);
        left[0] = 1;
        right[n - 1] = 1;

        for (int i = 2; i < n; i++) {
            if (nums[i] - nums[i - 1] ==
                nums[i - 1] - nums[i - 2]) {
                left[i] = left[i - 1] + 1;
            }
        }

        for (int i = n - 3; i >= 0; i--) {
            if (nums[i + 1] - nums[i] ==
                nums[i + 2] - nums[i + 1]) {
                right[i] = right[i + 1] + 1;
            }
        }

        int ans = 2;

        for (int i = 0; i < n; i++) {
            ans = max(ans, left[i]);
            ans = max(ans, right[i]);

            if (i > 0)
                ans = max(ans, left[i - 1] + 1);

            if (i + 1 < n)
                ans = max(ans, right[i + 1] + 1);

            if (i > 0 && i + 1 < n) {
                long long diff =
                    (long long)nums[i + 1] - nums[i - 1];

                if (diff % 2 == 0) {
                    diff /= 2;

                    int L = 1, R = 1;

                    if (i >= 2 &&
                        (long long)nums[i - 1] - nums[i - 2] == diff)
                        L = left[i - 1];

                    if (i + 2 < n &&
                        (long long)nums[i + 2] - nums[i + 1] == diff)
                        R = right[i + 1];

                    ans = max(ans, L + 1 + R);
                }
            }
        }

        return min(ans, n);
    }
};