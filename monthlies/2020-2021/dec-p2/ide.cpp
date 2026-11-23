/*
void solve() {
  string s; cin >> s;
  int n=s.size();
  vector<int> v(n);
  for (int i=0; i<n; ++i) {
    if (s[i]=='A') v[i]=0;
    else if (s[i]=='C') v[i]=1;
    else if (s[i]=='T') v[i]=2;
    else if (s[i]=='G') v[i]=3;
    else v[i]=4;
  }
  vector<vector<int>> dp(n,vector<int>(4));
  for (int i=0; i<n; ++i) {
    if (v[0]==4) {
      for (int c=0; c<4; ++c) {
        dp[i][c]=1;
      }
    }
    else {
      dp[i][v[0]]=1;
    }
  }
  for (int i=0; i+1<n; ++i) {
    vector<vector<int>> ddp(n,vector<int>(4));
    for (int c=0; c<4; ++c) {
      if (v[i+1]==4) {
        for (int d=0; d<4; ++d) {
          ddp[i+1][d]=dp[i][c];
        }
      }
      else {
        ddp[i+1][v[i+1]]=dp[i][c];
      }
      for (int j=i+2; j<n; ++j) {
        int sum=0;
        for (int d=0; d<4; ++d) {
          sum += ddp[j-1][d];
        }
        for (int d=0; d<4; ++d) {
          if (v[i]<4 && v[i]!=d) ddp[j][d]=0;
          else ddp[j][d]=sum-ddp[j-1][d];
        }
        for (int d=0; d<4; ++d) {
          dp[j][v[i+1]]+=ddp[j][d];
        }
      }
    }
  }
  cout << dp << '\n';
}
*/
