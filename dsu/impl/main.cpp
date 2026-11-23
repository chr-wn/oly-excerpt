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

#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
template <class T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, 
tree_order_statistics_node_update>;

const ll MAX_N = 1e5 + 5;
const ll MOD = 1e9+7;
const ll dx[4] = {1, 0, -1, 0}, dy[4] = {0, 1, 0, -1};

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

struct DSU {
  ll n; vector<ll> v; vector<ll> h;
  ll mx, cnt;
  void init(ll nn) {
    n=nn;
    v=vector<ll>(n);
    h=vector<ll>(n,1);
    mx=1, cnt=n;
    for (ll i=0; i<n; ++i) v[i]=i;
  }
  ll find(ll u) {
    if (u==v[u]) return u;
    return find(v[u]);
  }
  bool sameSet(ll a, ll b) {
    return find(a)==find(b);
  }
  void unite(ll a, ll b) {
    if (sameSet(a,b)) return;
    --cnt;
    a=find(a), b=find(b);
    if (h[a]<h[b]) {
      v[a]=b;
      h[b]+=h[a];
    }
    else {
      v[b]=a;
      h[a]+=h[b];
    }
    chmax(mx,max(h[a],h[b]));
  }
};

void solve() {
  ll n,m; cin >> n >> m;
  DSU dsu;
  dsu.init(n);
  while (m--) {
    ll a,b; cin >> a >> b;
    --a, --b;
    dsu.unite(a,b);
    cout << dsu.cnt << ' ' << dsu.mx << '\n';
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
