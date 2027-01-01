class Solution {
    using state = pair<int,pair<int,int>>;
public:
    int minimumEffortPath(vector<vector<int>>& heights) {
        int N = heights.size(), M = heights.front().size();
        constexpr int dir[5] = {0,1,0,-1,0};
        priority_queue<state,vector<state>,greater<>> minq;
        vector<vector<int>>best(N,vector<int>(M,INT_MAX));
        best[0][0]=0;
        minq.emplace(0,pair<int,int>{0,0});
        while(!minq.empty()) {
            auto [effort, loc] = minq.top();
            auto [row,col] = loc;
            minq.pop();
            if (effort > best[row][col]) continue;
            if (row + 1 == N && col + 1 == M) return effort;
            for (int i = 0; i < 4; ++i) {
                int nr = row + dir[i], nc = col + dir[i+1];
                if (nr < 0 || nc < 0 || nr == N || nc == M) continue;
                int newCost = max(effort,abs(heights[row][col]-heights[nr][nc]));
                if (newCost < best[nr][nc]) {
                    best[nr][nc] = newCost;
                    minq.emplace(newCost,pair<int,int>{nr,nc});
                }
            }
        }
        return 0;


    }
};