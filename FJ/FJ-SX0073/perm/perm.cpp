#include "perm.h"
#include<algorithm>

// #define debug

#ifdef debug
#include<iostream>
#endif
#define N 30010
#define Qq 2000010
using namespace std;
int Cc;
void init(int c, int t)
{ Cc=c;
  return;
}
struct Query
{ int l,r,v;
}Q[Qq];
int m;
bool bn[N],pp[N];
int q[N];
inline bool check(int n)
{ for(int i=1;i<=m;i++)
    { int l=Q[i].l,r=Q[i].r,v=Q[i].v;
      int mn=n;
      for(int i=0;i<l;i++) mn=min(mn,q[i]);
      for(int i=r+1;i<n;i++) mn=min(mn,q[i]);
      if(mn!=v) return false;
    }
  return true;
}
inline bool dfs0(int n,int x)
{ if(x==n) return check(n);
  for(int i=0;i<n;i++)
    { if(bn[i]) continue;
      bn[i]=true;
      q[x]=i;
      bool flag=dfs0(n,x+1);
      if(flag) return true;
      bn[i]=false;
    }
  return false;
}
int lst[N],nxt[N];
inline void solveC(int n)
{ int L0=0,R0=n-1;
  while(L0<R0)
    { int mid=(L0+R0)>>1;
      int v=query(L0,mid);
      if(v==0) L0=mid+1;
      else R0=mid;
    }
  int p0=L0;
  #ifdef debug
  cout<<"pos0="<<p0<<endl;
  #endif
  q[p0]=0,bn[0]=true,pp[p0]=true;
  int l,r,J;
  l=0,r=n-2,J=n;
  for(;r>=p0+3;r-=2)
    { int v=query(l,r);
      if(v>=J) continue;
      int vv=query(l,r+1);
      if(vv<J) q[r+2]=vv,bn[vv]=true,pp[r+2]=true,J=vv;
      if(v<J) q[r+1]=v,bn[v]=true,pp[r+1]=true,J=v;
    }
  for(r=min(r+1,n-2);r>=p0;r--)
    { int v=query(l,r);
      if(v<J) q[r+1]=v,bn[v]=true,pp[r+1]=true,J=v;
    }
  l=1,r=n-1,J=n;
  for(;l<=p0-3;l+=2)
    { int v=query(l,r);
      if(v>=J) continue;
      int vv=query(l-1,r);
      if(vv<J) q[l-2]=vv,bn[vv]=true,pp[l-2]=true,J=vv;
      if(v<J) q[l-1]=v,bn[v]=true,pp[l-1]=true,J=v;
    }
  for(l=max(l-1,1);l<=p0;l++)
    { int v=query(l,r);
      if(v<J) q[l-1]=v,bn[v]=true,pp[l-1]=true,J=v;
    }
  int FYY;
  FYY=n-1;
  for(int i=n-2;i>=0;i--)
    { if(!pp[i]) continue;
      nxt[i]=FYY,FYY=i;
    }
  FYY=0;
  for(int i=1;i<n;i++)
    { if(!pp[i]) continue;
      lst[i]=FYY,FYY=i;
    }
  #ifdef debug
  for(int i=0;i<n;i++) cout<<nxt[i]<<' ';
  cout<<endl;
  for(int i=0;i<n;i++) cout<<lst[i]<<' ';
  cout<<endl;
  #endif
  int L,R;
  if(p0==0||p0==n-1)
    if(p0==0) L=0,R=nxt[p0];
    else L=lst[p0],R=p0;
  else
    if(q[lst[p0]]<q[nxt[p0]]) L=lst[p0],R=p0;
    else L=p0,R=nxt[p0];
  int x=0;
  for(int i=L+1;i<R;i++)
    { while(bn[x]) x++;
      q[i]=x++;
    }
  #ifdef debug
  cout<<L<<','<<R<<endl;
  #endif
  while(L>0||R<n-1)
    { if(L==0||R==n-1)
        { if(L==0)
            { int l=R;
              R=nxt[R];
              for(int i=l+1;i<R;i++)
                { while(bn[x]) x++;
                  q[i]=x++;
                }
            }
          else
            { int r=L;
              L=lst[L];
              for(int i=L+1;i<r;i++)
                { while(bn[x]) x++;
                q[i]=x++;
                }
            }
          continue;
        }
      if(q[lst[L]]<q[nxt[R]])
        { int r=L;
          L=lst[L];
          for(int i=L+1;i<r;i++)
            { while(bn[x]) x++;
              q[i]=x++;
            }
        }
      else
        { int l=R;
          R=nxt[R];
          for(int i=l+1;i<R;i++)
            { while(bn[x]) x++;
              q[i]=x++;
            }
        }
      #ifdef debug
      cerr<<L<<','<<R<<endl;
      #endif
    }
  for(int i=0;i<n;i++) bn[i]=false;
  for(int i=0;i<n;i++) pp[i]=false;
}
vector<int> ans;
vector<int> perm(int n)
{ if(n<=10)
    { m=0;
      for(int l=0;l<n;l++)
        for(int r=l;r<n;r++)
          Q[++m]={l,r,query(l,r)};
      bool flag=dfs0(n,0);
      ans.clear();
      for(int i=0;i<n;i++) ans.push_back(q[i]);
      for(int i=0;i<n;i++) bn[i]=false;
      return ans;
    }
  if(9<=Cc&&Cc<=10)
    { int lst=n;
      int l=0;
      q[0]=0,bn[0]=true,pp[0]=true;
      for(int r=n-2;r>=l;r--)
        { int v=query(l,r);
          if(v<lst) q[r+1]=v,bn[v]=true,pp[r+1]=true,lst=v;
        }
      for(int i=0,j=0;i<n;i++)
        { if(pp[i]) continue;
          while(bn[j]) j++;
          q[i]=j++;
          if(j>=n) break;
        }
      for(int i=0;i<n;i++) bn[i]=false;
      for(int i=0;i<n;i++) pp[i]=false;
      ans.clear();
      for(int i=0;i<n;i++) ans.push_back(q[i]);
      return ans;
    }
  if(11<=Cc&&Cc<=12)
    { int l=1,r=n-1;
      for(;l<=r;l++)
        { int v=query(l,r);
          q[l-1]=v,bn[v]=true;
          if(v==0) break;
        }
      for(int i=0;l<=r;l++)
        { while(bn[i]) i++;
          q[l]=i++;
        }
      for(int i=0;i<n;i++) bn[i]=false;
      ans.clear();
      for(int i=0;i<n;i++) ans.push_back(q[i]);
      return ans;
    }
  if(13<=Cc&&Cc<=14)
    { solveC(n);
      ans.clear();
      for(int i=0;i<n;i++) ans.push_back(q[i]);
      return ans;
    }
  int L0=0,R0=n-1;
  while(L0<R0)
    { int mid=(L0+R0)>>1;
      int v=query(L0,mid);
      if(v==0) L0=mid+1;
      else R0=mid;
    }
  int p0=L0;
  #ifdef debug
  cout<<"pos0="<<p0<<endl;
  #endif
  q[p0]=0,bn[0]=true,pp[p0]=true;
  int l,r,J;
  l=0,J=n;
  for(int r=n-2;r>=p0;r--)
    { int v=query(l,r);
      if(v<J) q[r+1]=v,bn[v]=true,pp[r+1]=true,J=v;
    }
  r=n-1,J=n;
  for(int l=1;l<=p0;l++)
    { int v=query(l,r);
      if(v<J) q[l-1]=v,bn[v]=true,pp[l-1]=true,J=v;
    }
  int FYY;
  FYY=n-1;
  for(int i=n-2;i>=0;i--)
    { if(!pp[i]) continue;
      nxt[i]=FYY,FYY=i;
    }
  FYY=0;
  for(int i=1;i<n;i++)
    { if(!pp[i]) continue;
      lst[i]=FYY,FYY=i;
    }
  #ifdef debug
  for(int i=0;i<n;i++) cout<<nxt[i]<<' ';
  cout<<endl;
  for(int i=0;i<n;i++) cout<<lst[i]<<' ';
  cout<<endl;
  #endif
  int L,R;
  if(p0==0||p0==n-1)
    if(p0==0) L=0,R=nxt[p0];
    else L=lst[p0],R=p0;
  else
    if(q[lst[p0]]<q[nxt[p0]]) L=lst[p0],R=p0;
    else L=p0,R=nxt[p0];
  int x=0;
  for(int i=L+1;i<R;i++)
    { while(bn[x]) x++;
      q[i]=x++;
    }
  #ifdef debug
  cout<<L<<','<<R<<endl;
  #endif
  while(L>0||R<n-1)
    { if(L==0||R==n-1)
        { if(L==0)
            { int l=R;
              R=nxt[R];
              for(int i=l+1;i<R;i++)
                { while(bn[x]) x++;
                  q[i]=x++;
                }
            }
          else
            { int r=L;
              L=lst[L];
              for(int i=L+1;i<r;i++)
                { while(bn[x]) x++;
                q[i]=x++;
                }
            }
          continue;
        }
      if(q[lst[L]]<q[nxt[R]])
        { int r=L;
          L=lst[L];
          for(int i=L+1;i<r;i++)
            { while(bn[x]) x++;
              q[i]=x++;
            }
        }
      else
        { int l=R;
          R=nxt[R];
          for(int i=l+1;i<R;i++)
            { while(bn[x]) x++;
              q[i]=x++;
            }
        }
      #ifdef debug
      cerr<<L<<','<<R<<endl;
      #endif
    }
  for(int i=0;i<n;i++) bn[i]=false;
  for(int i=0;i<n;i++) pp[i]=false;
  ans.clear();
  for(int i=0;i<n;i++) ans.push_back(q[i]);
  return ans;
}
/*
cd perm
g++ -std=c++14 -O2 -o Adata Adata.cpp
time ./Adata
g++ -std=c++14 -O2 -o Bdata Bdata.cpp
time ./Bdata
g++ -std=c++14 -O2 -o Cdata Cdata.cpp
time ./Cdata
g++ -std=c++14 -O2 -o Ddata Ddata.cpp
time ./Ddata
g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
time ./perm

*/