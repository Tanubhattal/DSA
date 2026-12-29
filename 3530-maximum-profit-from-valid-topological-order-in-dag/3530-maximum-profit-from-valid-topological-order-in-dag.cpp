class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        vector<int> prereqMask(n, 0);
        for (const auto& e : edges) {
            prereqMask[e[1]] |= (1 << e[0]);
        }

        int fullMask = (1 << n) - 1;
        vector<int> dp(1 << n, -1);
        dp[0] = 0;

        for (int mask = 0; mask < fullMask; ++mask) {
            if (dp[mask] == -1) continue;
            int pos = __builtin_popcount(mask) + 1;
            for (int i = 0; i < n; ++i) {
                if (!((mask >> i) & 1) && ((mask & prereqMask[i]) == prereqMask[i])) {
                    int nextMask = mask | (1 << i);
                    dp[nextMask] = max(dp[nextMask], dp[mask] + score[i] * pos);
                }
            }
        }

        return dp[fullMask];
    }
};