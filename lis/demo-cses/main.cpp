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

const ll MAX_N = 1e5 + 5;
const ll MOD = 1e9 + 7;
const ll BIG = 1e18;
const ld EPS = 1e-9;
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

void solve() {
  ll n; cin >> n;
  vector<ll> x(n);
  for (ll &i : x) cin >> i;
  set<pair<ll,ll>> s;
  for (ll i=0; i<n; ++i) {
    auto it = lower_bound(s.begin(), s.end(), make_pair(x[i],-1ll));
    if (it==s.begin()) {
      s.insert({x[i], 1});
      continue;
    }
    it--;
    pair<ll,ll> p {x[i], it->second+1};
    s.erase(it);
    auto nit=(s.insert(p)).first++;
    if (nit==s.end()) continue;
    ++nit;
    while (nit!=s.end() && nit->second<p.second) {
      s.erase(nit++);
    }
  }
  cout << (--s.end())->second << '\n';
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
