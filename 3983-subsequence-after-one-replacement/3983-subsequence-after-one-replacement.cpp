class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size();
        int m = t.size();
        if (n > m) return false;

        int i = 0, j = 0;
        while (i < n && j < m) {
            if (s[i] == t[j]) i++;
            j++;
        }
        if (i == n) return true;

        vector<int> prefixEnd(n + 1, m + 1);
        prefixEnd[0] = -1;
        int tPtr = 0;
        for (int idx = 0; idx < n; idx++) {
            while (tPtr < m && t[tPtr] != s[idx]) tPtr++;
            if (tPtr == m) break;
            prefixEnd[idx + 1] = tPtr;
            tPtr++;
        }

        vector<int> suffixStart(n + 1, -1);
        suffixStart[n] = m;
        tPtr = m - 1;
        for (int idx = n - 1; idx >= 0; idx--) {
            while (tPtr >= 0 && t[tPtr] != s[idx]) tPtr--;
            if (tPtr < 0) break;
            suffixStart[idx] = tPtr;
            tPtr--;
        }

        for (int skip = 0; skip < n; skip++) {
            int leftEnd = prefixEnd[skip];
            int rightStart = suffixStart[skip + 1];
            if (leftEnd != m + 1 && rightStart != -1 && leftEnd + 1 <= rightStart - 1) {
                return true;
            }
        }

        return false;
    }
};