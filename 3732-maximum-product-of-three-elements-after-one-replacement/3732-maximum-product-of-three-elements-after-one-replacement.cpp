class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        long long mx1 = 0, mx2 = 0;

        for (int num : nums) {
            long long x = abs((long long)num);

            if (x >= mx1) {
                mx2 = mx1;
                mx1 = x;
            } 
            else if (x > mx2) {
                mx2 = x;
            }
        }

        return mx1 * mx2 * 100000LL;
    }
};
