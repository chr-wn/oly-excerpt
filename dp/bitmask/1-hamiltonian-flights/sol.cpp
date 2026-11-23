#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll MOD=1e9+7;

#ifdef LOCAL
  #include "debug.h"
#endif

signed main() {
  ll n,m; cin >> n >> m;
  vector<vector<ll>> adj(n);
  for (ll i=0; i<m; ++i) {
    ll a,b; cin >> a >> b;
    adj[--a].push_back(--b);
  }
  vector<vector<ll>> dp(1<<n,vector<ll>(n));
  dp[1<<0][0]=1;
  for (ll mask=0; mask<(1<<n); ++mask) { // for all sets of nodes
    for (ll u=0; u<n; ++u) { // for all nodes u in mask and that have paths
      if (!(mask&(1<<u)) || !dp[mask][u]) continue; 
      for (ll &v : adj[u]) { // for all neighbors u can reach not in mask
        if (!(mask&(1<<v))) {
          ll nmask=mask|(1<<v); // add v to new mask
          dp[nmask][v]+=dp[mask][u], dp[nmask][v]%=MOD;
        }
      }
    }
  }
  cout << dp[(1<<n)-1][n-1] << '\n';
}
