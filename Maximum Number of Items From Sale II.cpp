class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();
        long long minPrice = 2000000000LL;
        
        vector<int> freq(n + 1, 0);

        for (auto &item : items) {
            int factor = item[0];
            int price = item[1];

            if (factor <= n) freq[factor]++;
            minPrice = min(minPrice, (long long)price);
        }

        vector<int> totalMultiples(n + 1, 0);

        for (int f = 1; f <= n; f++) {
            if (freq[f] == 0) continue;

            for (int m = f; m <= n; m += f) {
                totalMultiples[f] += freq[m];
            }
        }

        vector<pair<long long, long long>> deals;

        for (auto &item : items) {
            int factor = item[0];
            long long price = item[1];

            long long cnt = totalMultiples[factor] - 1;

            if (cnt > 0 && price < 2 * minPrice) {
                deals.push_back({price, cnt});
            }
        }

        sort(deals.begin(), deals.end());

        long long ans = 0;
        long long remBudget = budget;

        for (auto &[price, cnt] : deals) {
            long long take = min(cnt, remBudget / price);

            ans += 2 * take;
            remBudget -= take * price;

            if (take < cnt) break;
        }

        ans += remBudget / minPrice;

        return (int)ans;
    }
};
