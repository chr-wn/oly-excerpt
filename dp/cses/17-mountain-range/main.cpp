#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ld = long double;

#define f first
#define s second
#define mod(a, b) (((a)%(b)+(b))%(b))
#define chmax(x, y) x = max(x, y)
#define chmin(x, y) x = min(x, y)

#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
template <class T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, 
tree_order_statistics_node_update>;

const int MAX_N = 1e5 + 5;
const ll MOD = 1e9 + 7;
const ll BIG = 1e18;
const ld EPS = 1e-9;
const int dx[4] = {1, 0, -1, 0}, dy[4] = {0, 1, 0, -1};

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

void solve() {
  int n; cin >> n;
  vector<pair<int,int>> v(n);
  for (int i=0; i<n; ++i) {
    cin >> v[i].f; v[i].s=i;
  }
  sort(v.rbegin(), v.rend());
  set<pair<int,int>> s;
  int l=0, r=0;
  vector<vector<int>> adj(n);
  while (r<n) {
    while (l<r && v[l].f!=v[r].f) s.insert({v[l].s,v[l].f}),++l;
    int i=v[r].s;
    auto upper = s.upper_bound(make_pair(i,-1));
    pair<int,int> p1={-1,INT_MAX}, p2={-1,INT_MAX};
    if (upper!=s.end()) p2=*upper;
    if (upper!=s.begin()) p1=*(--upper);
    if (p1.s>p2.s) swap(p1,p2);
    int parent=p1.f;
    if (parent>-1) adj[parent].push_back(v[r].s);
    ++r;
  }
  vector<bool> vis(n);
  function<int(int)> dfs = [&](int u) {
    int mx=0;
    vis[u]=true;
    for (auto &k : adj[u]) chmax(mx,dfs(k));
    return 1+mx;
  };
  int ans=0;
  for (int i=0; i<n; ++i) {
    if (!vis[v[i].s]) chmax(ans,dfs(v[i].s));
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
