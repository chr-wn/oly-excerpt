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
  auto cmp = [&](pair<int,int> a, pair<int,int> b) { 
    if (v[a.first][a.second] != v[b.first][b.second]) {
      return v[a.first][a.second] < v[b.first][b.second];
    }
    return a<b;
  };
  set<pair<int,int>, decltype(cmp)> end(cmp);
  end.insert({0,0});
  string ans; ans += v[0][0];
  for (int len=1; len<=2*n-2; ++len) {
    set<pair<int,int>, decltype(cmp)> nend(cmp);
    for (auto &[r,c] : end) {
      if (r+1<n) nend.insert({r+1,c});
      if (c+1<n) nend.insert({r,c+1});
    }
    pair<int,int> p=*nend.begin();
    char best=v[p.f][p.s];
    auto bad=nend.begin();
    ans += best;
    while (bad!=nend.end() && v[bad->f][bad->s]==best) bad++;
    end.clear();
    end.insert(nend.begin(),bad--);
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
