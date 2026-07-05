#include<bits/stdc++.h>
using namespace std;
const int N=1e5;
int c,n,d[N+5],u,v,m,s,t,r,ox,oy,dep[N+5],f[N+5][20];
vector<int>qp[N+5];
int inline lca(int x,int y){
  if(dep[x]<dep[y])swap(x,y);
  for(int i=19;i>=0;i--)if(dep[f[x][i]]>=dep[y])x=f[x][i];
  if(x==y)return x;
  for(int i=19;i>=0;i--)if(f[x][i]!=f[y][i])x=f[x][i],y=f[y][i];
  return f[x][0];
}
void inline dfs(int x,int y){
  f[x][0]=y;
  for(int i=1;i<=19;i++)f[x][i]=f[f[x][i-1]][i-1];
  dep[x]=dep[y]+1;
  for(int i:qp[x]){
  if(i!=y)dfs(i,x);
  }
}
struct no{
  int p[2005],sz;
  friend bool operator<(no a,no b){
  for(int i=1;i<=min(a.sz,b.sz);i++)
  if(a.p[i]>b.p[i])return 1;
  else if(a.p[i]<b.p[i])return 0;
  if(a.sz<b.sz)return 0;
  return 1;
  }
}an[2005];
vector<no> son;
void inline dfs2(int x,int y){
  //cout<<x<<" "<<y<<endl;
  an[x].sz=1;an[x].p[1]=1;
  dep[x]=dep[y]+1;
  for(int i:qp[x]){
  if(i!=y)dfs2(i,x),an[x].sz+=an[i].sz;
  }
  son.clear();
  for(int i:qp[x]){
  if(i==y)continue;
  son.emplace_back(an[i]);
  }
  sort(son.begin(),son.end());
  int nw=2;
  for(no i:son){
  for(int j=1;j<=i.sz;j++)
  {an[x].p[nw]=i.p[j]+1;nw++;}
  }
}
int inline dis(int x,int y){
  return dep[x]+dep[y]-2*dep[lca(x,y)]+1;
}  
int mx=0,rt=0;
int inline js(int x,int y){
  if(x==rt)return 1;
  if(y==rt)return 1;
  return x==y;
}
void inline gt(int x,int y,int xx,int yy){
  int lc=lca(x,y),cl=lca(xx,yy),ans=0;
  for(int i=x;i!=lc;i=f[i][0]){
  for(int j=yy;j!=cl;j=f[j][0])
  ans+=js(i,j);
  for(int j=xx;j!=cl;j=f[j][0])
  ans+=js(i,j);
  ans+=js(i,cl);
  }
  for(int i=y;i!=lc;i=f[i][0]){
  for(int j=yy;j!=cl;j=f[j][0])
  ans+=js(i,j);
  for(int j=xx;j!=cl;j=f[j][0])
  ans+=js(i,j);
  ans+=js(i,cl);
  }
  for(int j=yy;j!=cl;j=f[j][0])
  ans+=js(lc,j);
  for(int j=xx;j!=cl;j=f[j][0])
  ans+=js(lc,j);
  ans+=js(lc,cl);
  cout<<ans<<"\n";
}

int main(){
freopen("industry.in","r",stdin);
freopen("industry.out","w",stdout);
  ios::sync_with_stdio(false);cin.tie(0);
  cin>>c>>n;
  for(int i=1;i<n;i++){
  cin>>u>>v;
  qp[u].emplace_back(v);
  qp[v].emplace_back(u);
  d[u]++;d[v]++;
  }
  cin>>m;
  if(c==1){
  dfs(1,1);

  for(int i=1;i<=n;i++)if(d[i]>mx)mx=d[i],rt=i;
  while(m--){
  cin>>s>>t>>ox>>oy>>r;
  if(r==1){
    if(ox==0&&oy==0){if(s==t)cout<<1<<"\n";else cout<<0<<"\n";}
  else if(ox==0&&oy==1){cout<<1<<"\n";}
  else if(ox==1&&oy==0){cout<<1<<"\n";}
  else cout<<dis(s,t)<<"\n";
  }
  else if(r>2){
  if(ox==0&&oy==0){cout<<1<<"\n";}
  else if(ox==0&&oy==1){cout<<dis(s,t)<<"\n";}
  else if(ox==1&&oy==0){cout<<dis(s,t)<<"\n";}
  else cout<<dis(s,t)*dis(s,t)<<"\n";
  }
  else{
  //cout<<"hh";
  if(ox==0&&oy==0){cout<<js(s,t)<<"\n";}
  else if(ox==0&&oy==1){gt(s,s,s,t);}
  else if(ox==1&&oy==0){gt(s,t,t,t);}
  else gt(s,t,s,t);
  }
  }
  }
  else if(c==2){
  dfs(1,1);
  while(m--){
  cin>>s>>t>>ox>>oy>>r;
  if(ox==0&&oy==0){if(s==t)cout<<1<<"\n";else cout<<0<<"\n";}
  else if(ox==0&&oy==1){cout<<1<<"\n";}
  else if(ox==1&&oy==0){cout<<1<<"\n";}
  else cout<<dis(s,t)<<"\n";
  }
  }
  else {
  while(m--){
  cin>>s>>t>>ox>>oy>>r;
  dep[s]=0;dfs2(s,s);
  for(int i=1;i<=n;i++)if(an[t]<an[i])r--;
  if(r>=0)cout<<1<<"\n";
  else cout<<0<<"\n";
  }
  }
}
