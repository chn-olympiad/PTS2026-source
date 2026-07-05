#include<bits/stdc++.h>
using namespace std;
int Cj,T;
int n;
vector<int> g[6005];
vector<int> ch[6005];
const long long M=998244353;
int sz[6005];
long long dp[6005][6005];
long long ny[12005];
long long tot[6005][6005];
long long ctot[6005];
long long poss[6005];
long long oth[6005];
int maxd[6005];
long long finalans=0;
long long niyuan(long long x)
{
    long long ans=1,pw=M-2;
    while(pw)
    {
        if(pw&1)
        {
            ans=ans*x%M;
        }
        x=x*x%M;
        pw>>=1;
    }
    return ans;
}/*
void coutfac(long long x)
{
    if(x<10000)
    {
        cout<<x;
        return;
    }
    for(int i=2;i<=10000;i++)
    {
        if(x*i%M<10000)
        {
            cout<<x*i%M<<"/"<<i;
            return;
        }
    }
}*/
void dfs(int x,int fa)
{
    int l=g[x].size();
    sz[x]=1;
    maxd[x]=1;
    for(int i=0;i<l;i++)
    {
        int y=g[x][i];
        if(y==fa)
            continue;
        ch[x].push_back(y);
        dfs(y,x);
        sz[x]+=sz[y];
        maxd[x]=max(maxd[x],maxd[y]+1);
    }
    l=ch[x].size();
    tot[0][0]=1;
    int cntd=0;
    for(int i=0;i<l;i++)
    {
        int y=ch[x][i];
        cntd+=maxd[y];
        for(int j=0;j<=cntd;j++)
            tot[i+1][j]=0;
    }
    if(l==0)
    {
        dp[x][0]=0;
        dp[x][1]=1;
        return;
    }
    if(l==1)
    {
        dp[x][0]=0;
        int y=ch[x][0];
        for(int i=1;i<=maxd[x];i++)
        {
            dp[x][i]=dp[y][i-1];
        }
        //cout<<"dp "<<x<<" : \n";
        //for(int i=1;i<=maxd[x];i++)
        //{
        //cout<<"  "<<i<<" ";
        //   coutfac(dp[x][i]);
        //    cout<<"\n";
        //}
        return;
    }
    cntd=0;
    for(int i=1;i<=l;i++)
    {
        int y=ch[x][i-1];
        for(int j=0;j<=maxd[y];j++)
        {
            for(int k=0;k<=cntd;k++)
            {
                tot[i][k+j]=(tot[i][k+j]+tot[i-1][k]*dp[y][j])%M;
            }
        }
        cntd+=maxd[y];
    }
    for(int i=0;i<=maxd[x];i++)
        dp[x][i]=0;
    for(int i=1;i<=l;i++)
    {
        for(int j=0;j<=cntd;j++)
            ctot[j]=tot[l][j];
        int y=ch[x][i-1];
        int lm=1;
        while(dp[y][lm]==0)
            lm++;
        long long dvd=niyuan(dp[y][lm]);
        for(int j=0;j<=cntd;j++)
            oth[j]=0;
        for(int j=lm;j+maxd[y]-lm<=cntd;j++)
        {
            oth[j-lm]=ctot[j]*dvd%M;
            for(int k=lm;k<=maxd[y];k++)
            {
                ctot[j+k-lm]=(ctot[j+k-lm]+M*M-dp[y][k]*oth[j-lm])%M;
            }
        }
        poss[i]=0;
        for(int j=lm;j<=maxd[y];j++)
        {
            for(int k=0;k<=cntd-maxd[y];k++)
            {
                poss[i]=(poss[i]+dp[y][j]*oth[k]%M*j%M*ny[j+k])%M;
            }
        }
        //cout<<"poss "<<x<<"-"<<y<<" ";
        //coutfac(poss[i]);
        //cout<<"\n";
        //cout<<"oth "<<x<<"-"<<y<<" \n";
        //for(int j=1;j<=cntd-maxd[y];j++)
        //{
        //    cout<<"  "<<j<<" ";
        //    coutfac(oth[j]);
        //    cout<<"\n";
        //}
        for(int j=1;j<=maxd[y];j++)
        {
            dp[x][j+1]=(dp[x][j+1]+poss[i]*dp[y][j])%M;
        }
        //cout<<"ans+ ";
        //coutfac(poss[i]*(sz[x]-sz[y]-1)%M);
        //cout<<"\n";
        finalans=(finalans+poss[i]*(sz[x]-sz[y]+M-1))%M;
    }
        //cout<<"dp "<<x<<" : \n";
        //for(int i=1;i<=maxd[x];i++)
        //{
        //    cout<<"  "<<i<<" ";
        //    coutfac(dp[x][i]);
        //    cout<<"\n";
        //}
}
int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>Cj>>T;
    for(int i=1;i<=10000;i++)
        ny[i]=niyuan(i);
    while(T--)
    {
        cin>>n;
        for(int i=1;i<=n;i++)
            g[i].clear(),ch[i].clear();
        for(int i=1;i<n;i++)
        {
            int x,y;
            cin>>x>>y;
            g[x].push_back(y);
            g[y].push_back(x);
        }
        finalans=0;
        dfs(1,0);
        cout<<finalans<<"\n";
        //coutfac(finalans);
        //cout<<"\n";
    }
    return 0;
}
/*
in:
0 5
19
4 6
10 16
1 13
3 11
16 17
10 2
4 11
7 8
19 18
10 15
14 1
12 5
9 17
9 4
12 11
10 7
12 14
19 4
19
7 10
14 3
17 9
13 7
13 15
2 1
14 6
11 5
17 7
7 16
12 3
18 13
2 8
18 8
15 14
7 4
1 19
5 9
18
16 13
3 6
9 1
2 1
12 1
11 4
7 17
8 6
8 12
2 4
11 17
14 15
5 6
10 7
7 13
13 14
18 8
19
5 18
15 2
6 13
12 1
2 8
19 18
7 19
18 14
19 17
6 2
16 19
15 5
12 10
11 3
10 9
4 12
8 12
11 12
18
3 5
15 11
17 1
10 7
16 4
10 16
1 2
8 4
4 14
13 15
9 10
11 5
7 2
13 4
14 12
15 18
6 8
ans:
609523566
506130945
706163310
806422043
285617817

*/
