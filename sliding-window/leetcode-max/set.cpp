#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> maxSlidingWindow(vector<int>& nums, int k) {
        int n=nums.size();
        multiset<int> s;
        vector<int> ans;
        for (int i=0; i<k; ++i) s.insert(nums[i]);
        for (int l=0; l+k<nums.size(); ++l) {
            int r=l+k;
            ans.push_back(*(--s.end()));
            s.insert(nums[r]);
            s.erase(s.find(nums[l]));
        }
        ans.push_back(*(--s.end()));
        return ans;
    }
};
