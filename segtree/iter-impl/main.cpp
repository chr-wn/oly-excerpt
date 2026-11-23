#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define chmin(x, y) x = min(x, y)

void setio(string s="") {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  if (size(s)) {
    freopen((s+".in").c_str(),"r",stdin);
    freopen((s+".out").c_str(),"w",stdout);
  }
}

#ifdef LOCAL
  #include "debug.h"
#endif

template<typename T> struct Segtree {
  T DEF; vector<T> v; ll len;
  Segtree(ll n, T def=T()) : DEF(def), len(n), v(n*2,def) {}
  T oper(T a, T b) { return (a+b); }
  void edit(int ind, const T &val) {
    for (v[ind+=len]=val; ind>1; ind/=2) {
      v[ind/2] = oper(v[ind],v[ind^1]);
    }
  }
  // T query(ll l, ll r) {
  //   T res=DEF;
  //   for (l+=len, r+=len; l<r; l/=2, r/=2) {
  //     if (l&1) res=oper(v[l++],res);
  //     if (r&1) res=oper(v[--r],res);
  //   }
  //   return res;
  // }
  T query(ll l, ll r) {
    T resl=DEF, resr=DEF;
    for (l+=len, r+=len; l<r; l/=2, r/=2) {
      if (l&1) resl=oper(resl,v[l++]);
      if (r&1) resr=oper(v[--r],resr);
    }
    return oper(resl,resr);
  }
};

void solve() {
  ll n, q; cin >> n >> q;
  vector<ll> x(n);
  for (ll &i : x) cin >> i;
  Segtree<ll> st(n);
  for (ll i=0; i<n; ++i) {
    st.edit(i,x[i]);
  }
  // cout << st.v << '\n';
  while (q--) {
    ll i,a,b; cin >>i >> a >> b;
    --a;
    if (i==1) st.edit(a,b);
    else cout << st.query(a,b) << '\n';
  }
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
