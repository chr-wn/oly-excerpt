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

const int MAX_N = 1e5 + 5;
const ll MOD = 1e9 + 7;
const ll BIG = 1e18;
const ld EPS = 1e-9;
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
  int n,x; cin >> n >> x;
  vector<int> v(n);
  for (int &i : v) cin >> i;
  vector<vector<int>> dp(n+1, vector<int>(x+1));
  dp[0][0]=1;
  for (int i=0; i<n; ++i) {
    for (int j=0; j<=x; ++j) {
      for (int &c : v) {
        if (j+c<=x) dp[i+1][j+c]+=dp[i][j];
      }
    }
  }
  for (auto &i : dp) {
    cout << i << '\n';
  }
  cout << dp[n][x] << '\n';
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
