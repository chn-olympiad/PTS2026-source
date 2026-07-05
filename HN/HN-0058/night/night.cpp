#include<bits/stdc++.h>
using namespace std;
const int kMaxN=1060;
int Ccc,t,n,m,a[kMaxN],b[kMaxN],z[kMaxN],w[kMaxN],ans[kMaxN],top;
bool Flag;
bool Ck(int l,int r){
  for(int i=l,j=1;i<=r;i++,j++){
    if(z[i]!=b[j]) return false;
  }
  return true;
}
void F(int x,int l,int r){
  if(x==n-m){
    if(Ck(l,r)){
      Flag=1;
      for(int i=1;i<=x;i++) ans[i]=w[i];
    }
    return;
  }
  if(l==r) return;
  int p[7];
  p[0]=z[l-1],p[1]=z[l],p[2]=z[l+1],p[3]=z[r-1],p[4]=z[r],p[5]=z[r+1];
  z[r+1]=p[1]^p[2];
  w[x+1]=1;
  F(x+1,l+2,r+1);
  z[l-1]=p[3]^p[4];
  w[x+1]=2;
  F(x+1,l-1,r-2);
  z[l-1]=p[0],z[l]=p[1],z[l+1]=p[2],z[r-1]=p[3],z[r]=p[4],z[r+1]=p[5];
}
int main(){
  ios::sync_with_stdio(0),cin.tie(0);
  freopen("night.in","r",stdin);
  freopen("night.out","w",stdout);
  for(cin>>Ccc>>t;t;t--){
    cin>>n>>m;
    Flag=0;
    for(int i=n+1;i<=n+n;i++){
      cin>>a[i];
      z[i]=a[i];
    }
    for(int i=1;i<=m;i++){
      cin>>b[i];
    }
    if(n<=1||n<m){
      cout<<"No\n";
      continue;
    }
    F(0,1+n,n+n);
    if(Flag){
      cout<<"Yes\n";
      for(int i=1;i<=n-m;i++){
        cout<<ans[i]<<" ";
      }
      cout<<'\n';
    }else{
      cout<<"No\n";
    }
  }
  return 0;
}