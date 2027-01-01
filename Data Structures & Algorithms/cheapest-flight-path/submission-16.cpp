class Solution {
public:
    int findCheapestPrice(int n, vector<vector<int>>& flights,
                          int src, int dst, int k) {
        vector<int> best(n, INT_MAX);
        best[src] = 0;
        for (int i = 0; i <= k; ++i) {
            vector<int> next = best;
            for (const auto& f : flights) {
                int u = f[0], v = f[1], cost = f[2];

                if (best[u] == INT_MAX) continue;

                next[v] = min(next[v], best[u] + cost);
            }

            best = move(next);
        }

        return best[dst] == INT_MAX ? -1 : best[dst];
    }
};