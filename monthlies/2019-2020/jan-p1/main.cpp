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
  int N,M,C; cin >> N >> M >> C;
  V<int> m(N); 
  int tot=0;
  each(i,m) cin >> i, tot+=i;
  V<V<int>> adj(N);
  F0R(i,M) {
    int a,b; cin >> a >> b;
    adj[--a].push_back(--b);
  }
  int max_len=sqrt(tot)+5;
  V<V<int>> dp(N,V<int>(max_len,-1e9));
  dp[0][0]=0;
  F0R(i,max_len-1) F0R(u,N) {
    if (dp[u][i]==-1e9) continue;
    each(v,adj[u]) {
      chmax(dp[v][i+1],dp[u][i]+m[v]);
    }
  }
  int ans=0;
  F0R(i,max_len) chmax(ans,dp[0][i]-C*i*i);
  cout << ans << '\n';
}

signed main() {
  setio("time");
  int tc = 1;
  // cin >> tc;
  while (tc--) {
    // cout << "tc 1:\n";
    solve();
  }
}
