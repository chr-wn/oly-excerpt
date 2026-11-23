#include <bits/stdc++.h>
#include <climits>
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
  string a,b; cin >> a >> b;
  ll n=a.size(), m=b.size();
  vector<vector<ll>> dp(n,vector<ll>(m,LLONG_MAX));
  dp[0][0]=(a[0]!=b[0]);
  for (ll i=0; i<n; ++i) {
    for (ll j=0; j<m; ++j) {
      if (i+1<n) chmin(dp[i+1][j],dp[i][j]+1);
      if (j+1<m) chmin(dp[i][j+1],dp[i][j]+1);
      if (i+1<n && j+1<m) chmin(dp[i+1][j+1],dp[i][j]+(a[i+1]!=b[j+1]));
    }
  }
  // cout << dp << '\n';
  cout << dp[n-1][m-1] << '\n';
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
