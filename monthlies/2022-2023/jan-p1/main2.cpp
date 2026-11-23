#include <bits/stdc++.h>
#include <cmath>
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

int mexp(ll a, int n) {
  int ret=1;
  while (n) {
    if (n&1) ret=ret*a%MOD;
    a=a*a%MOD;
    n>>=1;
  }
  return ret;
}

void solve() {
  int n; cin >> n;
  V<int> v(n);
  each(i,v) cin >> i;
  v.push_back(0);
  stack<int> s;
  s.push(0);
  int ans=1;
  F0R(i,v.size()) {
    V<int> t;
    while (s.top()>v[i]) {
      t.push_back(s.top());
      s.pop();
    }
    if (t.size()==0) {
      if (s.top()<v[i]) {
        s.push(v[i]);
      }
    }
    else {
      int high=t[0];
      int under=v[i];
      int middle=v[i];
      FOR(j,1,t.size()) chmax(middle,t[j]);
      int add=(high-middle)/2;
      int border=(middle-under)/2;
      ans = ans*mexp(under+border,add)%MOD;
    }
  }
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
