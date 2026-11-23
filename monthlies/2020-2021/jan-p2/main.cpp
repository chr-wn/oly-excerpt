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
  int n, k; cin >> n >> k;
  vector<int> b(n);
  for (auto &i : b) cin >> i, --i;
  vector<vector<int>> s(k,vector<int>(k));
  for (auto &v : s) {
    string ss; cin >> ss;
    for (int i=0; i<k; ++i) v[i]=ss[i]-'0';
  }
  // cout << s << '\n';
  vector<vector<int>> f(n);
  vector<int> before(k,-1), after(k,1e9);
  for (int i=0; i<n; ++i) {
    for (int bb=0; bb<k; ++bb) {
      if (!s[b[i]][bb]) continue;
      if (before[bb]>-1) f[i].push_back(before[bb]);
    }
    before[b[i]]=i;
  }
  for (int i=n-1; i>=0; --i) {
    for (int bb=0; bb<k; ++bb) {
      if (!s[b[i]][bb]) continue;
      if (after[bb]<1e9) f[i].push_back(after[bb]);
    }
    after[b[i]]=i;
  }
  for (int i=0; i<n; ++i) {
    sort(rall(f[i]));
  }
  // cout << f << '\n';
  priority_queue<int> pq;
  pq.emplace(0);
  vector<int> dist(n,1e9);
  dist[0]=0;
  vector<bool> vis(n);
  while (!pq.empty()) {
    int u=pq.top(); pq.pop();
    // assert(dist[u]<1e9);
    // if (u==n-1) break;
    if (vis[u]) continue;
    vis[u]=true;
    for (int &v : f[u]) {
      pq.emplace(v);
      // assert(vis[v] || dist[v]>=dist[u]+abs(u-v));
      dist[v]=dist[u]+abs(u-v);
    }
  }
  cout << (dist[n-1]==1e9 ? -1 : dist[n-1]) << endl;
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
