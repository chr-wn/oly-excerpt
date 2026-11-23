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

ll n;
vector<ll> s;
vector<ll> x;

void calc(ll i) {
  s[i]=s[2*i]+s[2*i+1];
}

void build(ll i, ll l, ll r) {
  if (l==r) {
    s[i]=x[l];
    return;
  }
  ll m=(l+r)/2;
  build(2*i,l,m);
  build(2*i+1,m+1,r);
  calc(i);
}

void edit(ll i, ll l, ll r, ll x, ll y) {
  if (l==r) {
    s[i]=y;
    return;
  }
  ll m=(l+r)/2;
  if (l<=x && x<=m) edit(2*i,l,m,x,y);
  if (m<x && x<=r) edit(2*i+1,m+1,r,x,y);
  calc(i);
}

ll query(ll i, ll l, ll r, ll x, ll y) {
  if (x<=l && r<=y) return s[i];
  ll m=(l+r)/2;
  ll sum=0;
  if (x<=m) sum+=query(2*i,l,m,x,y);
  if (m<y) sum+=query(2*i+1,m+1,r,x,y);
  return sum;
}

void solve() {
  ll q; cin >> n >> q;
  x.resize(n);
  for (ll &i : x) cin >> i;
  s.resize(6*n);
  build(1,0,n-1);
  // cout << s << '\n';
  while (q--) {
    ll i,a,b; cin >>i >> a >> b;
    --a,--b;
    if (i==1) edit(1,0,n-1,a,b+1);
    else cout << query(1,0,n-1,a,b) << '\n';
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
