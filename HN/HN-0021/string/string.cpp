#include<bits/stdc++.h>
using namespace std;
const int inf=1e9;
int c,t,n,k;
string s;
namespace solveall0{
  int dp[3005],pre[3005],id[3005];
  void main(){
    if(n*(n-1)/2>k || n==1){ cout<<"Impossible"<<'\n'; return ; }
    int lst=k-n*(n-1)/2-(n-1);
    string ans=s;
    for(int i=1;i<=3000;i++) dp[i]=inf;
    for(int i=1;i<=n-1;i++){
      int x=i*(i+1)/2;
      id[x]=i;
      for(int j=lst;j>=x;j--){
        if(dp[j-x]+i+1<dp[j]) dp[j]=dp[j-x]+i+1,pre[j]=j-x;
      }
    }
    int mn=inf,it=0;
    for(int i=0;;i++){
      if(i*(n-1)>lst) break;
      if(i+dp[lst-i*(n-1)]<mn) mn=dp[lst-i*(n-1)]+i,it=i;
    } 
    for(int i=1;i<=it;i++) ans+='0';
    int nw=lst-it*(n-1);
    while(nw){
      ans+='1';
      for(int i=1;i<=id[nw-pre[nw]];i++) ans+='0';
      nw=pre[nw];
    }
    cout<<ans<<'\n';
    return ;
  }
}
namespace solveall1{
  void main(){

    return ;
  }
}
namespace solvebl{
  int anslen;
  string ans; 
  bool ck(string t){
    int len=t.size(),fg=0,cnt=0;
    for(int i=0;i<len;i++){
      int id=-1;
      for(int j=i;j<=min(len-1,i+n-1);j++){
        if(t[j]!=s[j-i]){ id=j; break; }
      }
      if(id==-1){
        if(i+n-1<len) fg=1,cnt+=n-1;
        else cnt+=len-i;
      }
      else{
        if(t[id]=='0') cnt+=(len-i);
        else cnt+=id-i;
      }  
    }  
    if(fg && cnt==k){
      ans=t;anslen=len;
      return true;
    }
    return false;
  }
  void dfs(int step,string t){
    if(step==16 || step>=anslen) return ;
    if(ck(t)) return ;
    dfs(step+1,t+'0');
    dfs(step+1,t+'1');
    return ;
  }
  void main(){
    anslen=16;
    dfs(1,"");
    cout<<(anslen==16?"Impossible":ans)<<'\n';   
    return ;
  }
}
void solve(){
  cin>>n>>k>>s; 
  if(c>=4 && c<=6) solveall0::main(); 
  else solvebl::main();
  return ;
}
int main(){
  freopen("string.in","r",stdin);
  freopen("string.out","w",stdout);
  ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
  cin>>c>>t;
  while(t--) solve();
  return 0;
}