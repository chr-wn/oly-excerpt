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

template<typename T> struct SegTree {
  T DEF; vector<T> v; ll len;
  SegTree(ll n, T def = T()) : DEF(def), len(n), v(n*2, def) {}
  T oper(T a, T b) { 
    return a+b;
  }
  void edit(ll ind, const T &val) {
    for (v[ind+=len]=val; ind>1; ind/=2)
      v[ind/2] = oper(v[ind],v[ind^1]);
  }
  T query(ll l, ll r) {
    T resl=DEF, resr=DEF;
    for (l+=len, r+=len; l<r; l/=2, r/=2) {
      if (l&1) resl = oper(resl,v[l++]);
      if (r&1) resr = oper(v[--r],resr);
    }
    return oper(resl,resr);
  }
  T get(ll ind) {
    return v[ind+len];
  }
  void add(ll ind, T val) { edit(ind, get(ind)+val); }
};

void solve() {
  ll n,q; cin >> n >> q;
  vector<ll> v(n);
  for (ll &i : v) cin >> i;
  vector<vector<ll>> adj(n);
  for (ll i=0; i<n-1; ++i) {
    ll a,b; cin >> a >> b;
    adj[--a].push_back(--b);
    adj[b].push_back(a);
  }
  vector<ll> sz(n,1), in(n);
  SegTree<ll> x(n);
  ll ind=0;
  function<void(ll,ll)> dfs = [&](ll u, ll p) {
    ll curr_ind=ind;
    in[u]=curr_ind;
    x.edit(curr_ind,v[u]);
    for (ll &w : adj[u]) {
      if (w!=p) {
        ll n_ind=++ind;
        dfs(w,u);
        sz[u]+=sz[w];
      }
    }
  };
  dfs(0,-1);
  while (q--) {
    ll t,s; cin >> t >> s; --s;
    if (t==1) {
      ll y; cin >> y;
      x.edit(in[s],y);
    }
    else {
      cout << x.query(in[s],in[s]+sz[s]) << '\n';
    }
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
