#include<bits/stdc++.h>
using namespace std;
using ll = long long;

const int N=5000;
ll x[N], dp[N];

signed main() {
  int n; cin >> n;
  ll sum=0;
  for (int i=0; i<n; ++i) 
    cin >> x[i], dp[i]=x[i], sum+=x[i];
  for (int len=2; len<=n; ++len) {
    for (int l=0; l+len-1<n; ++l) {
      int r=l+len-1;
      dp[l]=max(x[l]-dp[l+1],x[r]-dp[l]);
    }
  }
  cout << (sum+dp[0])/2 << '\n';
}
