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
  if (size(s)) {
    freopen((s+".in").c_str(),"r",stdin);
    freopen((s+".out").c_str(),"w",stdout);
  }
}

#ifdef LOCAL
  #include "debug.h"
#endif

void solve() {
  int n; cin >> n;
  vector<int> mine;
  vector<bool> taken(2*n+1);
  vector<int> a,b;
  for (int i=0; i<n; ++i) {
    int x; cin >> x;
    if (i<n/2) a.push_back(x);
    else b.push_back(x);
    taken[x]=true;
  }
  for (int i=1; i<2*n+1; ++i) {
    if (!taken[i]) mine.push_back(i);
  }
  sort(rall(a)), sort(all(b)), sort(all(mine));
  // cout << a << '\n' << b << '\n' << mine << '\n';
  int ans=0;
  for (int i=0; i<n/2; ++i) {
    if (!mine.empty() && mine.back()>a[i]) {
      mine.pop_back();
      ++ans;
    }
  }
  sort(rall(mine));
  for (int i=0; i<n/2; ++i) {
    if (!mine.empty() && mine.back()<b[i]) {
      mine.pop_back();
      ++ans;
    }
  }
  cout << ans << '\n';
}

signed main() {
  setio("cardgame");
  int tc = 1;
  // cin >> tc;
  while (tc--) {
    // cout << "tc 1:\n";
    solve();
  }
}
