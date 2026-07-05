#include<bits/stdc++.h>
#define rep(i, a, b) for (int i=(a),i##__END__=(b);i<=i##__END__;++i)
#define drep(i, a, b) for (int i=(a),i##__END__=(b);i>=i##__END__;--i)
using namespace std;
using ll = long long;

#include "perm.h"

void init(int c, int t) {
  return;
}

int ans1[30010],ans2[30010],ans[30010];

std::vector<int> perm(int n) {
  ans1[n-1]=ans2[0]=n;
  rep(i,0,n-1)ans[i]=ans1[i]=ans2[i]=-1;
  int p0=0;
  drep(i,n-2,0){
    ans1[i]=query(0,i);
    if (!ans1[i]){
      p0=i+1;
      break;
    }
  }
  ans[p0]=0;
  rep(i,1,p0)ans2[i]=query(i,n-1);
  {
    int nxt=ans1[p0];
    rep(i,p0+1,n-1){
      if (ans1[i]!=ans1[i-1]){
        ans[i]=nxt;
        nxt=ans1[i];
      }
    }
  }
  {
    int nxt=ans2[p0];
    drep(i,p0-1,0){
      if (ans2[i]!=ans2[i+1]){
        ans[i]=nxt;
        nxt=ans2[i];
      }
    }
  }
  set<int>st;
  rep(i,0,n-1)st.insert(i);
  rep(i,0,n-1)if (~ans[i])st.erase(ans[i]);
  rep(i,p0,n-1)if (ans[i]==-1){
    auto it=st.upper_bound(ans1[i]);
    assert(it!=st.end());
    ans[i]=*it;
    st.erase(it);
  }
  drep(i,p0,0)if (ans[i]==-1){
    auto it=st.upper_bound(ans2[i]);
    assert(it!=st.end());
    ans[i]=*it;
    st.erase(it);
  }
  return vector<int>(ans,ans+n);
}
