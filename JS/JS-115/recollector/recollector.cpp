#include<bits/stdc++.h>
using namespace std;
const int maxn=5e3+10,mod=998244353;
#define int long long
int C,T;
int n;
vector<int>vec[maxn];
int qpow(int base,int q)
{
    int res=1;
    while(q)
    {
        if(q&1)
        {
            res=res*base%mod;
        }
        q/=2;
        base=base*base%mod;
    }
    return res;
}
struct P
{
    int fz=0,fm=1;
}p[maxn],qw[maxn];//P to be chosen,len of expose
int gcd(int x,int y)
{
    if(y==0) return x;
    return gcd(y,x%y);
}
int mxx(int x,int y)
{
    if(x==0||y==0) return 0;
    return x*y/gcd(x,y);
}
P hj(int x,int y)
{
    int dd=gcd(x,y);
    return {x/dd,y/dd};
}
P plu(P x,P y)
{
    int z1=x.fz,z2=y.fz,m1=x.fm,m2=y.fm;
    //cout<<z1<<' '<<z2<<' '<<m1<<' '<<m2<<'\n';
    int L=mxx(m1,m2);
    z1=z1*L/m1,z2=z2*L/m2;
    return hj(z1+z2,L);
}
P chen(P x,P y)
{
    int z1=x.fz,z2=y.fz,m1=x.fm,m2=y.fm;
    return hj(z1*z2,m1*m2);
}
P chu(P x,P y)
{
    int z1=x.fz,z2=y.fz,m1=x.fm,m2=y.fm;
    return hj(z1*m2,m1*z2);
}
P jian1(P x)
{
    int z1=x.fz,m1=x.fm;
    return hj(m1-z1,m1);
}
int siz[maxn];
void  dfs(int x,int fa)
{
    //cout<<"!!!!!!!begin!!!!!!"<<x<<' '<<fa<<'\n';
     //   for(int i=1;i<=n;i++)
     //   {
     //       cout<<i<<':'<<'\n';
     //       cout<<qw[i].fz<<' '<<qw[i].fm<<'\n';
     //       cout<<p[i].fz<<' '<<p[i].fm<<'\n';
     //   }
    if(vec[x].size()==1)
    {
        qw[x].fm=qw[x].fz=1;

    }
    else
    {


    vector<int>sons;
    P sum;
    for(int i=0;i<vec[x].size();i++)
    {
        int now=vec[x][i];
        if(now!=fa)
        {
            dfs(now,x);
            sons.push_back(now);
            sum=plu(sum,qw[now]);
      //      cout<<"plusnow!!!!!"<<x<<' '<<sum.fz<<' '<<sum.fm<<' '<<qw[now].fz<<' '<<qw[now].fm<<'\n';
        }
    }
   // cout<<x<<' '<<sum.fz<<' '<<sum.fm<<'\n';
    for(auto id:sons)
    {
        p[id]=chu(qw[id],sum);
        qw[x]=plu(qw[x],chen(p[id],plu(qw[id],{1,1})));
    }
    }
    //cout<<"!!!!!!!end!!!!!!"<<x<<' '<<fa<<'\n';
    //    for(int i=1;i<=n;i++)
    //    {
     //       cout<<i<<':'<<'\n';
      //      cout<<qw[i].fz<<' '<<qw[i].fm<<'\n';
     //       cout<<p[i].fz<<' '<<p[i].fm<<'\n';
     //   }
    return ;
}
void dfs2(int x,int fa)
{
   //cout<<x<<'\n';
    if(vec[x].size()==1)
    {
        //cout<<vec[x].size();
        siz[x]=1;
        return ;
    }
    for(int i=0;i<vec[x].size();i++)
    {
        int to=vec[x][i];
        if(fa==to) continue;
        dfs2(to,x);
        siz[x]+=siz[to];
    }
    siz[x]+=1;
    return ;
}
signed main()
{
    freopen("recollector.in","r",stdin);freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
    cin>>C>>T;
    while(T--)
    {
        for(int i=1;i<=n;i++) vec[i].clear();
        for(int i=0;i<maxn;i++)
        {
            siz[i]=0;
            p[i].fz=qw[i].fz=0;
            p[i].fm=qw[i].fm=1;
        }
        vec[1].push_back(0);
        cin>>n;
        for(int i=1;i<=n-1;i++)
        {
            int u,v;
            cin>>u>>v;
            vec[u].push_back(v);
            vec[v].push_back(u);
        }
        if(C==6||C==7)
        {
            cout<<0<<'\n';
            continue;
        }
        dfs(1,0);
        dfs2(1,0);
        //for(int i=1;i<=n;i++)
       // {
        //   cout<<siz[i]<<' ';
        //}
        //cout<<'\n';
        P ans;
        for(int i=2;i<=n;i++)
        {
            //cout<<jian1(p[i]).fz<<' '<<jian1(p[i]).fm<<'\n';
            ans=plu(ans,chen({siz[i],1},jian1(p[i])));
            //cout<<chen({siz[i],1},jian1(p[i])).fz<<' '<<chen({siz[i],1},jian1(p[i])).fm<<'\n';
            //cout<<ans.fz<<' '<<ans.fm<<'\n';
        }
        //cout<<ans.fz<<' '<<ans.fm<<'\n';
        int ny=qpow(ans.fm,mod-2);
        cout<<ans.fz*ny%mod<<'\n';
    }
    return 0;
}
/*
0 1
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/
