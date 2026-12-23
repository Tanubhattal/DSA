class Solution {
public:
    long long appealSum(string s) {
        long long last[26];
        for (int i = 0; i < 26; ++i) last[i] = -1;
        long long ans = 0, cur = 0;
        for (int i = 0; i < (int)s.size(); ++i) {
            int c = s[i] - 'a';
            cur += i - last[c];
            ans += cur;
            last[c] = i;
        }
        return ans;
    }
};