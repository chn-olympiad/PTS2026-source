#include<bits/stdc++.h>
using namespace std;
const int kMaxN=1e5+5;
int Ccc,n,m,d[kMaxN];
vector<int> s[kMaxN];
bool flag;
void F(int x,int fa,int ed){
  if(flag) return;
  d[x]=d[fa]+1;
  if(x==ed){
    flag=1;
    return;
  }
  for(int i:s[x]){
    if(i!=fa) F(i,x,ed);
  }
}
void Sol(int S,int T,int ox,int oy,int r){
  int totx=0,toty=0;
  for(int i=1;i<=n;i++) d[i]=0;
  flag=0;
  F(S,0,T);
  totx=(ox==0?1:d[T]);
  toty=(oy==0?1:d[T]);
  cout<<min(totx,toty)<<'\n';
}
int main(){
  ios::sync_with_stdio(0),cin.tie(0);
  freopen("industry.in","r",stdin);
  freopen("industry.out","w",stdout);
  cin>>Ccc>>n;
  for(int i=1,u,v;i<n;i++){
    cin>>u>>v;
    s[u].push_back(v);
    s[v].push_back(u);
  }
  cin>>m;
  for(int S,T,ox,oy,r;m;m--){
    cin>>S>>T>>ox>>oy>>r;
    Sol(S,T,ox,oy,r);
  }
  return 0;
}