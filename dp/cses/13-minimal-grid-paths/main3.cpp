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
  vector<vector<char>> v(n, vector<char>(n));
  for (int i=0; i<n; ++i) {
    for (int j=0; j<n; ++j) {
      cin >> v[i][j];
    }
  }
  vector<vector<bool>> vis(n, vector<bool>(n));
  vector<pair<int,int>> end;
  end.push_back({0,0});
  string ans; ans += v[0][0];
  vis[0][0]=true;
  for (int len=1; len<=2*n-2; ++len) {
    vector<pair<int,int>> nend;
    for (auto &[r,c] : end) {
      if (r+1<n && !vis[r+1][c]) nend.push_back({r+1,c}), vis[r+1][c]=true;
      if (c+1<n && !vis[r][c+1]) nend.push_back({r,c+1}), vis[r][c+1]=true;
    }
    char best='Z'+1;
    for (auto &[r,c] : nend) {
      chmin(best,v[r][c]);
    }
    end.clear();
    for (auto &[r,c] : nend) {
      if (v[r][c]==best) end.push_back({r,c});
    }
    ans += best;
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
