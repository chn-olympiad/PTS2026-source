#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int N=500;
int d[N+5],jz[N+5][N+5],ans,cs[N+5],bs,C;
void init(int c, int t) {C=c;
    return;
}
//vector<int>qp[N+5];
vector<int>st;
void inline gx(int n){
  bs--;
  for(int i=1;i<=n;i++)
  for(int j=i+1;j<=n;j++)
  if(cs[i]&&cs[j])jz[i][j]^=1;
  st.clear();
  for(int i=1;i<=n;i++)if(cs[i])st.emplace_back(i);
  invert(st);
}
void inline dfs(int nw,int z,int n,int k){
  if(nw==n+1){
  if(bs<=0||z!=k)return;
  int cnt=0;
  for(int i=1;i<=n;i++)
  for(int j=i+1;j<=n;j++)
  if(cs[i]&&cs[j])cnt+=jz[i][j];
  int tj=0;
  for(int i=1;i<=n;i++)
  for(int j=i+1;j<=n;j++)
  tj+=jz[i][j];
  if(cnt<k*(k-1)/2||ans-tj<=k*(k-1)/4&&ans!=tj)gx(n);
  return;
  }
  cs[nw]=0;
  if(n-nw>=k-z)dfs(nw+1,z,n,k);
  cs[nw]=1;
  if(z<k)dfs(nw+1,z+1,n,k);
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    memset(d,0,sizeof(d));
    memset(jz,0,sizeof(jz));
    ans=0;
    //for(int i=1;i<=n;i++)qp[i].clear();
    
    int nw=k*(k-1)/2,mx=0,qwq=0;
    if(k%2==0)mx=n*(n-1)/2;
    else {
    int al=0;
    for(int i:u)d[i]++;
    for(int i:v)d[i]++;
    for(int i=1;i<=n;i++)
    {if(d[i]%2!=(n-1)%2)al++;}//cerr<<i<<" "<<d[i]<<"\n";}
    mx=n*(n-1)/2-al/2;qwq=al;
    }
    if(nw&1)report(mx),ans=mx;
    else if(k%2==0)report(mx-((mx&1)!=(m&1))),ans=mx-((mx&1)!=(m&1));
    else if((mx&1)!=(m&1)){if(qwq==0)report(mx-3),ans=mx-3;else report(mx-1),ans=mx-1;}
    else report(mx),ans=mx;
    
    if(k==2){
    for(int i=0;i<m;i++)
    jz[u[i]][v[i]]=jz[v[i]][u[i]]=1;     
    for(int i=1;i<=n;i++)
    for(int j=i+1;j<=n;j++)
    if(jz[i][j]==0){st.clear();st.emplace_back(i);st.emplace_back(j);invert(st);}
    }
    else
    if(k==3){
    for(int i=0;i<m;i++)
    jz[u[i]][v[i]]=jz[v[i]][u[i]]=1;     
    for(int i=2;i<=n;i++)
    for(int j=i+1;j<=n;j++)
    if(jz[i][j]==0){st.clear();
    st.emplace_back(i);st.emplace_back(j);st.emplace_back(1);invert(st);jz[1][i]^=1,jz[1][j]^=1;}
    int ls=-1;
    for(int j=2;j<=n;j++)
    if(jz[1][j]==0){if(ls==-1)ls=j;else {st.clear();
    st.emplace_back(ls);st.emplace_back(j);st.emplace_back(1);invert(st);ls=-1;}}
    }
    else if(C<=4){
    int id=10;bs=p;
    if(n<=18)
    while(id){id--;dfs(1,0,n,k);}
    }
    /*
    for(int i=0;i<m;i++)
    jz[u[i]][v[i]]=jz[v[i]][u[i]]=1;
    for(int i=1;i<=n-k;i++){
    int ls=-1;
    for(int j=i+1;j<=n;j++)
    if(jz[i][j]==0){if(ls==-1)ls=j;else {jz[ls][j]^=1;ls=-1;}}
    ans+=n-i;
    if(ls!=-1){ans--;}
    }
    int al=0;
    for(int i=n-k+1;i<=n;i++)
    for(int j=i+1;j<=n;j++)
    al+=jz[i][j];
    ans+=max(al,k*(k-1)/2-al);
    if(k==2)report(n*(n-1)/2);
    else
    report(ans);
    */
}
