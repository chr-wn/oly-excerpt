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
  vector<vector<vector<int>>> dp(n,vector<vector<int>>(4,vector<int>(4)));
  vector<vector<int>> cnt(4,vector<int>(4));
  for (int d=0; d<4; ++d) {
    if (v[0]==4) {
      for (int e=0; e<4; ++e) {
        cnt[d][e]=1;
      }
    }
    else {
      cnt[d][v[0]]=1;
    }
  }
  for (int i=0; i<n; ++i) {
    for (int d=0; d<4; ++d) {
      int sum=0;
      if (i>0) {
        for (int e=0; e<4; ++e) {
          sum += dp[i-1][d][e];
        }
      }
      for (int e=0; e<4; ++e) {
        if (i>0) {
          if (v[i]<4) {
            if (e==v[i]) cnt[d][e]+=sum-dp[i-1][d][e];
            else cnt[d][e]+=0;
          }
          else cnt[d][e]+=sum-dp[i-1][d][e];
        }
        if (v[i]<4) {
          if (e==v[i]) dp[i][d][e]+=cnt[e][d];
          else dp[i][d][e]=0;
        }
        else dp[i][d][e]+=cnt[e][d];
      }
    }
    cout << cnt << '\n';
  }
  int ans=0;
  for (int d=0; d<4; ++d) {
    for (int e=0; e<4; ++e) {
      ans += dp[n-1][d][e];
    }
  }
  cout << ans << '\n';
  for (int i=0; i<n; ++i) {
    cout << s[i] << ' ' << dp[i] << '\n';
  }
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
