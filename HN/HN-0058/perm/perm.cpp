#include "perm.h"
int Ccc,d[15][15],N;
void init(int c, int t) {
  Ccc=c;
  return;
}
std::vector<int> h(15);
std::vector<int> ans(15);
bool Flag,f[15],v[15];
bool C(){
  for(int i=0;i<N;i++){
    for(int j=0;j<=N;j++) v[j]=0;
    for(int j=i;j<N;j++){
      v[h[j]]=1;
      if(v[d[i][j]]) return false;
      for(int k=0;k<d[i][j];k++){
        if(!v[k]) return false;
      }
    }
  }
  return true;
}
void T(int x){
  if(Flag) return;
  if(x==N-1){
    if(C()){
      Flag=1;
      for(int i=0;i<N;i++) ans[i]=h[i];
    }
    return;
  }
  for(int i=0;i<10;i++){
    if(f[i]) continue;
    h[x+1]=i,f[i]=1;
    T(x+1),f[i]=0;
    if(Flag) break;
  }
}
std::vector<int> perm(int n) {
  N=n;
  std::vector<int> q(n);
  int ex=0;
  if(Ccc==11||Ccc==12){
    for(int i=n-2,lst=n;i>=0;i--){
      int z=query(0,i);
      q[i+1]=z,lst=z;
      if(z==0){
        ex=i+1;
        break;
      }
      if(i==0) q[0]=0;
    }
    for(int i=1;i<=ex;i++){
      int z=query(i,n-1);
      q[i-1]=z;
    }
    return q;
  }else{
    for(int l=0;l<=n-1;l++){
      for(int r=l;r<=n-1;r++){
        d[l][r]=query(l,r);
      }
    }
    Flag=0;
    for(int i=0;i<=n;i++) f[i]=0;
    T(-1);
    for(int i=0;i<n;i++) q[i]=ans[i];  
    return q;
  }
}
