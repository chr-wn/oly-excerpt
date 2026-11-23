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
  int n,m; cin >> n >> m;
  vector<vector<int>> adj(n);
  vector<vector<int>> linked(n,vector<int>(n));
  for (int i=0; i<m; ++i) {
    int a,b; cin >> a >> b;
    adj[--a].push_back(--b);
    adj[b].push_back(a);
    linked[a][b]=true;
    linked[b][a]=true;
  }
  vector<int> dp(1<<n, INT_MAX);
  for (int mask=0; mask<(1<<n); ++mask) {
    bool ok=true;
    for (int i=0; i<n; ++i) {
      if (!(mask&(1<<i))) continue;
      for (int j=0; j<n; ++j) {
        if (i==j || !(mask&(1<<j))) continue;
        if (!linked[i][j]) ok=false;
      }
    }
    if (ok) dp[mask]=1;
  }
  for (int S=0; S<(1<<n); ++S) {
    for (int T=S; T>0; T=(T-1)&S) {
      int SnotT=S^T;
      if (dp[T]<INT_MAX && dp[SnotT]<INT_MAX) chmin(dp[S],dp[SnotT]+dp[T]);
    }
  }
  // cout << dp << '\n';
  cout << dp[(1<<n)-1] << '\n';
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
