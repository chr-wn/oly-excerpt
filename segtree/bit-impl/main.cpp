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

struct BIT {
  vector<ll> x; ll len;
  BIT(ll n) : len(n), x(n+1) {}
  ll lsb(ll i) {
    return i&-i;
  }
  void edit(ll i, const ll &val) {
    ll diff=val-(query(i)-query(i-1));
    while (i<=len) {
      x[i]+=diff;
      i+=lsb(i);
    }
  }
  ll query(ll i) {
    ll sum=0;
    while (i>0) {
      sum += x[i];
      i-=lsb(i);
    }
    return sum;
  }
};

void solve() {
  ll n,q; cin >> n >> q;
  BIT v(n);
  for (ll i=0; i<n; ++i) {
    ll k; cin >> k;
    v.edit(i+1,k);
  }
  while (q--) {
    ll t,a,b; cin >> t >> a >> b;
    if (t==2) {
      cout << v.query(b)-v.query(a-1) << '\n';
    }
    else {
      v.edit(a,b);
    }
  }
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
