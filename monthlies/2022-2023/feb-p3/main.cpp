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
  if (s.size()) {
    freopen((s+".in").c_str(),"r",stdin);
    freopen((s+".out").c_str(),"w",stdout);
  }
}

#ifdef LOCAL
  #include "debug.h"
#endif

vector<pair<pair<int,int>,int>> queries;

vector<int> solve_dp(vector<int> digits) {
  vector<int> 
}

void solve() {
  int n,a,b; cin >> n >> a >> b;
  vector<int> v(n);
  for (int &i : v) cin >> i;
  int q; cin >> q;
  queries.resize(q);
  for (int i=0; i<q; ++i) 
    cin >> queries[i].f.f >> queries[i].f.s, queries[i].s=i;
  sort(all(queries),[](pair<pair<int,int>,int> p1, pair<pair<int,int>,int> p2) {
    if (p1.f.s==p2.f.s) return p1.f.f>p2.f.f;
    return p1.f.s<p2.f.s;
  });
  int inq=0;
  for (int r=0; r<n; ++r) {
    vector<int> sub(v.begin(),v.begin()+r);
    vector<int> res = solve_dp(sub);
    // for ()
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
