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

const ll MAX_N = 1e5 + 5;
const ll MOD = 1e9+7;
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
  string s; cin >> s;
  ll N=s.size();
  vector<ll> v(N);
  string gene="ACTG?";
  for (ll i=0; i<N; ++i) {
    v[i]=gene.find(s[i]);
  }
  vector<vector<vector<vector<ll>>>> dp(N,vector<vector<vector<ll>>>(4,vector<vector<ll>>(4,vector<ll>(4))));
  for (ll n=0; n<4; ++n) {
    for (ll p=0; p<4; ++p) {
      if (v[0]<4 && p!=v[0]) continue;
      dp[0][n][p][p]=1;
    }
  }
  for (ll i=1; i<N; ++i) {
    for (ll p=0; p<4; ++p) {
      if (v[i]<4 && p!=v[i]) continue;
      for (ll n=0; n<4; ++n) {
        for (ll l=0; l<4; ++l) {
          for (ll m=0; m<4; ++m) {
            if (m!=p) {
              dp[i][n][l][p]+=dp[i-1][n][l][m];
              dp[i][n][l][p]%=MOD;
            }
          }
        }
      }
    }
    for (ll p=0; p<4; ++p) {
      if (v[i]<4 && p!=v[i]) continue;
      for (ll l=0; l<4; ++l) {
        for (ll m=0; m<4; ++m) {
          dp[i][l][p][p]+=dp[i-1][m][l][m];
          dp[i][l][p][p]%=MOD;
        }
      }
    }
  }
  ll ans=0;
  for (ll p=0; p<4; ++p) {
    for (ll l=0; l<4; ++l) {
      ans += dp[N-1][p][l][p];
      ans %= MOD;
    }
  }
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
