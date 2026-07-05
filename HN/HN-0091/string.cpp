#include<bits/stdc++.h>
using namespace std;
const int maxn=405;
int ch[maxn][2],len[maxn],lin[maxn],n,k,last,cnt,dp[maxn],mini[maxn];
void insert(bool x)
{
    int p=last,now=++cnt;
    len[now]=len[p]+1;
    ch[now][0]=ch[now][1]=0;
    while(p!=-1&&!ch[p][x])
    {
        ch[p][x]=now;
        p=lin[p];
    }
    if(p==-1)
    {
        lin[now]=0;
    }else
    {
        int q=ch[p][x];
        if(len[q]==len[p]+1)
        {
            lin[now]=q;
        }else
        {
            int t=++cnt;
            len[t]=len[p]+1;
            lin[t]=lin[q];
            ch[t][0]=ch[q][0],ch[t][1]=ch[q][1];
            while(p!=-1&&ch[p][x]==q)
            {
                ch[p][x]=t;
                p=lin[p];
            }
            lin[now]=lin[q]=t;
        }
    }
    last=now;
}
int dfs(int x)
{
    if(dp[x])
    {
        return dp[x];
    }
    for(int i=0;i<=1;i++)
    {
        if(ch[x][i])
        {
            dp[x]+=dfs(ch[x][i]);
        }
    }
    return dp[x];
}
int query(string s)
{
    int u=0,ans=0;
    for(int i=0;i<s.size()&&u;i++)
    {
        bool v=s[i]-'0';
        if(v)
        {
            if(ch[u][0])
            ans+=dp[ch[u][0]];
        }
        u=ch[u][v];
        if(u)
            ans++;
    }
    if(u)
    return ans-1;
    else
    return ans;
}
void solve()
{
    int n,k;
    cin>>n>>k;
    string s;
    cin>>s;
    
}
int main()
{
    int c,t;
    cin>>c>>t;
    while(t--)
    {
        solve();
    }
}