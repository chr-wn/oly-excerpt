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
  ll n,a,b; cin >> n >> a >> b;
  vector<ll> v(n);
  for (ll &i : v) cin >> i;
  multiset<ll> s;
  vector<ll> pref(n+1);
  for (ll i=1; i<=n; ++i) {
    pref[i]=pref[i-1]+v[i-1];
  }
  ll ans=-1e18;
  for (ll i=0; i<(b-a+1); ++i) s.insert(pref[i]);
  for (ll i=b-1; i<n; ++i) {
    ll l=i-b+1, r=i-a+1;
    cout << l << ' ' << r << '\n';
    chmax(ans,pref[i+1]-*(s.begin()));
    s.insert(pref[r+1]);
    s.erase(s.find(pref[l]));
  }
  chmax(ans,pref[n]-*(s.begin()));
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
