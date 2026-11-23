#include <bits/stdc++.h>
#include <numeric>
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
  vector<ll> v(n);
  for (ll &i : v) cin >> i;
  vector<ll> dp(m+2,1);
  ll ans=1;
  for (ll i=0; i<n; ++i) {
    if (v[i]>0) {
      // if ((ans*dp[v[i]])==0) {
      //    cout << i << '\n';
      //    cout << v[i-1] << ' ' << v[i] << ' ' << v[i+1];
      //    cout << dp << '\n';
      //     cout << dp[v[i]] << '\n';
      //     cout << ans << '\n';
      //     return;
      // }
      ans *= dp[v[i]];
      fill(dp.begin(),dp.end(),0);
      dp[v[i]]=1;
    }
    if (i+1<n) {
      vector<ll> ndp(m+2);
      for (ll j=1; j<=m; ++j) {
        ndp[j-1]+=dp[j];
        ndp[j]+=dp[j];
        ndp[j+1]+=dp[j];
      }
      dp=ndp;
    }
    for (auto &i : dp) i%=MOD;
    ans %= MOD;
  }
  ll cum=0;
  for (ll i=1; i<=m; ++i) cum+=dp[i];
  cum%=MOD;
  ans *= cum;
  cout << ans%MOD << '\n';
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
