#include<bits/stdc++.h>
using namespace std;

const int N=250;
int n,m,a[N],b[N];
void solve(){
  cin>>n>>m;
  for(int i=1;i<=n;i++) cin>>a[i];
  for(int i=1;i<=m;i++) cin>>b[i];
  int k=n-m;
  if(k==0){
    bool flag=1;
    for(int i=1;i<=n;i++) flag&=(a[i]==b[i]);
    if(!flag) cout<<"No\n";
    else cout<<"Yes\n\n";
    return;
  }
  for(int st=0;st<(1<<k);st++){
    deque<int> q;
    for(int i=1;i<=n;i++) q.push_back(a[i]);
    for(int i=1;i<=k;i++){
      if(st>>(i-1)&1){
        int x=q.front();q.pop_front();
        int y=q.front();q.pop_front();
        q.push_back(x^y);
      }
      else{
        int x=q.back();q.pop_back();
        int y=q.back();q.pop_back();
        q.push_front(x^y);
      }
    }
    bool flag=1;
    for(int i=1;i<=m;i++){
      flag&=(q.front()==b[i]);
      q.pop_front();
    }
    if(flag){
      cout<<"Yes\n";
      for(int i=1;i<=k;i++) cout<<(2-(st>>(i-1)&1))<<' ';
      cout<<endl;
      return;
    }
  }
  cout<<"No\n";
} 
void solve1(){
  cin>>n>>m;
  for(int i=1;i<=n;i++) cin>>a[i];
  for(int i=1;i<=m;i++) cin>>b[i];
  int num=0;
  for(int i=1;i<=n;i++) num^=a[i];
  if(num==b[1]){
    cout<<"Yes\n";
    for(int i=1;i<n;i++) cout<<1<<" ";
    cout<<endl;
  }
  else cout<<"No\n";
}
void clear(){

}
int main(){
  cin.tie(0)->ios::sync_with_stdio(0);
  freopen("night.in","r",stdin);
  freopen("night.out","w",stdout);
  int C,T;cin>>C>>T;
  while(T--){
    if(C==3) solve1();
    else solve();
    clear();
  }
  return 0;
}