#include<bits/stdc++.h>
#define int long long
#define mod 998244353ll
using namespace std;
int c,t;
int n;
vector<int>a[5010];
int son[5010],fat[5010];
bool is[5010];
void pre(int x,int fa)
{
    fat[x]=fa;
    for(auto it:a[x])
    {
        if(it==fa) continue;
        pre(it,x);
    }
}
int qpow(int x,int y)
{
    if(y==0) return 1;
    if(y==1) return x;
    int basic=qpow(x,y>>1);
    return basic*basic%mod*qpow(x,y&1)%mod;
}
int len[5010];
int e=1;
void chk(int x,int fa)
{
    len[x]=1;
    if(son[x]) chk(son[x],x),len[x]+=len[son[x]];
    else return;
    int fm=len[son[x]];
    for(auto it:a[x])
        if(it!=fa&&it!=son[x]) chk(it,x),fm+=len[it];
    if(son[x])
        e=e*len[son[x]]%mod*qpow(fm,mod-2)%mod;
}
int sum;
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
void dfs(int x)
{
    if(x>n)
    {
        int ans=0;
        // for(int i=1;i<=n;i++) cout<<son[i]<<' ';
        // cout<<endl;
        for(int i=1;i<=n;i++)
        {
            int tmp=i;
            while(tmp!=1) ans+=is[tmp]^1,tmp=fat[tmp];
        }
        // cout<<ans<<endl;
        e=1;
        memset(len,0,sizeof len);
        chk(1,0);
        // cout<<e<<endl;
        ans=ans*e%mod;
        sum+=ans;
        sum%=mod;
        return;
    }
    for(auto it:a[x])
        if(it!=fat[x]) son[x]=it,is[it]=true,dfs(x+1),is[it]=false;
    if(a[x].size()==1&&x!=1) dfs(x+1);
}
main()
{
    ifstream cin("recollector.in",ios::in);
    ofstream cout("recollector.out",ios::out);
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>c>>t;
    while(t--)
    {
        cin>>n;
        for(int i=1;i<n;i++)
        {
            int u,v;
            cin>>u>>v;
            a[u].push_back(v);
            a[v].push_back(u);
        }
        sum=0;
        pre(1,0);
        dfs(1);
        cout<<sum<<endl;
        for(int i=1;i<=n;i++) a[i].clear();
        memset(son,0,sizeof son);
        memset(fat,0,sizeof fat);
        memset(is,false,sizeof is);
    }
}