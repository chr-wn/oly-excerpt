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
  ll N,K,M; cin >> N >> K >> M;
  vector<pair<ll,ll>> s(K);
  for (auto &p : s) cin >> p.f >> p.s;
  ll D=M/K, R=M%K;
  vector<set<ll>> V(N);
  vector<set<ll>> VR;
  vector<ll> a(N);
  iota(all(a),0);
  for (ll i=0; i<N; ++i) V[i].insert(i);
  for (ll i=0; i<K; ++i) {
    auto &[x,y]=s[i]; --x, --y;
    swap(a[x],a[y]);
    V[a[x]].insert(x);
    V[a[y]].insert(y);
    if (i+1==R) VR=V;
  }
  vector<ll> par(N);
  for (ll i=0; i<N; ++i) {
    par[a[i]]=i;
  }
  vector<ll> ans(N);
  vector<bool> vis(N);
  for (ll i=0; i<N; ++i) {
    if (vis[i]) continue;
    ll pathsz=0;
    ll r=i;
    do {
      r=par[r], pathsz++, vis[r]=true;
    } while (r!=i);
    if (pathsz==1) {
      ans[i]=1;
      continue;
    }
    vector<ll> cnt(N,0);
    ll unionsz=0;
    auto update = [&](ll u, ll sign)  {
      for (auto &x : V[u]) {
        cnt[x] += sign;
        assert(cnt[x]>=0);
        if (cnt[x]==1 && sign==+1) unionsz++;
        if (cnt[x]==0 && sign==-1) unionsz--;
      }
    };
    auto updatevr = [&](ll u, ll sign)  {
      for (auto &x : VR[u]) {
        cnt[x] += sign;
        assert(cnt[x]>=0);
        if (cnt[x]==1 && sign==+1) unionsz++;
        if (cnt[x]==0 && sign==-1) unionsz--;
      }
    };
    if (pathsz<=D) {
      r=i;
      do {
        update(r,+1);
        r=par[r];
      } while (r!=i);
      r=i;
      do {
        ans[r]=unionsz;
        r=par[r];
      } while (r!=i);
    }
    else {
      ll l=i;
      r=i;
      pathsz=0;
      bool updated=false;
      do {
        if (pathsz>=D) {
          // cout << cnt << ' ';
          updatevr(r,+1);
          // cout << cnt << '\n';
          ans[l]=unionsz;
          updated=true;
          updatevr(r,-1);
          if (D>0) update(l,-1);
          l=par[l];
        }
        if (D>0) update(r,+1);
        r=par[r];
        pathsz++;
      } while (!updated || l!=i);
    }
  }
  for (ll i=0; i<N; ++i) {
    cout << ans[i] << '\n';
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
