#include<bits/stdc++.h>
using namespace std;
int type,t,n,k;
char s[3005];
namespace subtaskA{
  int lim;
  char ans[20];
  bool check(int n,char s[],int m,char t[],int k){
    int num=0;
    bool flag=0;
    for(int i=1;i<=n;i++){
      for(int j=1;j<=m;j++){
        if(i+j-1>n||s[i+j-1]>t[j])goto tag;
        if(s[i+j-1]<t[j]){
          num+=n-i-j+2;
          goto tag;
        }
        if(j<m)num++;
      }
      flag=1;
      tag:;
    }
    return num==k&&flag;
  }
  bool dfs(int dep){
    if(dep>lim)return 0;
    if(check(dep,ans,n,s,k)){
      for(int i=1;i<=dep;i++)putchar(ans[i]);
      return putchar('\n'),1;
    }
    ans[dep+1]='0';
    if(dfs(dep+1))return 1;
    ans[dep+1]='1';
    if(dfs(dep+1))return 1;
    return 0;
  }
  void solve(){
    lim=1;
    while(lim<=15){
      if(dfs(0))return;
      lim++;
    }
    puts("Impossible");
  }
}
namespace subtaskB{
  int w[3005],pre[3005][3005];
  bool f[3005][3005];
  void solve(){
    if(n==1){
      puts("Impossible");
      return;
    }
    for(int i=1;i<=k;i++)w[i+1]=i<n?i*(i+1)/2:(i-n+1)*(n-1)+n*(n-1)/2;
    memset(f,0,sizeof(f));
    for(int i=n+1;i<=k&&w[i]<=k;i++)f[i][w[i]]=1,pre[i][w[i]]=i;
    for(int i=1;i<=k;i++){
      for(int j=0;j<=k;j++)for(int l=2;l<=i&&w[l]<=j;l++)if(f[i-l][j-w[l]])f[i][j]=1,pre[i][j]=l;
      if(f[i][k]){
        cout<<i<<'\n';
        for(int x=i,y=k,l;x;x-=l,y-=w[l]){
          l=pre[x][y];
          for(int c=1;c<l;c++)putchar('0');
          putchar('1');
        }
        putchar('\n');
        return;
      }
    }
    puts("Impossible");
  }
}
int main(){
  freopen("string.in","r",stdin);
  freopen("string.out","w",stdout);
  cin>>type>>t;
  while(t--){
    cin>>n>>k>>s+1;
    if(type<=3)subtaskA::solve();
    else if(type>=4&&type<=6)subtaskB::solve();
  }
  return 0;
}
