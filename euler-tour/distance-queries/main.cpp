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

const int MAX_N = 1e5 + 5;
const ll MOD = 1e9+7;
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
  int n,q; cin >> n >> q;
  vector<vector<int>> adj(n);
  for (int i=0; i<n-1; ++i) {
    int a,b; cin >> a >> b; --a, --b;
    adj[a].push_back(b);
    adj[b].push_back(a);
  }
  vector<int> depth(n), parent(n,-1), euler, pos(n);
  function<void(int)> dfs = [&](int x) {
    pos[x]=euler.size();
    euler.push_back(x);
    for (int &y : adj[x]) {
      if (y!=parent[x]) {
        parent[y]=x;
        depth[y]=depth[x]+1;
        dfs(y);
        euler.push_back(x);
      }
    }
  };
  dfs(0);
  int nn=euler.size();
  vector<vector<int>> table(floor(log2(nn))+1);
  for (int j=0; j<nn; ++j) {
    table[0].push_back(euler[j]);
  }
  auto nmin = [&](int x, int y) { 
    if (depth[x]==depth[y]) return min(x,y);
    return depth[x]<depth[y] ? x : y;
  };
  for (int i=1; 1<<i<=nn; ++i) {
    int len=1<<i;
    for (int j=0; j+len-1<nn; ++j) {
			table[i].push_back(nmin(table[i-1][j],table[i-1][j+(1<<(i-1))]));
    }
  }
  while (q--) {
    int a,b; cin >> a >> b; --a, --b;
    int l=pos[a],r=pos[b];
    if (r<l) swap(l,r);
		int w=floor(log2(r-l+1));
    int lca=nmin(table[w][l],table[w][r-(1<<w)+1]);
    cout << depth[a]+depth[b]-2*depth[lca] << '\n';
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
