#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ld = long double;

#define f first
#define s second
#define mod(a, b) (((a)%(b)+(b))%(b))
#define chmax(x, y) if (y.size()>x.size()) x=y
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
  int n,m; cin >> n >> m;
  vector<int> a(n), b(m);
  for (int &i : a) cin >> i;
  for (int &i : b) cin >> i;
  vector<vector<string>> dp(n+1, vector<string>(m+1,""));
  dp[0][0]="";
  for (int i=0; i<=n; ++i) {
    for (int j=0; j<=m; ++j) {
      if (i+1<=n && j+1<=m){
        chmax(dp[i+1][j],dp[i][j]);
        chmax(dp[i][j+1],dp[i][j]);
        chmax(dp[i+1][j+1],dp[i][j]);
        if (a[i]==b[j]) {
          string ns=dp[i][j]+string(1,'0'+a[i]);
          chmax(dp[i+1][j+1],ns);
        }
      } 
    }
  }
  string ans="";
  // for (auto &v : dp) {
  //   cout << v << '\n';
  // }
  for (int i=0; i<=n; ++i) {
    for (int j=0; j<=m; ++j) {
      chmax(ans,dp[i][j]);
    }
  }
  cout << ans.size() << '\n';
  for (int i=0; i<ans.size(); ++i) {
    cout << ans[i] << " ";
  }
  cout << '\n';
  // cout << ans.back() << '\n';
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
