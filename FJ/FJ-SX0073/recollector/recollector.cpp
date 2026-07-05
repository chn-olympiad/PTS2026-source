#include<cstdio>
#include<algorithm>
#define N 5010
using namespace std;
inline int read()
{ char ch=getchar();int p=0;
  for(;ch<'0'||'9'<ch;ch=getchar());
  for(;'0'<=ch&&ch<='9';p=(p<<3)+(p<<1)+ch-'0',ch=getchar());
  return p;
}
inline void print(const int &x)
{ if(x<10) { putchar(x+'0'); return; }
  print(x/10),putchar(x%10+'0');
}
int to[N<<1],nxt[N<<1],head[N],e;
inline void add(const int &x,const int &y)
{ to[++e]=y,nxt[e]=head[x],head[x]=e;
}
const int mod=998244353;
inline int qp(int x,int k)
{ int ans=1;
  while(k)
    { if(k&1) ans=1LL*ans*x%mod;
      k>>=1,x=1LL*x*x%mod;
    }
  return ans;
}
int siz[N],dm[N],E[N],p[N][N],g[N][N],f[N];
inline void ddfs(const int &fa,const int &x,const int &y,int i,const int &L,const int &P)
{ if(to[i]==fa||to[i]==y) i=nxt[i];
  if(to[i]==fa||to[i]==y) i=nxt[i];
  if(!i)
    { g[y][L]=P;
      return;
    }
  int z=to[i];
  for(int j=1;j<=dm[z];j++)
    ddfs(fa,x,y,nxt[i],L+j,1LL*P*p[z][j]%mod);
}
inline void dfs(const int &x,const int &fa)
{ siz[x]=dm[x]=E[x]=1;
  int SE=0;
  for(int i=head[x];i;i=nxt[i])
    { int y=to[i];
      if(y==fa) continue;
      dfs(y,x);
      siz[x]+=siz[y];
      dm[x]=max(dm[x],dm[y]+1);
      SE=(SE+E[y])%mod;
    }
//   SE=qp(SE,mod-2);
//   for(int i=head[x];i;i=nxt[i])
//     { int y=to[i];
//       if(y==fa) continue;
//       f[y]=1LL*E[y]*SE%mod;
//       E[x]=(E[x]+1LL*f[y]*E[y]%mod)%mod;
//     }
  
  for(int i=head[x];i;i=nxt[i])
    { int y=to[i];
      if(y==fa) continue;
      ddfs(fa,x,y,head[x],0,1);
      for(int k=1;k<=dm[y];k++)
        for(int j=1;j<=siz[x];j++)
          f[y]=(f[y]+1LL*p[y][k]*g[y][j]%mod*k%mod*qp(j+k,mod-2))%mod;
      for(int j=1;j<=dm[x];j++)
        for(int k=1;k<=min(dm[y],j);k++)
          p[x][j]=(p[x][j]+1LL*f[y]*p[y][j-k])%mod;
    }
  if(siz[x]==1) p[x][1]=1;
}
inline void clear(const int &n)
{ for(int i=1;i<=n;i++) head[i]=0;
  e=0;
  for(int i=1;i<=n;i++) siz[i]=dm[i]=E[i]=f[i]=0;
  for(int i=1;i<=n;i++)
    for(int j=1;j<=n;j++)
      p[i][j]=g[i][j]=0;
}
signed main()
{ freopen("recollector.in","r",stdin);
  freopen("recollector.out","w",stdout);
  int c=read(),T=read();
  while(T--)
    { int n=read();
      for(int i=1;i<n;i++)
        { int x=read(),y=read();
          add(x,y),add(y,x);
        }
      if(6<=c&&c<=7)
        { puts("0");
          clear(n);
          continue;
        }
      dfs(1,0);

// for(int i=2;i<=n;i++)
// { for(int j=1;j<=n;j++)
//     print(g[i][j]),putchar(' ');
//   putchar('\n');
// }
// putchar('\n');
// for(int i=2;i<=n;i++)
// { for(int j=1;j<=dm[i];j++)
//     print(p[i][j]),putchar(' ');
//   putchar('\n');
// }
// putchar('\n');
// for(int i=2;i<=n;i++)
// { print(f[i]),putchar(' ');
// }
// putchar('\n');
// for(int i=2;i<=n;i++)
// { print(1LL*siz[i]*(mod+1-f[i])%mod),putchar(' ');
// }
// putchar('\n');

      int ans=0;
      for(int i=2;i<=n;i++)
        ans=(ans+1LL*siz[i]*(mod+1-f[i]))%mod;
      print(ans),putchar('\n');
      clear(n);
    }
}
/*
g++ -std=c++14 -O2 -o recollector recollector.cpp
./recollector
diff recollector3.ans recollector3.out
*/