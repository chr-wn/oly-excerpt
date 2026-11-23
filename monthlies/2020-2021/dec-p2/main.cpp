#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ld = long double;

#define f first
#define s second
#define mod(a, b) (((a)%(b)+(b))%(b))
#define chmax(x, y) x = max(x, y)
#define chmin(x, y) x = min(x, y)
#define all(a) (a).begin(), (a).end()
#define rall(a) (a).rbegin(), (a).rend()

#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
template <class T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, 
tree_order_statistics_node_update>;

const int MAX_N = 1e5 + 5;
const ll MOD = 1e9+7;
const int dx[4] = {1, 0, -1, 0}, dy[4] = {0, 1, 0, -1};

void setio(string s="") {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  if (size(s)) {
    freopen((s+".in").c_str(),"r",stdin);
    freopen((s+".out").c_str(),"w",stdout);
  }
}

#ifdef LOCAL
  #include "debug.h"
#endif

void solve() {
  string s; cin >> s;
  int n=s.size();
  vector<int> v(n);
  for (int i=0; i<n; ++i) {
    if (s[i]=='A') v[i]=0;
    else if (s[i]=='C') v[i]=1;
    else if (s[i]=='T') v[i]=2;
    else if (s[i]=='G') v[i]=3;
    else v[i]=4;
  }
  vector<vector<int>> dp(n,vector<int>(4));
  for (int i=0; i<n; ++i) {
    if (v[0]==4) {
      for (int c=0; c<4; ++c) {
        dp[i][c]=1;
      }
    }
    else {
      dp[i][v[0]]=1;
    }
  }
  for (int i=0; i<n; ++i) {
    vector<vector<int>> ddp(n,vector<int>(4));
    for (int c=0; c<4; ++c) {
      ddp[i][v[i]]=dp[i][c];
      for (int j=i+1; j<n; ++j) {
        int sum=0;
        for (int d=0; d<4; ++d) {
          sum += ddp[j-1][d];
        }
        for (int d=0; d<4; ++d) {
          if (v[i]<4 && v[i]!=d) ddp[j][d]=0;
          else ddp[j][d]=sum-ddp[j-1][d];
        }
        for (int d=0; d<4; ++d) {
          dp[j][v[i+1]]+=ddp[j][d];
        }
      }
    }
  }
  cout << dp << '\n';
}

signed main() {
  setio();
  int tc = 1;
  // cin >> tc;
  while (tc--) {
    // cout << "tc 1:\n";
    solve();
  }
}
