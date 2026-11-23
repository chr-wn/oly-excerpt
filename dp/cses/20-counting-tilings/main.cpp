#include <bits/stdc++.h>
#include <numeric>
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
  ll n,m; cin >> n >> m;
  vector<ll> dp(1<<n);
  dp[0]=1;
  for (ll c=0; c<m; ++c) {
    vector<ll> ndp(1<<n);
    for (ll mask=0; mask<1<<n; ++mask) {
      // cout << mask << '\n';
      set<int> nmasks;
      function<void(ll,ll)> gen = [&](ll r, ll nmask) {
        // cout << r << ' ' << bitset<4>(nmask) << '\n';
        if (r>=n) {
          nmasks.insert(nmask);
          return;
        }
        if (!(mask&(1<<r))) {
          gen(r+1,nmask|(1<<r));
          if (r<n-1 && !(mask&(1<<(r+1)))) {
            gen(r+2,nmask);
          }
        }
        else {
          gen(r+1,nmask);
        }
      };
      gen(0,0);
      for (int nmask : nmasks) {
        ndp[nmask]+=dp[mask], ndp[nmask]%=MOD;
      }
    }
    dp=ndp;
    // cout << dp << accumulate(all(dp),0) << '\n';
  }
  // ll ans=0;
  // for (auto &i : dp) ans+=i, ans%=MOD;
  // cout << ans << '\n';
  cout << dp[0] << '\n';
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
