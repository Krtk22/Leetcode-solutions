class Solution {
public:
    // Memoization
    int m[1001][1501];

    int solve(vector<vector<int>>& items, int budget, vector<int>& copies, int minPrice, int n) {
        if(n == 0) {
            return budget/minPrice;
        }

        if(m[n][budget] != -1) return m[n][budget];

        int take = 0;
        int price = items[n - 1][1];

        if(price <= budget) {
            take = 1 + copies[n - 1] + solve(items, budget - price, copies, minPrice, n - 1);
        }

        int skip = solve(items, budget, copies, minPrice, n - 1);

        return m[n][budget] = max(take, skip);
    }

    int maximumSaleItems(vector<vector<int>>& items, int budget) {

        int n = items.size();

        vector<int> copies(n, 0);
        int minPrice = INT_MAX;

        for(int i = 0; i < n; i++) {
            
            int copy = 0;
            minPrice = min(minPrice, items[i][1]);
            
            for(int j = 0; j < n; j++) {
                if(i == j) continue;
                if(items[j][0] % items[i][0] == 0) copy++;
            }

            copies[i] = copy;
        }

        // memset(m, -1, sizeof(m));
        // return solve(items, budget, copies, minPrice, n);
        
        // TABULATION
        vector<vector<int>> t(n + 1, vector<int>(budget + 1, 0));

        // for n = 0 base case
        for(int b = 0; b <= budget; b++) {
            t[0][b] = b / minPrice;
        }

        for(int i = 1; i <= n; i++) {
            for(int b = 0; b <= budget; b++) {
                int price = items[i - 1][1];
                int take = 0;

                if(price <= b) {
                    take = 1 + copies[i - 1] + t[i - 1][b - price];
                }
                int skip = t[i - 1][b];

                t[i][b] = max(take, skip);
            }
        }

        return t[n][budget];

    }
};