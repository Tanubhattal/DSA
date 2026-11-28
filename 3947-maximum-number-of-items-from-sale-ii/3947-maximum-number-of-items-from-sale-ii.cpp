#include <vector>
#include <algorithm>
#include <numeric>

using namespace std;

class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = static_cast<int>(items.size());
        int max_factor = 0;
        long long min_price = items[0][1];

        for (const auto& item : items) {
            max_factor = max(max_factor, item[0]);
            min_price = min(min_price, static_cast<long long>(item[1]));
        }

        vector<long long> factor_cnt(max_factor + 1, 0);
        for (const auto& item : items) {
            factor_cnt[item[0]] += 1;
        }

        // total_with_factor[d] = count of items whose factor is a multiple of d
        vector<long long> total_with_factor(max_factor + 1, 0);
        for (int d = 1; d <= max_factor; ++d) {
            for (int m = d; m <= max_factor; m += d) {
                total_with_factor[d] += factor_cnt[m];
            }
        }

        // Only consider boosted pairs where price <= 2 * min_price
        vector<pair<long long, long long>> boosts;
        boosts.reserve(n);
        for (int i = 0; i < n; ++i) {
            long long price = items[i][1];
            long long gain = total_with_factor[items[i][0]] - 1;
            if (gain > 0 && price <= 2 * min_price) {
                boosts.emplace_back(price, gain);
            }
        }

        sort(boosts.begin(), boosts.end());

        long long rem_budget = budget;
        long long total_items = 0;

        for (const auto& [price, gain] : boosts) {
            if (price > rem_budget) {
                break;
            }
            long long take = min(gain, rem_budget / price);
            total_items += take * 2;
            rem_budget -= take * price;
        }

        total_items += rem_budget / min_price;
        return static_cast<int>(total_items);
    }
};