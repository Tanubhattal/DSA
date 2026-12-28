class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = static_cast<int>(lights.size());
        vector<int> bestRight(n, -1);
        for (int i = 0; i < n; ++i) {
            if (lights[i] > 0) {
                int L = max(0, i - lights[i]);
                int R = min(n - 1, i + lights[i]);
                bestRight[L] = max(bestRight[L], R);
            }
        }
        int curMax = -1;
        for (int i = 0; i < n; ++i) {
            curMax = max(curMax, bestRight[i]);
            bestRight[i] = curMax;
        }
        int additional = 0;
        int i = 0;
        while (i < n) {
            if (bestRight[i] >= i) {
                i = bestRight[i] + 1;
            } else {
                ++additional;
                int rightCovered = min(n - 1, i + 2);
                i = rightCovered + 1;
            }
        }

        return additional;
    }
};