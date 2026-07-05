#include<cstdio>
#include<iostream>
#include<cstring>
#include<algorithm>
#include<cmath>
#include<vector>
using namespace std;
bool MED;
template<typename T>inline void read(T &x){
  x=0;int f=0;char c=getchar();
  while(c<'0'||c>'9'){if(c=='-')f=1;c=getchar();}
  while(c>='0'&&c<='9')x=(x<<1)+(x<<3)+(c^48),c=getchar();
  if(f)x=~x+1;
}
namespace solve1{
  const int N=2e5+5;
  int cnt,head[N],to[N],nxt[N];
  inline void add(int u,int v){
    nxt[++cnt]=head[u];
    to[cnt]=v,head[u]=cnt;
  }
  int n,rt,in[N];
  int stka[N],lena,stkb[N],lenb;
  
  inline int gs(int x,int y){
    if(x==rt){
      if(y==x)return 1;
      return 2;
    }
    if(y==x)return 1;
    if(y==rt)return 2;
    return 3;
  }
  
  void main(){
    read(n);
    for(int i=1;i<n;++i){
      int u,v;read(u);read(v);
      add(u,v),add(v,u);
      
      in[u]++,in[v]++;
    }
    for(int i=1;i<=n;++i)
      if(in[i]==n-1)rt=i;
    
    int q;read(q);
    while(q--){
      int s,t,ox,oy,r;
      read(s);read(t);read(ox);read(oy);read(r);
      
      lena=lenb=0;
      if(ox==0){
        stka[++lena]=s;
      }else{
        if(s==t)stka[++lena]=s;
        else{
          if(s!=rt)stka[++lena]=s;
          if(t!=rt)stka[++lena]=t;
          stka[++lena]=rt;
        }
      }
      if(oy==0){
        stkb[++lenb]=t;
      }else{
        if(s==t)stkb[++lenb]=t;
        else{
          if(s!=rt)stkb[++lenb]=s;
          if(t!=rt)stkb[++lenb]=t;
          stkb[++lenb]=rt;
        }
      }
      int res=0;
      for(int i=1;i<=lena;++i)
        for(int j=1;j<=lenb;++j)
          if(gs(stka[i],stkb[j])<=r)res++;
      printf("%d\n",res);
    }
    
    return;
  }
}
namespace solve2{
  const int N=2e5+5;
  int cnt,head[N],to[N],nxt[N];
  inline void add(int u,int v){
    nxt[++cnt]=head[u];
    to[cnt]=v,head[u]=cnt;
  }
  int n,fa[N],dep[N],siz[N],son[N],top[N];
  void dfs1(int u,int f){
    fa[u]=f,dep[u]=dep[f]+1,siz[u]=1,son[u]=0;
    for(int i=head[u];i;i=nxt[i]){
      int v=to[i];if(v==f)continue;
      dfs1(v,u);siz[u]+=siz[v];
      if(son[u]==0||siz[v]>siz[son[u]])son[u]=v;
    }
  }
  void dfs2(int u,int t){
    top[u]=t;
    if(son[u]==0)return;
    dfs2(son[u],t);
    for(int i=head[u];i;i=nxt[i]){
      int v=to[i];if(v==fa[u]||v==son[u])continue;
      dfs2(v,v);
    }
  }
  inline int lca(int u,int v){
    while(top[u]!=top[v]){
      if(dep[top[u]]<dep[top[v]])swap(u,v);
      u=fa[top[u]];
    }
    if(dep[u]<dep[v])swap(u,v);
    return v;
  }
  inline int dis(int u,int v){
    int l=lca(u,v);
    return dep[u]+dep[v]-2*dep[l];
  }
  void main(){
    read(n);
    for(int i=1;i<n;++i){
      int u,v;read(u);read(v);
      add(u,v),add(v,u);
    }
    dfs1(1,0),dfs2(1,1);
    
    int q;read(q);
    while(q--){
      int s,t,ox,oy,r;
      read(s);read(t);read(ox);read(oy);read(r);
      
      if(ox&&oy){
        printf("%d\n",dis(s,t)+1);
      }else if(ox||oy){
        printf("1\n");
      }else{
        if(s==t)printf("1\n");
        else printf("0\n");
      }
    }
    
    return;
  }
}
namespace solve3{
  const int N=2e5+5;
  int cnt,head[N],to[N],nxt[N];
  inline void add(int u,int v){
    nxt[++cnt]=head[u];
    to[cnt]=v,head[u]=cnt;
  }
  int f[2005][2005],n,fa[N],dep[N];
  int stka[N],lena,stkb[N],lenb,ord[N];
  vector<int> vec[N<<1],nod[N<<1];
  void dfs(int u,int fat){
    fa[u]=fat,dep[u]=dep[fat]+1;
    for(int i=head[u];i;i=nxt[i]){
      int v=to[i];if(v==fa[u])continue;
      dfs(v,u);
      for(int x:nod[v])vec[u].push_back(x);
      for(int x:nod[v])nod[u].push_back(x);
    }
    nod[u].push_back(u);
  }
  int cmp(int a,int b){
    
    if(a==0&&b==0)return 0;
    if(a==0)return -1;
    if(b==0)return 1;
    
    sort(vec[a].begin(),vec[a].end(),[](const int&a,const int&b){return (cmp(a,b)==1);});
    sort(vec[b].begin(),vec[b].end(),[](const int&a,const int&b){return (cmp(a,b)==1);});
    
    int len=min((int)vec[a].size(),(int)vec[b].size());
    for(int i=0;i<len;++i){
      int x=vec[a][i],y=vec[b][i];
      int t=cmp(x,y);
      if(t==1)return 1;
      if(t==-1)return -1;
    }
    if((int)vec[a].size()>(int)vec[b].size())return 1;
    if((int)vec[b].size()>(int)vec[a].size())return -1;
    return 0;
  }
  void main(){
    read(n);
    for(int i=1;i<n;++i){
      int u,v;read(u);read(v);
      add(u,v),add(v,u);
    }
    
    for(int x=1;x<=n;++x){
      for(int i=1;i<=n;++i)
        nod[i].clear(),vec[i].clear(),ord[i]=i;
      for(int i=1;i<=n;++i)
        dep[i]=0,fa[i]=0;
      dfs(x,0);
      
      for(int y=1;y<=n;++y){
        f[x][y]=1;
        for(int z=1;z<=n;++z)
          if(cmp(z,y)==1)f[x][y]++;
      }
    }
    
    int q;read(q);
    while(q--){
      int s,t,ox,oy,r;
      read(s);read(t);read(ox);read(oy);read(r);
      lena=lenb=0;
      if(ox==0){
        stka[++lena]=s;
      }else{
        int u=s,v=t;
        while(u!=v){
          if(dep[u]<dep[v])swap(u,v);
          stka[++lena]=u,u=fa[u];
        }
        stka[++lena]=u;
      }
      if(oy==0){
        stkb[++lenb]=t;
      }else{
        int u=s,v=t;
        while(u!=v){
          if(dep[u]<dep[v])swap(u,v);
          stkb[++lenb]=u,u=fa[u];
        }
        stkb[++lenb]=u;
      }
      int res=0;
      for(int i=1;i<=lena;++i)for(int j=1;j<=lenb;++j)
        if(f[stka[i]][stkb[j]]<=r)res++;
      printf("%d\n",res);
    }
    
    return;
  }
}
bool MST;
int main(){
//  fprintf(stderr,"%.3lf MB\n",(&MED-&MST)/1048576.0);
  
//  freopen("industry11.in","r",stdin);
  
  freopen("industry.in","r",stdin);
  freopen("industry.out","w",stdout);
  
  int C;read(C);
  
  if(C==1){
    solve1::main();
    return 0;
  }
  
  if(C==2){
    solve2::main();
    return 0;
  }
  
  solve3::main();
  
  return 0;
}
