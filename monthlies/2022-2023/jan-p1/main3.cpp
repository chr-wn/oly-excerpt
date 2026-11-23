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

ll exp(ll n, ll b) {
  ll ret=1;
  for (; b; n=n*n%MOD, b>>=1) if (b&1) ret=ret*n%MOD;
  return ret;
}

void solve() {
  V<ll> fac(MAX_N),inv(MAX_N);
  fac[0]=1;
  FOR(i,1,MAX_N) fac[i]=fac[i-1]*i%MOD;
  inv[MAX_N-1]=exp(fac[MAX_N-1],MOD-2);
  R0F(i,MAX_N-1) inv[i]=inv[i+1]*(i+1)%MOD;
  const auto choose = [&](ll a, ll b) {
    return fac[a]*inv[b]%MOD*inv[a-b]%MOD;
  };
  ll n; cin >> n;
  V<ll> b(n);
  each(i,b) cin >> i, i/=2;
  ll ans=1;
  F0R(i,n-1) {
    if (b[i]<b[i+1]) {
      ans=ans*choose(b[i+1]-1,b[i]-1)%MOD;
    }
    else {
      ans=ans*choose(b[i],b[i+1])%MOD;
    }
  }
  cout << ans << '\n';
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
