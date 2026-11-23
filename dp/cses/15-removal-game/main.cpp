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
  ll n; cin >> n;
  vector<ll> x(n);
  for (ll &i : x) cin >> i;
  vector<ll> pref(n+1);
  for (ll i=1; i<=n; ++i) pref[i]=pref[i-1]+x[i-1];
  function<ll(ll,ll)> sum = [&](ll l, ll r) {
    return pref[r+1]-pref[l];
  };
  // vector<vector<vector<ll>>> dp(n,vector<vector<ll>>(n,vector<ll>(2,LLONG_MIN)));
  ll dp[5000][5000][2];
  for (int i=0; i<5000; ++i) 
    for (int j=0; j<5000; ++j)
      dp[i][j][0]=dp[i][j][1]=LLONG_MIN;
  for (ll i=0; i<n; ++i) dp[i][i][0]=dp[i][i][1]=x[i];
  for (ll len=2; len<=n; ++len) {
    for (ll l=0; l+len-1<n; ++l) {
      ll r=l+len-1;
      chmax(dp[l][r][0],x[l]+sum(l+1,r)-max(dp[l+1][r][0],dp[l+1][r][1]));
      chmax(dp[l][r][1],x[r]+sum(l,r-1)-max(dp[l][r-1][0],dp[l][r-1][1]));
    }
  }
  cout << max(dp[0][n-1][0],dp[0][n-1][1]) << '\n';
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
