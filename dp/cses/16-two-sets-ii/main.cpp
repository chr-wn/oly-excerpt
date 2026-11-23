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
  ll t=(n*(n+1))/2;
  if (t%2!=0) {
    cout << "0\n";
    return;
  }
  t /= 2;
  vector<ll> dp(t+1);
  dp[0]=1;
  for (ll x=1; x<=n; ++x) {
    for (ll i=dp.size()-1; i>=0; --i) {
      dp[i]%=MOD;
      if (i+x<dp.size() && dp[i]>0) dp[i+x]+=dp[i], dp[i+x]%=MOD;
    }
  }
  dp[t]%=MOD;
  if (dp[t]%2!=0) dp[t]+=MOD;
  cout << dp[t]/2 << '\n';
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
