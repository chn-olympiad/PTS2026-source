#include <bits/stdc++.h>
#include "starmap.h"
#define rep(i,n) for(int i=0,del##i##verme=int(n);i<del##i##verme;++i)
#define rep1(i,n) for(int i=1,parano##i##a=int(n);i<=parano##i##a;++i)
#define per(i,n) for(int i=int(n)-1;i>=0;--i)
#define per1(i,n) for(int i=int(n);i>=1;--i)
#define pb push_back
#define mp make_pair
#define fi first
#define se second
#define y0 LingLuo
#define y1 VividCycle
typedef long long ll;
typedef unsigned long long ull;
typedef long double ldb;
const ll mod1=998244353;
const ll mod2=1000000007;
using namespace std;

void init(int c, int t) {
    return;
}
void report(int c);
void invert(std::vector<int> s);
void Report_MatrixGroup(int n,int c)
{
    report(n*(n-1)/2-c);
   // cout<<"ans = "<<n*(n-1)/2-c<<endl;
}
vector<int> res;// to invert
int p;
void Invert_MatrixGroup()
{
    if(p<=0)
    {
        return ;
    }
   // for(int x:res)cout<<x;
  //  cout<<"!"<<endl;
    invert(res);--p;
}
bool flag[505][505];
bool iv[505][505];
int n,m,k;
void chk(int c,int d)
{
    if(c>d) swap(c,d);
    if(d<=k)
    {
        res[c-1]=n-1;res[d-1]=n;Invert_MatrixGroup();
        res[c-1]=c;res[d-1]=d;
    }
    else if(c<=k)
    {
        res[c-1]=(n-1)^n^d;Invert_MatrixGroup();
        res[c-1]=c;
    }
    else
    {
        Invert_MatrixGroup();
    }
}
vector<int> qwq;
int deg[505];
void starmap(int N, int M, int K, int P, std::vector<int> U1, std::vector<int> V1)
{
    n=N;m=M;k=K;p=P;
    rep1(i,n) rep1(j,n) flag[i][j]=(i!=j);
    rep(i,m)
    {
        flag[U1[i]][V1[i]]=!flag[U1[i]][V1[i]];
        flag[V1[i]][U1[i]]=!flag[V1[i]][U1[i]];
    }
    m=n*(n-1)/2-m;
    qwq.clear();
    rep1(i,n)
    {
        deg[i]=0;
        rep1(j,n) if(flag[i][j]) deg[i]^=1;
    }
    rep1(i,n) if(deg[i]) qwq.pb(i);
    if(k%4==2)
    {
        Report_MatrixGroup(n,0);
    }
    else if(k%4==3)
    {
        Report_MatrixGroup(n,int(qwq.size())/2);
        rep(i,qwq.size()/2)
        {
            int x=qwq[i*2],y=qwq[i*2+1];
            flag[x][y]=!flag[x][y];
            flag[y][x]=!flag[y][x];
        }
    }
    else if(k%4==0)
    {
        Report_MatrixGroup(n,m&1);
        if(m&1)
        {
            flag[1][2]=!flag[1][2];
            flag[2][1]=!flag[2][1];
        }
    }
    else if(k%4==1)
    {
        int ret=int(qwq.size()/2);
      //  cout<<"m = "<<m<<" ret = "<<ret<<endl;
        if((ret&1)==(m&1))
        {
            Report_MatrixGroup(n,ret);
            rep(i,qwq.size()/2)
            {
                int x=qwq[i*2],y=qwq[i*2+1];
                flag[x][y]=!flag[x][y];
                flag[y][x]=!flag[y][x];
            }
        }
        else if(qwq.empty())
        {
            Report_MatrixGroup(n,3);
            flag[1][2]=!flag[1][2];
            flag[2][1]=!flag[2][1];
            flag[1][3]=!flag[1][3];
            flag[3][1]=!flag[3][1];
            flag[3][2]=!flag[3][2];
            flag[2][3]=!flag[2][3];
        }
        else
        {
            Report_MatrixGroup(n,ret+1);
            rep(i,qwq.size()/2)
            {
                int x=qwq[i*2],y=qwq[i*2+1];
                if(i==0)
                {
                    int z=1;
                    if(x+y==3) z=3;
                    else if(x==1||y==1) z=2;
                    flag[x][z]=!flag[x][z];
                    flag[z][x]=!flag[z][x];
                    flag[y][z]=!flag[y][z];
                    flag[z][y]=!flag[z][y];
                }
                else
                {
                    flag[x][y]=!flag[x][y];
                    flag[y][x]=!flag[y][x];
                }
            }
         //   rep1(i,n) rep1(j,n) cout<<flag[i][j]<<" \n"[j==n];
        }
    }
    if(k==2)
    {
        res=vector<int>(2,0);
        rep1(i,n) rep1(j,i-1) if(flag[i][j])
        {
            res[0]=i;res[1]=j;Invert_MatrixGroup();
        }
        return ;
    }
  //  cout<<"?! qwq"<<endl;
    while(n>k+2)
    {
        int y=0;
        rep1(i,n-1) if(flag[i][n]) y^=1;
       // cout<<"---1"<<endl;
        if(y)
        {
            res.clear();res.reserve(k);
            rep1(i,n-1) if(flag[i][n]&&int(res.size())<k-1) res.pb(i);
            rep1(i,n-1) if((!flag[i][n])&&int(res.size())<k-1) res.pb(i);
            res.pb(n);
            Invert_MatrixGroup();
            rep(i,k) rep(j,i)
            {
                flag[res[i]][res[j]]=(flag[res[j]][res[i]]=!flag[res[j]][res[i]]);
            }
        }
        qwq.clear();
        rep1(i,n-1) if(flag[i][n]) qwq.pb(i);
      //  cout<<"---2"<<endl;
        rep(_,qwq.size()/2)
        {
            int a=qwq[_*2],b=qwq[_*2+1];
            res.clear();res.reserve(k);
            rep1(i,n-1)
            {
                if(i!=a&&i!=b) res.pb(i);
                if(int(res.size())==k-2) break;
            }
            res.pb(n);
            for(int x:res)
            {
                flag[x][a]=(flag[a][x]=!flag[a][x]);
                flag[x][b]=(flag[b][x]=!flag[b][x]);
            }
            res.pb(a);Invert_MatrixGroup();
            res.back()=b;Invert_MatrixGroup();
        }
      //  cout<<"---3"<<endl;
        --n;
    }
   // cout<<".qqaq"<<endl;
    rep1(i,n) rep1(j,n) iv[i][j]=false;
    m=0;rep1(i,n) rep1(j,i-1) if(flag[i][j]) m^=1;
    if(m)
    {
        iv[n-1][n]=iv[n][n-1]=true;
        rep1(i,n-2) rep1(j,i-1) flag[i][j]=(flag[j][i]=!flag[i][j]);
    }
    qwq.clear();
    rep1(i,n)
    {
        int d=0;
        rep1(j,n) if(flag[i][j]) d^=1;
        if(d) qwq.pb(i);
    }
    rep(i,qwq.size()/2)
    {
        int x=qwq[i*2],y=qwq[i*2+1];
        int z=1;if(x+y==3)z=3;else if(x==1||y==1)z=2;
        iv[x][z]=(iv[z][x]=!iv[z][x]);
        iv[y][z]=(iv[z][y]=!iv[z][y]);
    //   cout<<x<<" "<<y<<" ; "<<z<<endl;
        rep1(j,n) if(j!=x&&j!=y&&j!=z)
        {
            flag[j][x]=(flag[x][j]=!flag[x][j]);
            flag[j][y]=(flag[y][j]=!flag[y][j]);
        }
    }
    for(int i=n;i>=4;--i)
    {
        qwq.clear();
        rep1(j,i) if(flag[i][j]) qwq.pb(j);
        rep(j,qwq.size()/2)
        {
            int x=qwq[j*2],y=qwq[j*2+1];
            int z=1;while(z==x||z==y||z==i) ++z;
            iv[i][x]=(iv[x][i]=!iv[x][i]);
            iv[i][y]=(iv[y][i]=!iv[y][i]);
            iv[z][x]=(iv[x][z]=!iv[x][z]);
            iv[z][y]=(iv[y][z]=!iv[y][z]);
            flag[i][x]=(flag[x][i]=!flag[x][i]);
            flag[i][y]=(flag[y][i]=!flag[y][i]);
            flag[z][x]=(flag[x][z]=!flag[x][z]);
            flag[z][y]=(flag[y][z]=!flag[y][z]);
        }
    }
    res.clear();res.reserve(k);
    rep1(i,k) res.pb(i);
    rep1(i,n) rep1(j,i-1) if(iv[i][j]) chk(i,j);
    return ;
}

// ikiro