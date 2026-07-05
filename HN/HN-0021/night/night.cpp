#include<bits/stdc++.h>
using namespace std;
#define pb push_back
const int N=255;
int c,t,n,m,a[N],b[N],fg,d[N],ans[N],e[N];
deque<int>q; 
bool ck(){
  int fg=1;
  for(int i=1;i<=m;i++){
    d[i]=q.front();q.pop_front();
    if(d[i]!=b[i]) fg=0; 
  } 
  for(int i=1;i<=m;i++) q.push_back(d[i]);
  if(fg){
    return true;
  }
  return false;
}
void dfs(int x){  
  if(x==m){
    if(ck()){ 
      fg=1; 
      for(int i=1;i<=n-m;i++) ans[i]=e[i]; 
    }
    return ;
  } 
  int fi=q.front();q.pop_front();
  int se=q.front();q.pop_front();
  q.push_back(fi^se);e[n-x+1]=1;
  dfs(x-1);
  if(fg) return ; 
  q.pop_back();
  q.push_front(se),q.push_front(fi);
  int fii=q.back();q.pop_back();
  int see=q.back();q.pop_back();
  q.push_front(fii^see);e[n-x+1]=2;
  dfs(x-1);
  q.pop_front();
  q.push_back(see),q.push_back(fii),e[n-x+1]=0;
  return ;
}
void solve(){
  cin>>n>>m;
  for(int i=1;i<=n;i++) cin>>a[i];
  for(int i=1;i<=m;i++) cin>>b[i];
  if(m==1){
    int xs=0;
    for(int i=1;i<=n;i++) xs^=a[i];
    if(xs!=b[1]) cout<<"No"<<'\n';
    else{
      cout<<"Yes"<<'\n';
      for(int i=1;i<=n-1;i++) cout<<1<<" ";
      cout<<'\n';
    }
  }
  else{
    q.clear();fg=0;
    for(int i=1;i<=n;i++) q.push_back(a[i]);
    dfs(n); 
    if(fg){
      cout<<"Yes"<<'\n';
      for(int i=1;i<=n-m;i++) cout<<ans[i]<<" ";
      cout<<'\n';
    }
    else cout<<"No"<<'\n';
  }
  return ;
}
int main(){
  freopen("night.in","r",stdin);
  freopen("night.out","w",stdout);
  ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
  cin>>c>>t;
  while(t--) solve();
  return 0;
}