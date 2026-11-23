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
// const ll dx[4] = {1, 0, -1, 0}, dy[4] = {0, 1, 0, -1};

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

ll overlap=0;
ll ans=0;

void solve() {
  ll n; cin >> n;
  vector<pair<ll,ll>> px(n), py(n);
  for (auto &p : px) cin >> p.f >> p.s;
  sort(all(px));
  py=px;
  sort(all(py),[](pair<ll,ll> a, pair<ll,ll> b) {
    return a.s<b.s;
  });
  for (ll i=0; i<n; ++i) {
    for (ll j=i+1; j<n; ++j) {
      ll x1=min(px[i].f,px[j].f);
      ll x2=max(px[i].f,px[j].f);
      ll y1=min(px[i].s,px[j].s);
      ll y2=max(px[i].s,px[j].s);
      ll dx=x2-x1, dy=y2-y1;
      if (dx>=dy) {
        // cout << i << ' ' << j << ": ";
        vector<ll> left, right;
        for (ll k=i; k<=j; ++k) {
          ll y=px[k].s;
          if (y2-dx<=y && y<=y1) left.push_back(y);
          else if (y2<=y && y<=y1+dx) right.push_back(y);
        }
        sort(all(left)), sort(all(right));
        // cout << left << ' ' << right << '\n';
        for (ll l=0; l<left.size(); ++l) {
          ll upper=upper_bound(all(right),left[l]+dx)-begin(right)-1;
          ll lower=(l==0 ? 0 : upper_bound(all(right),left[l-1]+1+dx)-begin(right)-1);
          assert(upper>=lower);
          ans += upper-lower+1;
          // cout << lower << ' ' << upper << '\n';
          overlap += right[upper]-left[l]==dx;
        }
        // cout << ans << '\n';
      }
    }
  }
  // cout << "..\n";
  // cout << ans << ' ' << overlap << '\n';
  // cout << "..\n";
  for (ll i=0; i<n; ++i) {
    for (ll j=i+1; j<n; ++j) {
      ll x1=min(py[i].f,py[j].f);
      ll x2=max(py[i].f,py[j].f);
      ll y1=min(py[i].s,py[j].s);
      ll y2=max(py[i].s,py[j].s);
      ll dx=x2-x1, dy=y2-y1;
      if (dy>=dx) {
        // cout << i << ' ' << j << ": ";
        vector<ll> left, right;
        for (ll k=i; k<=j; ++k) {
          ll x=py[k].f;
          if (x2-dy<=x && x<=x1) left.push_back(x);
          else if (x2<=x && x<=x1+dy) right.push_back(x);
        }
        sort(all(left)), sort(all(right));
        // cout << left << ' ' << right << '\n';
        for (ll l=0; l<left.size(); ++l) {
          ll upper=upper_bound(all(right),left[l]+dy)-begin(right)-1;
          ll lower=(l==0 ? 0 : upper_bound(all(right),left[l-1]+1+dy)-begin(right)-1);
          assert(upper>=lower);
          ans += upper-lower+1;
          // cout << lower << ' ' << upper << '\n';
          // overlap += right[upper]-left[l]==dy;
        }
        // cout << ans << '\n';
      }
    }
  }
  cout << ans+n+1-overlap << '\n';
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
