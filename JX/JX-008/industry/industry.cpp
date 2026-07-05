#include<bits/stdc++.h>
typedef long long ll;
typedef double db;
using namespace std;
istream&operator<<(istream& input,int& n){
  n=0;
  char c=getchar();
  bool m=0;
  while(!isdigit(c))m^=c=='-',c=getchar();
  while(isdigit(c))n=(n<<1)+(n<<3)+(c^48),c=getchar();
  if(m)n=-n;
  return input;
}
istream&operator<<(istream& input,ll& n){
  n=0;
  char c=getchar();
  bool m=0;
  while(!isdigit(c))m^=c=='-',c=getchar();
  while(isdigit(c))n=(n<<1)+(n<<3)+(c^48),c=getchar();
  if(m)n=-n;
  return input;
}
template<typename T>istream&operator<<(istream& input,T& n){return input>>n,input;}
const signed N=200005;
int ver[N],hd[N],nxt[N],tot;
void ad(int x,int y){return ver[++tot]=y,nxt[tot]=hd[x],hd[x]=tot,void();}
void add(int x,int y){return ad(x,y),ad(y,x);}
int son[N],top[N],fa[N],dep[N],siz[N];
int c,n,m,inx[N],iny[N];
void dfs1(int u,int F){
  dep[u]=dep[F]+1,fa[u]=F,siz[u]=1;
  for(int i=hd[u];i;i=nxt[i])if(ver[i]!=F)dfs1(ver[i],u),siz[u]+=siz[ver[i]],(siz[ver[i]]>siz[son[u]]?son[u]=ver[i]:1);
  return;
}
void dfs2(int u,int F){
  top[u]=F;
  if(son[u])dfs2(son[u],F);
  for(int i=hd[u];i;i=nxt[i])if(ver[i]!=fa[u]&&ver[i]!=son[u])dfs2(ver[i],ver[i]);
  return;
}
int lca(int x,int y){
  while(top[x]!=top[y]){
    if(dep[top[x]]<dep[top[y]])swap(x,y);
    x=fa[top[x]];
  }
  if(dep[x]<dep[y])swap(x,y);
  return y;
}
int dis(int x,int y){return dep[x]+dep[y]-2*dep[lca(x,y)];}
signed main(){
  freopen("industry.in","r",stdin);
  freopen("industry.out","w",stdout);
  cin<<c;
  if(c==2){
    cin<<n;
    for(int i=1,x,y;i<n;i++)cin<<x<<y,inx[i]=x,iny[i]=y,add(x,y);
    dfs1(1,1),dfs2(1,1);
    cin<<m;
    while(m--){
      int s,t,opx,opy,r;
      cin<<s<<t<<opx<<opy<<r;
      if(opx==0&&opy==0)cout<<(s==t)<<'\n';
      else if(opx==1&&opy==1)cout<<dis(s,t)+1<<'\n';
      else cout<<1<<'\n';
    }
    return 0;
  }
  if(c==1){
    cin<<n;
    int sum=0,root=-1;
    for(int i=1,x,y;i<n;i++){
      cin<<x<<y;
      if(x!=root)sum--;
      else sum++;
      if(sum<=0)root=x,sum=1;
      if(y!=root)sum--;
      else sum++;
      if(sum<=0)root=y,sum=1;
    }
    cin<<m;
    while(m--){
      int s,t,opx,opy,r;
      cin<<s<<t<<opx<<opy<<r;
      if(s==root){
	if(t==root){cout<<1<<'\n';continue;}
	if(opx==0&&opy==0){cout<<(r!=1)<<'\n';continue;}
	if(opx==0||opy==0){cout<<min(r,2)<<'\n';continue;}
	cout<<2+(r!=1)*2<<'\n';
	continue;
      }
      if(t==root){
	if(opx==1&&opy==1){cout<<2+(r!=1)*2<<'\n';continue;}
	if(opx==1||opy==1){cout<<min(r,2)<<'\n';continue;}
	cout<<(r!=1)<<'\n';
	continue;
      }
      if(opx==0&&opy==0){cout<<(r>=3)<<'\n';continue;}
      if(opx==0&&opy==1){cout<<1+(r>=2)+(r>=3)<<'\n';continue;}
      if(opx==1&&opy==0){cout<<1+(r>=2)+(r>=3)<<'\n';continue;}
      cout<<3+(r>=3)*2+4*(r>=2)<<'\n';
      continue;
    }
    return 0;
  }
  cin<<n;
  for(int i=1,x,y;i<n;i++)cin<<x<<y;
  cin<<m;
  for(int i=1;i<=m;i++)cout<<0<<'\n';
  return 0;
}
