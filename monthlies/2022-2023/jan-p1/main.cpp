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
  int prev=-1;
  V<int> v;
  F0R(i,n) {
    int x; cin >> x;
    if (x!=prev) {
      v.push_back(x);
      prev=x;
    }
  }
  cout << v << '\n';
  int ans=1;
  F0R(i,n) {
    if (i>0 && i+1<n) {
      // 486 and 484 case
      if (v[i]>v[i-1] && v[i]>v[i+1]) {
        int a=min(v[i-1],v[i+1]);
        int b=max(v[i-1],v[i+1]);
        ans *= pow(a,(b-a)/2);
        ans *= pow((a+(b-a)/2),(v[i]-b)/2);
      }
      // 468 and 848 case
      else {
        if (v[i]>v[i-1]) {

        }
        else if (v[i]>v[i+1]) {

        }
      }
    }
    // 48 and 84 case
    if (i==0) {
      if (v[i]>v[i+1]) {

      }
    }
    else {
      if (v[i]>v[i-1]) {

      }
    }
  }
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
