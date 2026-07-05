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

int n,k,a[205],b[205];

int getsum(int l,int r){
  return (l+r)*(r-l+1)/2;
}

namespace A{
  bool chk(int l){
    bool got=0;
    int cnt=0;
    string s;
    rep(i,1,n)s+=(char)(a[i]+48);
    rep(i,1,l){
      string t;
      rep(j,i,l){
        t+=(char)(b[j]+48);
        if (t<s)++cnt;
        if (t==s)got=1;
        if (t>s)break;
      }
    }
    return cnt==k&&got;
  }
  void solve(){
    rep(len,n,15){
      rep(S,0,(1<<len)-1){
        rep(i,1,len)b[i]=S>>(i-1)&1;
        if (chk(len)){
          rep(i,1,len)printf("%d",b[i]);
          puts("");
          return ;
        }
      }
    }
    puts("Impossible");
  }
}

namespace B{
  int dp[2010][2010][2][2],tmp[2010][2010][2][2];
  bool vis[2010][2][2];
  void solve(){
    rep(i,0,k+1)rep(j,0,k+1)
      rep(p,0,1)rep(q,0,1)dp[i][j][p][q]=-1,vis[j][p][q]=0;
    dp[0][0][0][1]=0;
    int ans=-1,ansj=k,ansp=1,ansq=-1;
    rep(i,0,2000)rep(j,0,k)rep(p,0,1)rep(q,0,1)if (~dp[i][j][p][q]){
      // cerr<<i<<' '<<j<<' '<<p<<' '<<q<<'\n';
      if (vis[j][p][q])continue;
      vis[j][p][q]=1;
      if (j==k&&p){
        ans=i,ansq=q;
        goto E;
      }
      if (!q){
        dp[i+1][j][p][1]=0;
        continue;
      }
      rep(c,1,max(3,k-i)){
        int nxt=j;
        if (c<n)nxt+=c*(c+1)/2;
        else nxt+=getsum(c-n+2,c);
        // cout<<c<<' '<<nxt<<'\n';
        if (nxt<=k)dp[i+c][nxt][p|(c>=n)][0]=c,tmp[i+c][nxt][p|(c>=n)][0]=p?j:-j;
        else break;
      }
    }
    E:;
    if (ans==-1){
      puts("Impossible");
      return ;
    }
    vector<int>out;
    while (ans){
      int z=dp[ans][ansj][ansp][ansq];
      // cout<<"!! "<<ans<<' '<<ansj<<' '<<ansp<<' '<<ansq<<'\n';
      if (!z){
        out.push_back(1);
        --ans;
        ansq^=1;
        continue;
      }
      rep(i,1,z)out.push_back(0);
      ansj=tmp[ans][ansj][ansp][ansq];
      if (ansj<0)ansp=0,ansj=-ansj;
      ans-=z;
      ansq^=1;
    }
    reverse(out.begin(),out.end());
    for (auto v:out)printf("%d",v);
    puts("");
  }
}

namespace C{
  int dp[2010][2010][2][2],tmp[2010][2010][2][2],lim;
  void solve(){
    rep(i,0,k+1)rep(j,0,k+1)
      rep(p,0,1)rep(q,0,1)dp[i][j][p][q]=-1;
    dp[0][0][0][1]=0;
    lim=min(k+1,500);
    int ans=-1,ansj=k,ansp=1,ansq=-1;
    rep(i,0,2000)rep(j,0,k)rep(p,0,1)rep(q,0,1)if (~dp[i][j][p][q]){
      // cerr<<i<<' '<<j<<' '<<p<<' '<<q<<'\n';
      // cerr<<lim<<'\n';
      if (i>lim)break;
      if (j==k&&p){
        ans=i,ansq=q;
        goto E;
      }
      if (q){
        if (j+i+1<=k)dp[i+1][j+i+1][p][0]=0;
        continue;
      }
      if (j+i+1<=k)dp[i+1][j+i+1][p][0]=k+1;
      rep(c,1,max(3,min(k,lim)-i)){
        int nxt=j;
        if (c<n)nxt+=c*(c+1)/2;
        else nxt+=getsum(c-n+2,c);
        nxt+=min(c,n-1)*i;
        // cout<<c<<' '<<nxt<<'\n';
        if (nxt<=k){
          dp[i+c][nxt][p|(c>=n)][1]=c,tmp[i+c][nxt][p|(c>=n)][1]=p?j:-j;
          if (nxt==k&&(p|(c>=n)))lim=min(lim,i+c);
        }
        else break;
      }
    }
    E:;
    if (ans==-1){
      puts("Impossible");
      return ;
    }
    vector<int>out;
    while (ans){
      int z=dp[ans][ansj][ansp][ansq];
      // cout<<"!! "<<ans<<' '<<ansj<<' '<<ansp<<' '<<ansq<<' '<<z<<'\n';
      if (!ansq){
        out.push_back(0);
        ansj-=ans--;
        ansq=z==k+1?0:1;
        continue;
      }
      rep(i,1,z)out.push_back(1);
      ansj=tmp[ans][ansj][ansp][ansq];
      if (ansj<0)ansp=0,ansj=-ansj;
      ans-=z;
      ansq=0;
    }
    for (auto v:out)printf("%d",v);
    puts("");
  }
}

void solve(){
  scanf("%d%d",&n,&k);
  rep(i,1,n)scanf("%1d",&a[i]);
  if (1<=caseid&&caseid<=3)return A::solve();
  if (4<=caseid&&caseid<=6)return B::solve();
  if (7<=caseid&&caseid<=9)return C::solve();
  puts("Impossible");
}

int main(){
  ofile("string");
  int tt;
  scanf("%d%d",&caseid,&tt);
  while (tt--)solve();
  return 0;
}