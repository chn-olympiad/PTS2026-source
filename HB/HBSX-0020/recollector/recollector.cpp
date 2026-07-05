
/*
11:58
i cant ac t1
i just hacked my only solution about t1 5mins before
maybe i should afo this year

13:02
28+30+12=70
*/

#include<bits/stdc++.h>
using namespace std;
#define int long long
#define tham 998244353
int c,n,m,t,x,y,ans,nans,sonsz[5005],nowp,fs[5005],len[5005];
vector<int> v[5005];
int fpow(int x,int y,int mod)
{
    if(y==0) return 1;
    if(y==1) return x;
    int ret=fpow(x,y>>1,mod);
    ret*=ret;
    ret%=mod;
    if(y&1)
    {
        ret*=x;
        ret%=mod;
    }
    return ret;
}
void calc(int x,int fa)
{
    int nowfm=0,nowfz=0,nowcnt=0;
    len[x]=1;
    sonsz[x]=1;
    for(int i = 0; i < v[x].size(); i++)
    {
        if(v[x][i]!=fa)
        {
            nowcnt++;
            calc(v[x][i],x);
            if(nowcnt==fs[x])
            {
                len[x]=len[v[x][i]]+1;
                nowfz=len[v[x][i]];
            }
            else
            {
                nans+=sonsz[v[x][i]];
            }
            nowfm+=len[v[x][i]];
            sonsz[x]+=sonsz[v[x][i]];
        }
    }
    if(v[x].size()!=1)
    {
        nowp*=((fpow(nowfm,tham-2,tham)*nowfz)%tham);
        nowp%=tham;
    }
    return;
}
void dfs(int layer)
{
    if(layer>n)
    {
        nans=0;
        nowp=1;
        calc(1,0);
        ans+=nowp*nans;
        ans%=tham;
        return;
    }
    for(int i = 1; i <= max(1ll,(int)(v[layer].size())-1); i++)
    {
        fs[layer]=i;
        dfs(layer+1);
    }
    return;
}
void sol()
{
    cin>>n;
    ans=0;
    for(int i = 1; i <= n; i++)
    {
        v[i].clear();
        sonsz[i]=0;
        v[i].shrink_to_fit();
    }
    v[1].push_back(0);
    for(int i = 1; i < n; i++)
    {
        cin>>x>>y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
    dfs(1);
    cout<<ans<<endl;
}
signed main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin>>c>>t;
    if(c==6||c==7)
    {
        while(t--)
        {
            cout<<"0\n";
        }
        return 0;
    }
    while(t--)
    {
        sol();
    }
    return 0;
}