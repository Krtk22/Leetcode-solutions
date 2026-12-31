class Solution {
public:
    int findCenter(vector<vector<int>>& edges) {
        
        int n = edges.size();
        vector<int> freq(n + 2, 0);

        for(auto& it : edges) {
            freq[it[0]]++;
            freq[it[1]]++;
        }

        for(int i = 1; i < freq.size(); i++) {
            if(freq[i] == n) return i;
        }

        return 0;
    }
};