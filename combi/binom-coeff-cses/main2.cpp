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

#define FOR(i,a,b) for (ll i = (a); i < (b); ++i)
#define F0R(i,a) FOR(i,0,a)
#define ROF(i,a,b) for (ll i = (b)-1; i >= (a); --i)
#define R0F(i,a) ROF(i,0,a)
#define rep(a) F0R(_,a)
#define each(a,x) for (auto& a: x)

template<typename T> using P=pair<T,T>;
template<class T> using V=vector<T>;
#define f first
#define s second

const ll MAX_N = 1e6+5;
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

V<ll> fact(MAX_N);
V<ll> inv(MAX_N);

ll exp(ll n, ll b) {
  ll ret=1;
  while (b) {
    if (b&1) ret=ret*n%MOD;
    n=n*n%MOD;
    b>>=1;
  }
  return ret;
}

void solve() {
  ll n,k; cin >> n >> k;
  ll ans=1;
  ans *= fact[n]*inv[k]%MOD;
  ans %= MOD;
  assert(n-k>=0);
  ans *= inv[n-k];
  cout << ans%MOD << '\n';
}

signed main() {
  setio();
  ll tc = 1; cin >> tc;
  fact[0]=1;
  FOR(i,1,MAX_N) fact[i]=fact[i-1]*i%MOD;
  inv[MAX_N-1]=exp(fact[MAX_N-1],MOD-2);
  R0F(i,MAX_N-1) inv[i]=inv[i+1]*(i+1)%MOD;
  while (tc--) {
    // cout << "tc 1:\n";
    solve();
  }
}
