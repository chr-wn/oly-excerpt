#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> maxSlidingWindow(vector<int>& nums, int k) {
        deque<pair<int,int>> dq;
        vector<int> ans;
        for (int i=0; i<k; ++i) {
            while (dq.empty() || nums[i]>dq.back().first) dq.pop_back();
            dq.push_back({nums[i],i});
        }
        for (int l=0; l+k<nums.size(); ++l) {
            int r=l+k;
            while (!dq.empty() && dq.front().second<l) dq.pop_front();
            ans.push_back(dq.front().first);
            while (!dq.empty() && dq.back().first<nums[r]) dq.pop_back();
            dq.push_back({nums[r],r});
        }
        return ans;
    }
};
