#include <algorithm>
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

#define FOR(i,a,b) for (ll i = (a); i < (b); ++i)
#define F0R(i,a) FOR(i,0,a)
#define ROF(i,a,b) for (ll i = (b)-1; i >= (a); --i)
#define R0F(i,a) ROF(i,0,a)
#define rep(a) F0R(_,a)
#define each(a,x) for (auto& a: x)

template<typename T> using P=pair<T,T>;
template<class T> using V=vector<T>;
#define f first
#define s second

const ll MAX_N = 1e5 + 5;
const ll MOD = 1e9+7;
const ll dx[4] = {1, 0, -1, 0}, dy[4] = {0, 1, 0, -1};

void setio(string s="") {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  if (s.size()) {
    freopen((s+".in").c_str(),"r",stdin);
    freopen((s+".out").c_str(),"w",stdout);
  }
}

#ifdef LOCAL
  #include "debug.h"
#endif

ll n;
V<ld> x;

bool reachesRight(ld rad, ld start) {
  ld loc=start;
  auto nx=x;
  int idx=lower_bound(all(nx),start)-begin(nx);
  nx.insert(nx.begin()+idx,start);
  // cout << nx << '\n';
  while (idx<nx.size()-1 && rad>0) {
    ld nloc=nx[idx]+rad;
    int nidx=upper_bound(all(nx),nloc)-begin(nx)-1;
    // cout << nidx << '\n';
    if (nidx==idx) return false;
    rad--;
    loc=nloc;
    idx=nidx;
  }
  return idx==nx.size()-1;
}

bool reachesLeft(ld rad, ld start) {
  ld loc=start;
  auto nx=x;
  int idx=lower_bound(all(nx),start)-begin(nx);
  nx.insert(nx.begin()+idx,start);
  // cout << nx << '\n';
  while (idx>0 && rad>0) {
    ld nloc=nx[idx]-rad;
    int nidx=lower_bound(all(nx),nloc)-begin(nx);
    // cout << nidx << '\n';
    if (nidx==idx) return false;
    rad--;
    loc=nloc;
    idx=nidx;
  }
  return idx==0;
}

void solve() {
  cin >> n;
  x.resize(n);
  F0R(i,n) cin >> x[i];
  sort(all(x));
  ld radl=0.0, radr=1e10;
  F0R(iter,40) {
  // while (radr-radl>1e-3) {
    ld radm=radl+(radr-radl)/2.0;
    ld l=-1, r=1e10;
    F0R(iter2,40) {
    // while (r-l>1e-3) {
      ld m=l+(r-l)/2.0;
      if (!reachesRight(radm,m)) {
        l=m;
      }
      else {
        r=m;
      }
    }
    if (!reachesLeft(radm,r)) {
      radl=radm;
    }
    else {
      radr=radm;
    }
  }
  cout << fixed << setprecision(1) << radr << '\n';
}

signed main() {
  setio("angry");
  ll tc = 1;
  // cin >> tc;
  while (tc--) {
    // cout << "tc 1:\n";
    solve();
  }
}
