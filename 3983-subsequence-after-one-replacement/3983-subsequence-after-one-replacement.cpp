
class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size(), m = t.size();

        if (n > m) return false;

        vector<int> left(n, -1), right(n, -1);

        // Match s from left to right
        int j = 0;
        for (int i = 0; i < n; i++) {
            while (j < m && s[i] != t[j])
                j++;

            if (j < m) {
                left[i] = j;
                j++;
            }
        }

        // Match s from right to left
        j = m - 1;
        for (int i = n - 1; i >= 0; i--) {
            while (j >= 0 && s[i] != t[j])
                j--;

            if (j >= 0) {
                right[i] = j;
                j--;
            }
        }

        // Already a subsequence
        if (left[n - 1] != -1)
            return true;

        // Try replacing each character
        for (int i = 0; i < n; i++) {
            int before = (i == 0) ? -1 : left[i - 1];
            int after = (i == n - 1) ? m : right[i + 1];

            // Both remaining parts must be matchable
            if ((i == 0 || before != -1) &&
                (i == n - 1 || after != -1) &&
                before + 1 < after) {
                return true;
            }
        }

        return false;
    }
};
