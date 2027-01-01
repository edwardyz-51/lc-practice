class Solution {
public:
    int minCostConnectPoints(vector<vector<int>>& points) {
        int N = points.size();
        vector<vector<int>>adj(N, vector<int>(N));
        for (int i = 0; i < N; ++i) {
            for (int j = i+1; j < N; ++j) {
                int dist = abs(points[i][0] - points[j][0]) + abs(points[i][1] - points[j][1]);
                adj[i][j]=dist;
                adj[j][i]=dist;
            }
        }
        priority_queue<pair<int,int>,vector<pair<int,int>>,greater<>>prims;
        vector<bool>seen(N);
        prims.emplace(0,0);
        int ans = 0, count = 0;
        while (!prims.empty()) {
            auto [cost,node] = prims.top();
            prims.pop();
            if (seen[node]) continue;
            seen[node] = true;
            ans+=cost;
            if (++count==N) return ans;
            for (int nextNode = 0; nextNode < N; ++nextNode) {
                if (seen[nextNode]) continue;
                prims.emplace(adj[node][nextNode],nextNode);
            }
        }
        return ans;

    }
};
