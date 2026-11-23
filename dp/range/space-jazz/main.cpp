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
  if (s.size()) {
    freopen((s+".in").c_str(),"r",stdin);
    freopen((s+".out").c_str(),"w",stdout);
  }
}

#ifdef LOCAL
  #include "debug.h"
#endif

void solve() {
  string in; cin >> in;
  ll n=in.size();
  vector<int> v;
  for (char &c : in) v.push_back(c-'a');
  vector<vector<ll>> dp(n,vector<ll>(n,1e18));
  for (ll d=0; d<n; ++d) {
    for (ll l=0; l+d<n; ++l) {
      ll r=l+d;
      if (l==r) {
        dp[l][r]=1;
        continue;
      }
      stack<ll> s;
      for (ll i=l; i<=r; ++i) {
        if (!s.empty() && v[i]==s.top()) s.pop();
        else s.push(v[i]);
      }
      if (s.empty()) dp[l][r]=0;
      else {
        for (ll i=l; i+1<=r; ++i) {
          chmin(dp[l][r],dp[l][i]+dp[i+1][r]);
        }
      }
    }
  }
  cout << dp[0][n-1] << '\n';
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
