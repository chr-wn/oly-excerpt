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
  priority_queue<pair<ll,ll>,vector<pair<ll,ll>>,greater<pair<ll,ll>>> pq;
  vector<ll> pref(n+1);
  for (ll i=1; i<=n; ++i) {
    pref[i]=pref[i-1]+v[i-1];
  }
  // cout << pref << '\n';
  ll ans=-1e18;
  pq.push({0,0});
  // for (ll i=0; i<=max(0ll,a-b); ++i) pq.push({pref[i],i});
  for (ll i=a-1; i<n; ++i) {
    ll l=max(0ll,i-b+1), r=i-a+1;
    while (!pq.empty() && pq.top().second<l) pq.pop();
    // cout << i << ' ' << l << ' ' << r << '\n';
    // cout << pq.top().first << '\n';
    // auto npq=pq;
    // while (!npq.empty()) cout << npq.top() << ' ', npq.pop();
    // cout << '\n';
    chmax(ans,pref[i+1]-pq.top().first);
    pq.push({pref[r+1],r+1});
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
