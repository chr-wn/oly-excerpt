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

#define FOR(i,a,b) for (int i = (a); i < (b); ++i)
#define F0R(i,a) FOR(i,0,a)
#define ROF(i,a,b) for (int i = (b)-1; i >= (a); --i)
#define R0F(i,a) ROF(i,0,a)
#define rep(a) F0R(_,a)
#define each(a,x) for (auto& a: x)

template<typename T> using P=pair<T,T>;
template<class T> using V=vector<T>;
#define f first
#define s second

const int MAX_N = 1e5 + 5;
const ll MOD = 1e9+7;
const int dx[4] = {1, 0, -1, 0}, dy[4] = {0, 1, 0, -1};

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
  ll n; cin >> n;
  V<ll> v(n);
  each(i,v) cin >> i;
  if (n<=3) {
    cout << v[0] << '\n';
    return;
  }
  V<ll> dp(n,1e18);
  dp[0]=v[0];
  dp[1]=v[0]+v[1];
  F0R(i,n) {
    if (dp[i]==1e18) continue;
    ll c=dp[i];
    if (i+2<n) chmin(dp[i+2],c+v[i+2]);
    if (i+3<n) chmin(dp[i+3],c+v[i+2]+v[i+3]);
    if (i+3<n) chmin(dp[i+3],c+v[i+3]);
    if (i+4<n) chmin(dp[i+4],c+v[i+3]+v[i+4]);
  }
  cout << min({dp[n-3],dp[n-2],dp[n-1]}) << '\n';
}

signed main() {
  setio();
  ll tc = 1;
  cin >> tc;
  while (tc--) {
    // cout << "tc 1:\n";
    solve();
  }
}
