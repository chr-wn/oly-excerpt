#include<bits/stdc++.h>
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

// #include <ext/pb_ds/assoc_container.hpp>
// #include <ext/pb_ds/tree_policy.hpp>
// using namespace __gnu_pbds;
// template <class T>
// using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, 
// tree_order_statistics_node_update>;

const int MAX_N = 1e5 + 5;
const ll MOD = 1e9+7;
const int dx[4] = {1, 0, -1, 0}, dy[4] = {0, 1, 0, -1};

void setio(string s="") {
  ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  if (size(s)) {
    freopen((s+".in").c_str(),"r",stdin);
    freopen((s+".out").c_str(),"w",stdout);
  }
}

#ifdef LOCAL
  #include "debug.h"
#endif

template<typename T> struct SegTree {
  T DEF; vector<T> v; int len;
  SegTree(int n, T def = T()) : DEF(def), len(n), v(n*2, def) {}
  T oper(T a, T b) { 
    return min(a,b);
  }
  void edit(int ind, const T &val) {
    for (v[ind+=len]=val; ind>1; ind/=2)
      v[ind/2] = oper(v[ind],v[ind^1]);
  }
  T query(int l, int r) {
    T resl=DEF, resr=DEF;
    for (l+=len, r+=len; l<r; l/=2, r/=2) {
      if (l&1) resl = oper(resl,v[l++]);
      if (r&1) resr = oper(v[--r],resr);
    }
    return oper(resl,resr);
  }
  T get(int ind) {
    return v[ind+len];
  }
  void add(int ind, T val) { edit(ind, get(ind)+val); }
};

void solve() {
  int n,q; cin >> n >> q;
  vector<int> e(n-1);
  for (int &i : e) cin >> i, --i;
  vector<vector<int>> adj(n);
  for (int i=1; i<n; ++i) {
    adj[e[i-1]].push_back(i);
  }
  vector<int> id,depth(n);
  vector<int> in_id(n);
  int curr_depth=1;
  function<void(int,int)> dfs = [&](int u, int p) {
    in_id[u]=id.size();
    id.push_back(u);
    depth[u]=curr_depth;
    for (int &v : adj[u]) {
      if (u==p) continue;
      curr_depth++;
      dfs(v,u);
      curr_depth--;
      id.push_back(u);
    }
  };
  dfs(0,-1);
  SegTree<pair<int,int>> seg(id.size(),{1e9,1e9});
  for (int i=0; i<id.size(); ++i) {
    seg.edit(i,{depth[id[i]],id[i]});
  }
  while (q--) {
    int a,b; cin >> a >> b; --a, --b;
    int l=in_id[a], r=in_id[b];
    if (r<l) swap(l,r);
    cout << seg.query(l,r+1).s+1 << '\n';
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
