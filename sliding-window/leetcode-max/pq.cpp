#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> maxSlidingWindow(vector<int>& nums, int k) {
        int n=nums.size();
        priority_queue<pair<int,int>> pq;
        vector<int> ans;
        for (int i=0; i<k; ++i) pq.push({nums[i],i});
        for (int l=0; l+k<nums.size(); ++l) {
            int r=l+k;
            ans.push_back(pq.top().first);
            while (!pq.empty() && pq.top().second<=l) pq.pop();
            pq.push({nums[r],r});
        }
        ans.push_back(pq.top().first);
        return ans;
    }
};
