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
  int t,n,k; cin >> t >> n >> k;
  V<int> x(n), y(n);
  F0R(i,n) cin >> x[i] >> y[i];
  x.push_back(2e9+5);
  y.push_back(-1);
  int l=0, r=0;
  int ans=0;
  V<V<int>> dp(n+2,V<int>(4));
  F0R(i,n) {
    if (x[i+1]-x[i]>k) {
      r=i;
      if (t==1) {
        if ((r-l+1)%2==1) {
          int mn=1e9;
          FOR(j,l,r+1) {
            if (j%2==0) chmin(mn,y[j]);
            else {
              if (x[j+1]-x[j-1]<=k) chmin(mn,y[j]);
            }
          }
          ans += mn;
        }
      }
      else {
        dp[l][0]=y[l];
        dp[l][1]=0;
        dp[l][2]=0;
        dp[l][3]=0;
        FOR(j,l+1,r+1) {
          chmax(dp[j][0],dp[j-1][2]+y[j]); // skip
          chmax(dp[j][1],max(dp[j-1][0],dp[j-1][2])); // start
          chmax(dp[j][2],dp[j-1][1]); // end
          if (j-2>=l && x[j]-x[j-2]<=k) chmax(dp[j][2],dp[j-1][3]); // also end
          chmax(dp[j][3],dp[j-1][1]+y[j]); // middle
        }
        ans += max(dp[r][0],dp[r][2]);
      }
      l=i+1;
    }
  }
  cout << x << '\n';
  cout << y << '\n';
  each(i,dp) cout << i << '\n';
  cout << ans << '\n';
}

signed main() {
  setio();
  int tc = 1;
  // cin >> tc;
  while (tc--) {
    // cout << "tc 1:\n";
    solve();
  }
}
