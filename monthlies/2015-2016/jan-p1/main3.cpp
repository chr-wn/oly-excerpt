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
  ll n; cin >> n;
  V<ll> x(n);
  each(i,x) cin >> i;
  sort(all(x));
  V<V<ll>> dp(2,V<ll>(n,1e18));
  F0R(it,2) {
    dp[it][0]=-1;
    int j=0;
    FOR(i,1,n) {
      while (j+1<i && dp[it][j+1]+1<abs(x[i]-x[j+1])) ++j;
      dp[it][i]=min(abs(x[i]-x[j]),dp[it][j+1]+1);
    }
    reverse(all(x));
  }
  reverse(all(dp[1]));
  V<ll> pref=dp[0], suff=dp[1];
  // cout << pref << '\n';
  // cout << suff << '\n';
  ld ans=1e18;
  // F0R(i,n) chmin(ans,(ld)max(pref[i],suff[i]));
  int l=0, r=n-1;
  while (l<r) {
    ld need=max(pref[l],suff[r])+1;
    ld dist=abs(x[r]-x[l])/2.0;
    chmin(ans,max(need,dist));
    if (pref[l+1]<suff[r-1]) l++;
    else r--;
  }
  cout << fixed << setprecision(1) << ans << '\n';
}

signed main() {
  // setio("angry");
  ll tc = 1;
  // cin >> tc;
  while (tc--) {
    // cout << "tc 1:\n";
    solve();
  }
}
