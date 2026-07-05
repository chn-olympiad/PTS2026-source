#include<bits/stdc++.h>
using namespace std;
const int kMaxL=6010;
int Ccc,t,n,k,len;
int d[kMaxL][210],z[kMaxL],top;
pair<int,int> lst[kMaxL][210];
string s;
char nw[kMaxL],ans[kMaxL];
bool Ck(int cd){
  bool Flag=0;
  for(int i=1;i+n-1<=cd;i++){
    bool Fn=0;
    for(int j=i,sj=1;j<=i+n-1;j++,sj++){
      if(nw[j]!=s[sj]){
        Fn=1;
        break;
      }
    }
    if(!Fn){
      Flag=1;
      break;
    }
  }
  if(!Flag) return false;
  int cnt=0;
  for(int i=1;i<=cd;i++){
    bool sm=0;
    for(int j=i,sj=1;j<=min(cd,i+n-1);j++,sj++){
      if(nw[j]=='0'&&s[sj]=='1'){
        cnt+=cd-i+1,sm=1;
        break;
      }
      if(nw[j]=='1'&&s[sj]=='0'){
        cnt+=j-i,sm=1;
        break;
      }
    }
    if(!sm) cnt+=(i+n-1<=cd?n-1:cd-i+1);
  }
  return cnt==k;
}
void F(int x){
  if(x>15||len<=x) return;
  if(x>=n){
    if(Ck(x)){
      if(len>x){
        len=x;
        for(int i=1;i<=len;i++) ans[i]=nw[i];
      }
    }
  }
  nw[x+1]='0',F(x+1);
  nw[x+1]='1',F(x+1);
}
void S2(){
  if(n*(n+1)/2-1>k||(k&&n==1)){
    cout<<"Impossible\n";
    return;
  }
  if(n==1&&!k){
    cout<<"0\n";
    return;
  }
  fill(d[0],d[kMaxL],1e9);
  d[n*(n+1)/2-1][n-1]=n;
  for(int sum=n*(n+1)/2-1;sum<=k;sum++){
    for(int j=1;j<=n-1;j++){
      if(d[sum][j]==1e9) continue;
      int nj=min(n-1,j+1);
      if(sum+nj<=k){
        int nxt=d[sum][j]+1;
        if(d[sum+nj][nj]>nxt){
          d[sum+nj][nj]=nxt, lst[sum+nj][nj]={sum,j};
        }
      }
      if(sum+1<=k){
        int nxt=d[sum][j]+2;
        if(d[sum+1][1]>nxt){
          d[sum+1][1]=nxt, lst[sum+1][1]={sum,j};
        }
      }
    }
  }
  int minn=1e9,sj=0;
  for(int j=1;j<n;j++){
    if(d[k][j]<minn) minn=d[k][j],sj=j;
  }
  top=0;
  for(int sum=k,j=sj;sum>n*(n+1)/2-1;){
    z[++top]=j;
    pair<int,int> a=lst[sum][j];
    sum=a.first,j=a.second;
    if(sum==n*(n+1)/2+1) break;
  }
  for(int i=1;i<=n;i++) nw[i]=s[i];
  len=n;
  for(int i=top;i>=1;i--){
    if(z[i]==1) nw[++len]='1',nw[++len]='0';
    if(z[i]!=1) nw[++len]='0';
  }
  for(int i=1;i<=len;i++) cout<<nw[i];
  cout<<'\n';
}
int main(){
  ios::sync_with_stdio(0),cin.tie(0);
  freopen("string.in","r",stdin);
  freopen("string.out","w",stdout);
  for(cin>>Ccc>>t;t;t--){
    cin>>n>>k>>s;
    s=" "+s,len=1e9;
    if(n<=15&&Ccc<=3){
      F(0);
      if(len==1e9){
        cout<<"Impossible\n";
      }else{
        for(int i=1;i<=len;i++) cout<<ans[i];
        cout<<'\n';
      }
      continue;
    }
    S2();
  }
  return 0;
}