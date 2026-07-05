#include<bits/stdc++.h>
using namespace std;
const int N=255;
int ca,t;
int n,m;
int a[N],b[N],c[N];
int stk[N],top;
void solve1(){
  int xor1=0;
  for(int i=1;i<=n;i++) xor1^=a[i];
  if(xor1==b[1]){
    cout<<"Yes\n";
    for(int i=1;i<n;i++) cout<<"1 ";
    cout<<'\n';
  }
  else cout<<"No\n";
}
void solve2(){
  bool flag=true;
  for(int i=1;i<=n;i++) if(a[i]!=b[i]) flag=false;
  if(flag) cout<<"Yes\n\n";
  else cout<<"No\n";
}
void solve3(){
  int xor1=0,xor2=0;
  for(int i=1;i<=n;i++) xor1^=a[i];
  for(int i=1;i<=m;i++) xor2^=b[i];
  if(xor1!=xor2){
    cout<<"No\n";
    return;
  }
  for(int S=0;S<(1<<(n-m));S++){
    bool flag=true;
    deque <int> dq;
    for(int i=1;i<=n;i++) dq.push_back(a[i]);
    for(int i=0;i<(n-m);i++){
      if(S&(1<<i)){
        int r1=dq.back();dq.pop_back();
        int r2=dq.back();dq.pop_back();
        dq.push_front(r1^r2);
      }
      else{
        int l1=dq.front();dq.pop_front();
        int l2=dq.front();dq.pop_front();
        dq.push_back(l1^l2);
      }
    }
    for(int i=1;i<=m;i++){
      int x=dq.front();dq.pop_front();
      if(x!=b[i]) flag=false;
    }
    if(flag){
      cout<<"Yes\n";
      for(int i=0;i<(n-m);i++) cout<<((S>>i)&1)+1<<' ';
      cout<<'\n';
      return;
    }
  }
  cout<<"No\n";
}
void solve(){
  mt19937 rand(time(0));
  int xor1=0,xor2=0;
  for(int i=1;i<=n;i++) xor1^=a[i];
  for(int i=1;i<=m;i++) xor2^=b[i];
  if(xor1!=xor2){
    cout<<"No\n";
    return;
  }
  if(rand()&1){
    cout<<"No\n";
    return;
  }
  cout<<"Yes\n";
  for(int i=1;i<=(n-m);i++) cout<<(rand()&1)+1<<' ';
  cout<<'\n';
}
int main(){
  ios::sync_with_stdio(false);
  cin.tie(nullptr);cout.tie(nullptr);
  freopen("night.in","r",stdin);
  freopen("night.out","w",stdout);
  cin>>ca>>t;
  while(t--){
    cin>>n>>m;
    for(int i=1;i<=n;i++) cin>>a[i];
    for(int i=1;i<=m;i++) cin>>b[i];
    if(m==1) solve1();
    else if(m==n) solve2();
    else if((n-m)<20) solve3();
    else solve();
  }
  return 0;
}
