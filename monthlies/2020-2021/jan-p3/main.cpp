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
  vector<pair<ll,ll>> s(K); // swap operations
  for (auto &p : s) cin >> p.f >> p.s;
  ll D=M/K, R=M%K;
  vector<set<ll>> V(N); // V[i] = set of locations cow at i would visit in K steps
  vector<set<ll>> VR(N); // V[i] = set of locations cow at i would visit in R steps 
  vector<ll> a(N); // cow locations for simulation
  iota(all(a),0);
  for (ll i=0; i<N; ++i) V[i].insert(i); // every cow visits its starting location
  for (ll i=0; i<K; ++i) {
    auto &[x,y]=s[i]; --x, --y;
    swap(a[x],a[y]);
    V[a[x]].insert(x);
    V[a[y]].insert(y);
    if (i+1==R) VR=V;
  }
  vector<ll> next(N); // next[i] = where cow i ends up after K steps
  for (ll i=0; i<N; ++i) {
    next[a[i]]=i;
  }
  vector<ll> ans(N); // ans[i] = number of different locations cow i vists in M steps
  vector<bool> vis(N);
  for (ll i=0; i<N; ++i) {
    if (vis[i]) continue;
    ll pathsz=0;
    ll r=i;
    do {
      r=next[r], pathsz++, vis[r]=true;
    } while (r!=i);
    // if (pathsz==1) {
    //   ans[i]=1;
    //   continue;
    // }
    vector<ll> cnt(N,0); // cnt[i] = number of occurrences of location i in the current union
    ll unionsz=0; // number of distinct locations in current union
    vector<ll> touched;
    auto add_pos = [&](int x) {
      if (cnt[x]++ == 0) unionsz++;
      touched.push_back(x);
    };
    auto del_pos = [&](int x) {
      if (--cnt[x] == 0) unionsz--;
    };
    function<void(ll,int)> updatev  = [&](ll u,int s){ for(int x:V[u])  (s>0?add_pos(x):del_pos(x)); };
    function<void(ll,int)> updatevr = [&](ll u,int s){ for(int x:VR[u]) (s>0?add_pos(x):del_pos(x)); };
    if (pathsz<=D) { // if the cycle repeats within M steps, all cows in the cycle will visit union across entire cycle
      r=i;
      do {
        updatev(r,+1);
        r=next[r];
      } while (r!=i);
      r=i;
      do {
        ans[r]=unionsz;
        r=next[r];
      } while (r!=i);
    }
    else { // otherwise each cow visits a union of length D as well as R steps at the end
      ll l=i; // current cow to calculate answer for, left end of the interval
      r=i; // current cow to add to union, right end of the interval
      pathsz=0;
      bool updated=false;
      do {
        if (pathsz>=D) {
          updatevr(r,+1);
          ans[l]=unionsz;
          updated=true;
          updatevr(r,-1);
          if (D>0) updatev(l,-1);
          l=next[l];
        }
        if (D>0) updatev(r,+1);
        r=next[r];
        pathsz++;
      } while (!updated || l!=i);
    }
    for (int idx: touched) cnt[idx] = 0;
    touched.clear();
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
