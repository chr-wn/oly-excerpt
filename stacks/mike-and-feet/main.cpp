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
  int n; cin >> n;
  V<int> v(n);
  each(i,v) cin >> i;
  V<int> l(n), r(n);
  {
    stack<int> s;
    F0R(i,n) {
      while (!s.empty() && v[i]<=v[s.top()]) s.pop();
      l[i]=(s.empty() ? -1 : s.top());
      s.emplace(i);
    }
  }
  {
    stack<int> s;
    R0F(i,n) {
      while (!s.empty() && v[i]<=v[s.top()]) s.pop();
      r[i]=(s.empty() ? n : s.top());
      s.emplace(i);
    }
  }
  V<int> pref(n+1);
  F0R(i,n) {
    int len=(r[i]-1)-(l[i]+1)+1;
    chmax(pref[len],v[i]);
  }
  V<int> ans(n+1);
  int mx=0;
  R0F(i,n+1) {
    chmax(mx,pref[i]);
    ans[i]=mx;
  }
  FOR(i,1,n+1) cout << ans[i] << ' ';
  cout << '\n';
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
