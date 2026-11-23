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
const ll BIG = LLONG_MAX;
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
  ll n,x; cin >> n >> x;
  vector<ll> w(n);
  for (ll &i : w) cin >> i;
  vector<ll> rides(1<<n, BIG), last(1<<n, BIG);
  rides[0]=0, last[0]=x;
  for (ll mask=0; mask<1<<n; ++mask) {
    for (ll i=0; i<n; ++i) {
      if (mask&(1<<i)) continue;
      ll nmask=mask|(1<<i);
      bool extra=(last[mask]+w[i])>x;
      ll nrides=rides[mask]+extra;
      ll nlast=(extra ? w[i] : last[mask]+w[i]);
      if (rides[nmask]>nrides || (rides[nmask]==nrides && last[nmask]>nlast)) {
        rides[nmask]=nrides;
        last[nmask]=nlast;
      }
    }
  }
  cout << rides[(1<<n)-1] << '\n';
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
