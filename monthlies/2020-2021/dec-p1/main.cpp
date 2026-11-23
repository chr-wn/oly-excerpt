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
  int n,d; cin >> n >> d;
  vector<vector<int>> iswall(n,vector<int>(n));
  vector<vector<int>> vis(n,vector<int>(n));
  vector<vector<int>> reachable(n,vector<int>(n));
  queue<pair<pair<int,int>,int>> q;
  for (int i=0; i<n; ++i) {
    for (int j=0; j<n; ++j) {
      char c; cin >> c;
      if (c=='#') iswall[i][j]=true;
      else if (c=='S') {
        q.push({{i,j},0});
      }
    }
  }
  // cout << iswall << '\n';
  while (!q.empty()) {
    auto &pp = q.front(); q.pop();
    auto &r = pp.f.f;
    auto &c = pp.f.s;
    int t=pp.s;
    int sz=t/d;
    if (iswall[r][c] || vis[r][c]) continue;
    bool togrow=(t>0 && t%d==0);
    if (togrow) sz--;

    auto check_border = [&]() {
      bool ok=true;
      for (int i=0; i<=sz; ++i) {
        int j=sz-i;
        auto check = [&](int nr, int nc) {
          if (nr<0 || nr>=n || nc<0 || nc>=n || iswall[nr][nc]) ok=false;
        };
        check(r+i,c+j);
        check(r-i,c+j);
        check(r-i,c-j);
        check(r+i,c-j);
      }
      return ok;
    };

    if (!check_border()) continue;
    vis[r][c]=t+1;

    auto update = [&]() {
      for (int i=0; i<=sz; ++i) {
        int j=sz-i;
        reachable[r+i][c+j]=t+1;
        reachable[r-i][c+j]=t+1;
        reachable[r-i][c-j]=t+1;
        reachable[r+i][c-j]=t+1;
      }
    };

    update();

    if (togrow) {
      sz++;
      if (!check_border()) continue;
      update();
    }
    // cout << t << '\n';
    // cout << '\n';
    // cout << vis << '\n';
    q.push({{r+1,c},t+1});
    q.push({{r-1,c},t+1});
    q.push({{r,c+1},t+1});
    q.push({{r,c-1},t+1});
  }
  // cout << vis << '\n';
  // cout << reachable << '\n';
  int ans=0;
  for (int i=0; i<n; ++i) {
    for (int j=0; j<n; ++j) {
      ans += (reachable[i][j]>0);
    }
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
