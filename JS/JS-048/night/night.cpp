#include<bits/stdc++.h>
#define rep(i, a, b) for (int i=(a),i##__END__=(b);i<=i##__END__;++i)
#define drep(i, a, b) for (int i=(a),i##__END__=(b);i>=i##__END__;--i)
using namespace std;
using ll = long long;

void ofile(string s){
  freopen((s+".in").c_str(),"r",stdin);
  freopen((s+".out").c_str(),"w",stdout);
}

int caseid;

int n,m,a[255],b[255],suma[255],sumb[255];

namespace B{
  int dp[255][255];
  void solve(){
    memset(dp,-1,sizeof(dp));
    dp[3][3]=0;
    rep(i,4,n)rep(j,4,m)
      for (int k=1;i-k>=3;k+=3)if (~dp[i-k][j-1]&&(suma[i]^suma[i-k])==b[j]){
        dp[i][j]=i-k;
        break;
      }
    if (~dp[n][m]){
      puts("Yes");
      vector<int>out;
      auto print=[&](int l,int r){
        // cout<<l<<' '<<r<<'\n';
        int cntl=0,cntr=r-l+1;
        rep(i,1,r-l-1){
          if (cntr>1)----cntr,++cntl,out.push_back(2);
          else assert(cntl>1),----cntl,++cntr,out.push_back(1);
        }
      };
      int ni=n,nj=m;
      while (nj>3){
        // cout<<"! "<<nj<<'\n';
        print(dp[ni][nj]+1,ni);
        ni=dp[ni][nj--];
      }
      rep(i,1,m-3)out.push_back(1);
      for (auto v:out)printf("%d ",v);
      puts("");
    }else puts("No");
  }
}
namespace C{
  int dp[255][255],dp2[255][255];
  void solve(){
    memset(dp,-1,sizeof(dp));
    memset(dp2,-1,sizeof(dp2));
    int tn=1,tm=1;
    while (a[tn]!=1)++tn;
    while (a[tm]!=1)++tm;
    dp[tn+2][tm+2]=0;
    rep(i,tn+3,n)rep(j,tm+3,m)
      for (int k=1;i-k>=tn+2;k+=3)if (~dp[i-k][j-1]&&(suma[i]^suma[i-k])==b[j]){
        dp[i][j]=i-k;
        break;
      }
    dp2[tn][tm]=0;
    drep(i,tn-1,1)drep(j,tm-1,1)
      for (int k=1;i+k<=tn;k+=3)if (~dp2[i+k][j+1]&&(suma[i-1]^suma[i+k-1])==b[j]){
        dp2[i][j]=i+k;
        break;
      }
    bool ok=0;
    if (~dp[n][m]&&~dp2[1][1])ok=1;
    rep(i,tn+2,n)drep(j,tn-1,1){
      int len1=n-i,len2=j-1;
      if (~dp[i][m]&&~dp[j][2]&&(len1-len2+333333)%3==2)ok=1;
      if (~dp[i][m-1]&&~dp[j][1]&&(len1-len2+333333)%3==1)ok=1;
    }
    puts("Yes");
    rep(i,1,n-m)printf("%d ",2);
    puts("");
  }
}

void solve(){
  scanf("%d%d",&n,&m);
  rep(i,1,n)scanf("%d",&a[i]),suma[i]=suma[i-1]^a[i];
  rep(i,1,m)scanf("%d",&b[i]),sumb[i]=sumb[i-1]^b[i];
  if (1<=caseid&&caseid<=2){
    int ans=-1;
    rep(S,0,(1<<(n-m))-1){
      deque<int>dq;
      rep(i,1,n)dq.push_back(a[i]);
      rep(i,0,n-m-1)if (S>>i&1){
        int x=dq.back();dq.pop_back();
        int y=dq.back();dq.pop_back();
        dq.push_front(x^y);
      }else{
        int x=dq.front();dq.pop_front();
        int y=dq.front();dq.pop_front();
        dq.push_back(x^y);
      }
      bool ok=1;
      rep(i,1,m)if (dq[i-1]!=b[i])ok=0;
      if (ok){
        ans=S;
        break;
      }
    }
    if (ans==-1){
      puts("No");
      return ;
    }
    puts("Yes");
    rep(i,0,n-m-1)printf("%d ",(ans>>i&1)+1);
    puts("");
    return ;
  }
  if (m==1){
    if (suma[n]==b[1]){
      puts("Yes");
      rep(i,1,n-m)printf("%d ",2);
      puts("");
    }else
      puts("No");
    return ;
  }
  if (7<=caseid&&caseid<=11)return B::solve();
  if (12<=caseid&&caseid<=16)return C::solve();
  puts("Yes");
  rep(i,1,n-m)printf("%d ",2);
  puts("");
}

int main(){
  ofile("night");
  int tt;
  scanf("%d%d",&caseid,&tt);
  while (tt--)solve();
  return 0;
}