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
  ll A,B; cin >> A >> B;
  string a=to_string(A);
  string b=to_string(B);
  while (a.size()<b.size()) a="0"+a;
  V<V<V<V<V<ll>>>>> dp(b.size()+1, V<V<V<V<ll>>>>(2, V<V<V<ll>>>(11,V<V<ll>>(2,V<ll>(2)))));
  dp[0][0][10][false][false]=1;
  F0R(i,b.size()) F0R(started,2) F0R(d,11) F0R(under,2) F0R(over,2) F0R(nd,10) {
    ll ta=a[i]-'0', tb=b[i]-'0';
    if (!under && nd>tb) break;
    if (!over && nd<ta) continue;
    if (started && nd==d) continue;
    ll nunder=under|(nd<tb);
    ll nover=over|(nd>ta);
    ll nstarted=started|(nd>0);
    dp[i+1][nstarted][nd][nunder][nover]+=dp[i][started][d][under][over];
  }
  ll ans=0;
  F0R(d,11) F0R(started,2) F0R(under,2) F0R(over,2) ans+=dp[b.size()][started][d][under][over];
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
