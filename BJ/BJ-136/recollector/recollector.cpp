#include<bits/stdc++.h>
using namespace std;
struct node
{
    int len,num,w;
};
const int N=5005,P=998244353;
int n,sz[N],xcnt[N],len[N],ans;
bool dphave[N];
vector<int>tr[N];
vector<node>dp[N];
int ss(int a,int s)
{
    int b=1;
    a%=P;
    while(s)
    {
        if(s&1)
        {
            b=(1ll*b*a)%P;
        }
        a=(1ll*a*a)%P;
        s>>=1;
    }
    return b;
}
void dfsdp(int now,int x,int fx,int lensum,int numsum,int wsum)
{
    if(now==xcnt[x])
    {
        int alen=ss(lensum,P-2);
        for(int i=0;i<xcnt[x];i++)
        {
            int y=tr[x][i];
            if(fx!=y)
            {
                int numx=(1ll*len[i]*alen)%P,wx=(1ll*wsum*numx)%P,szsum=0;
                numx=(1ll*numx*numsum)%P;
                for(int j=0;j<xcnt[x];j++)
                {
                    int y1=tr[x][j];
                    if(fx!=y1)
                    {
                        szsum=(1ll*szsum+1ll*sz[y1]*numx)%P;
                    }
                }
                wx=(1ll*wx+1ll*(((1ll*szsum-(1ll*sz[y]*numx)%P)+P)%P))%P;
                if(!dphave[len[i]])
                {
                    dp[x].push_back(node{len[i],numx,wx});
                    dphave[len[i]]=1;
                }
                else
                {
                    for(int j=0;j<dp[x].size();j++)
                    {
                        if(dp[x][j].len==len[i])
                        {
                            dp[x][j].num=(1ll*dp[x][j].num+numx)%P;
                            dp[x][j].w=(1ll*dp[x][j].w+wx)%P;
                            break;
                        }
                    }
                }
            }
        }
        return;
    }
    int y=tr[x][now];
    if(fx==y)
    {
        dfsdp(now+1,x,fx,lensum,numsum,wsum);
        return;
    }
    for(node ss:dp[y])
    {
        len[now]=ss.len+1;
        dfsdp(now+1,x,fx,lensum+ss.len+1,(1ll*numsum*ss.num)%P,(1ll*wsum+ss.w)%P);
    }
    return;
}
void dfs(int x,int fx)
{
    sz[x]=1;
    xcnt[x]=tr[x].size();
    for(int y:tr[x])
    {
        if(fx!=y)
        {
            dfs(y,x);
            sz[x]+=sz[y];
        }
    }
    if(sz[x]==1)
    {
        dp[x].push_back(node{0,1,0});
    }
    else
    {
        memset(dphave,0,sizeof(dphave));
        dfsdp(0,x,fx,0,1,0);
    }
    return;
}
int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int c,t;
    cin>>c>>t;
    while(t--)
    {
        cin>>n;
        for(int i=1;i<=n;i++)
        {
            tr[i].clear();
            dp[i].clear();
        }
        for(int i=1;i<n;i++)
        {
            int u,v;
            cin>>u>>v;
            tr[u].push_back(v);
            tr[v].push_back(u);
        }
        dfs(1,0);
        ans=0;
        for(int i=0;i<dp[1].size();i++)
        {
            ans=(ans+dp[1][i].w)%P;
        }
        cout<<ans<<'\n';
    }
    return 0;
}