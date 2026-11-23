#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ld = long double;

#define f first
#define s second
#define mod(a, b) (((a)%(b)+(b))%(b))
#define chmax(x, y) x = max(x, y)
#define chmin(x, y) x = min(x, y)

#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
template <class T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, 
tree_order_statistics_node_update>;

const ll MAX_N = 1e5 + 5;
const ll MOD = 1e9 + 7;
const ll BIG = 1e18;
const ld EPS = 1e-9;
const ll dx[4] = {1, 0, -1, 0}, dy[4] = {0, 1, 0, -1};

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
  ll a,b; cin >> a >> b;
  int n=500;
  vector<vector<int>> dp(n+1, vector<int>(n+1, INT_MAX));
  dp[1][1]=0;
  for (int r=1; r<=n; ++r) {
    for (int c=1; c<=n; ++c) {
      if (r==c) dp[r][c]=0;
      for (int nc=1; nc<=c && nc+c<=n; ++nc) {
        chmin(dp[r][c+nc],1+dp[r][c]+dp[r][nc]);
      }
      for (int nr=1; nr<=r && nr+r<=n; ++nr) {
        chmin(dp[r+nr][c],1+dp[r][c]+dp[nr][c]);
      }
    }
  }
  // for (int i=1; i<10; ++i) {
  //   for (int j=1; j<10; ++j) {
  //     cout << dp[i][j] << ' ';
  //   }
  //   cout << '\n';
  // }
  cout << dp[a][b] << '\n';
}

signed main() {
  setio();
  ll tc = 1;
  // cin >> tc;
  while (tc--) {
    // cout << "tc 1:\n";
    solve();
  }
}
