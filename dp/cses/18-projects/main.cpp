#include <bits/stdc++.h>
#include <climits>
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

const ll MAX_N = 1e5 + 5;
const ll MOD = 1e9+7;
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
  vector<pair<pair<ll,ll>,ll>> v(n);
  for (auto &p : v) cin >> p.f.s >> p.f.f >> p.s;
  sort(all(v));
  set<pair<ll,ll>> dp;
  dp.insert({0,0});
  for (auto &p : v) {
    ll a=p.f.s, b=p.f.f, x=p.s;
    auto it = --dp.upper_bound({a-1,LLONG_MAX});
    assert(it!=dp.end());
    pair<ll,ll> np={b,it->s+x};
    if ((--dp.end())->s<np.s) dp.insert(np);
  }
  cout << (--dp.end())->s << '\n';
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
