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

ll n,q; 
vector<ll> x;
vector<ll> seg;

ll init(ll u, ll l, ll r) {
  if (l==r) return seg[u]=x[l];
  ll m=(l+r)/2;
  return seg[u]=min(init(2*u+1, l, m), init(2*u+2, m+1, r));
}

ll query(ll u, ll l, ll r, ll x, ll y) {
  if (x<=l && r<=y) return seg[u];
  ll m=(l+r)/2;
  ll ans=1e9;
  if (m>=x) {
    chmin(ans, query(2*u+1, l, m, x, y));
  }
  if (m+1<=y) {
    chmin(ans, query(2*u+2, m+1, r, x, y));
  }
  return ans;
}

void upd(ll u, ll l, ll r, ll a, ll b) {
  if (a<l || r<a) return;
  if (l==r) {
    seg[u]=b;
    return;
  }
  ll m=(l+r)/2;
  upd(2*u+1, l, m, a, b);
  upd(2*u+2, m+1, r, a, b);
  seg[u]=min(seg[2*u+1], seg[2*u+2]);
}

void solve() {
  cin >> n >> q;
  x.resize(n);
  seg.resize(5*n);
  for (ll &i : x) cin >> i;
  init(0,0,n-1);
  // upd(0,0,n-1,3,4);
  // cout << query(0,0,n-1,3,5);

  while (q--) {
    ll t,a,b; cin >> t >> a >> b;
    if (t==2) cout << query(0,0,n-1,--a,--b) << '\n';
    else upd(0,0,n-1,--a,b);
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
