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

#define FOR(i,a,b) for (int i = (a); i < (b); ++i)
#define F0R(i,a) FOR(i,0,a)
#define ROF(i,a,b) for (int i = (b)-1; i >= (a); --i)
#define R0F(i,a) ROF(i,0,a)
#define rep(a) F0R(_,a)
#define each(a,x) for (auto& a: x)

template<typename T> using P=pair<T,T>;
template<class T> using V=vector<T>;
#define f first
#define s second

const int MAX_N = 1e5 + 5;
const ll MOD = 1e9+7;
const int dx[4] = {1, 0, -1, 0}, dy[4] = {0, 1, 0, -1};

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

void solve() {
  int n,m; cin >> n >> m;
  V<V<int>> beams(m);
  F0R(i,m) {
    int k; cin >> k;
    F0R(j,k) {
      int b; cin >> b;
      beams[i].push_back(b-1);
    }
  }
  bool ans=true;
  F0R(c,n) {
    int spans=0;
    each(v,beams) {
      bool seen = find(all(v),c) != v.end();
      if (spans==0) spans+=seen;
      else if (spans==1) spans+=(!seen);
      else if (spans==2 && seen) ans=false;
    }
  }
  V<V<int>> in(n, V<int>(n,-1)); // in[a][b] if a in b
  V<V<int>> over(n,V<int>(n,-1)); // over[a][b] if a over b
  V<bool> seen(n,false);
  each(beam,beams) {
    V<int> cnt(n);
    each(c,beam) {
      F0R(d,n) {
        if (!seen[d] || d==c) continue;
        if (in[c][d]==-1) {
          // cout << c << ' ' << d << '\n';
          in[c][d]=(cnt[d]%2==1);
          in[d][c]=0;
        }
        else {
          if (in[c][d]!=(cnt[d]%2==1)) {
            ans=false;
            // cout << c << ' ' << d << '\n';
          }
        }

        if (in[c][d]||in[d][c]) continue;
        if (over[c][d]==-1) {
          over[c][d]=(cnt[d]>0);
          over[d][c]=!over[c][d];
        }
        else {
          if (over[d][c] && cnt[d]>0) {
            // cout << d << ' ' << c << '\n';
            ans=false;
          }
        }
      }
      cnt[c]++;
      seen[c]=true;
    }
  }
  // each(i,in) cout << i << '\n';
  // each(i,over) cout << i << '\n';
  cout << (ans ? "YES" : "NO") << '\n';
}

signed main() {
  setio();
  int tc = 1;
  cin >> tc;
  while (tc--) {
    // cout << "tc 1:\n";
    solve();
  }
}
