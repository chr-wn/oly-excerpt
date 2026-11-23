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
  ll n,m; cin >> n >> m;
  vector<ll> a(n), b(m);
  for (ll &i : a) cin >> i;
  for (ll &i : b) cin >> i;
  vector<vector<int>> dp(n+1,vector<int>(m+1));
  for (ll i=0; i<=n; ++i) {
    for (ll j=0; j<=m; ++j) {
      if (i+1<=n) chmax(dp[i+1][j],dp[i][j]);
      if (i+1<=n && j+1<=m){
        chmax(dp[i+1][j+1],dp[i][j]);
        if (a[i]==b[j]) {
          chmax(dp[i+1][j+1],dp[i][j]+1);
        }
        chmax(dp[i+1][j+1],dp[i+1][j]);
      } 
    }
  }
  vector<int> ans;
  int i=n, j=m;
  while (ans.size()<dp[n][m]) {
    if (a[i-1]==b[j-1]) ans.push_back(a[i-1]), i--, j--;
    else if (dp[i-1][j]>=dp[i][j-1]) i--;
    else j--;
  }
  // for (auto v : dp) {
  //   cout << v << '\n';
  // }
  cout << ans.size() << '\n';
  for (ll i=ans.size()-1; i>=0; --i) {
    cout << ans[i];
    if (i>0) cout << " ";
  }
  cout << '\n';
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
