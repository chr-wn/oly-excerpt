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

void solve() {
  ll n,x; cin >> n >> x;
  multiset<ll> v;
  for (ll i=0; i<n; ++i) {
    ll w; cin >> w;
    v.insert(w);
  }
  ll ans=0;
  while (!v.empty()) {
    ll nn=(1<<v.size());
    ll mx=0;
    ll mx_tot=0;
    ll mx_len=0;
    for (ll i=0; i<nn; ++i) {
      ll tot=0;
      ll len=0;
      ll j=0;
      for (auto it=v.begin(); it!=v.end(); ++it,++j) {
        if (i&(1<<j)) tot+=*it, len++;
      }
      if (tot<=x) {
        if (mx_tot<tot) {
          mx=i;
          mx_tot=tot;
          mx_len=len;
        }
        else if (mx_tot==tot && mx_len<len) {
          mx=i;
          mx_tot=tot;
          mx_len=len;
        }
      }
    }
    ll i=0;
    for (auto it=v.begin(); it!=v.end(); ++i) {
      if (mx&(1<<i)) {
        // cout << (*it) << ' ';
        it=v.erase(it);
      }
      else {
        ++it;
      }
    }
    ans++;
    // cout << '\n';
  }
  cout << ans << '\n';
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
