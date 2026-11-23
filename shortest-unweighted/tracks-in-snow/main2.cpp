#include <bits/stdc++.h>
#include <utility>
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
  int n,m; cin >> n >> m;
  vector<vector<int>> v(n,vector<int>(m));
  for (auto &i : v) {
    for (auto &j : i) {
      char c; cin >> c;
      j=(c=='F');
    }
  }
  cout << v << '\n';
  queue<pair<int,pair<int,int>>> q;
  q.push({0,{0,0}});
  int ans=0;
  while (!q.empty()) {
    auto [w,p]=q.front(); q.pop();
    int r=p.f, c=p.s;
    chmax(ans,w);
    auto ad = [&](int dr, int dc, int w) {
      if (r+dr>=n || c+dc>=m) return;
      int nw=w;
      nw += v[r][c]^v[r+dr][c];
      nw += v[r][c]^v[r][c+dc];
      q.push({nw,{r+dr,c+dc}});
    };
    ad(1,0,w);
    ad(0,1,w);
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
