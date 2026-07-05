#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define P pair<ll,ll>
const ll N_ = 205;
ll N,b[N_],s[N_],K,c[N_],C,T;
string S;
struct A_{
    bool f=0;
    bool check(ll tot)
    {
        ll cnt=0;
        for(int len=1;len<=tot;len++)
        {
            for(int l=1;l+len-1<=tot;l++)
            {
                ll r=l+len-1;
                string t="";
                for(int i=l;i<=r;i++)t+=(b[i]+48);
                if(t<S)cnt++;
            }
        }
        if(cnt!=K)return 0;
        // cout
        for(int l=1;l+N-1<=tot;l++)
        {
            ll r=l+N-1;
            bool F=1;string t="";
            for(int i=l;i<=r;i++)t+=(b[i]+48);
            if(S!=t)F=0;

            if(F)return 1;
        }
        return 0;
    }
    void dfs(ll st,ll tot)
    {
        if(f)return; 
        if(st>tot)
        {
            if(check(tot))
            {
                f=1;
                for(int j=1;j<=tot;j++)
                cout<<b[j];
                cout<<'\n';
            }
            return ;
        }
        b[st]=1;
        dfs(st+1,tot);
        b[st]=0;
        dfs(st+1,tot);
    }
    void main()
    {
        f=0;
        for(int i=N;i<=15;i++)
        {
            dfs(1,i);
            if(f)return ;
        }
        cout<<"Impossible"<<'\n';
    }
}A;
struct node{
    ll a,b,c;
}pre;
struct B_{
    ll dp[2005][2005];
    node pre[2005][2005];
    void clear()
    {
        memset(pre,0,sizeof(pre));
    }
    void main()
    {
        if(N*(N+1)/2-1>K)
        {
            // cout<<"here"<<endl;
            cout<<"Impossible"<<'\n';
            return ;
        }
        cout<<S;
        // K-=(N*(N+1)/2-1);
        for(int i=0;i<=K;i++)
            for(int j=0;j<=N-1;j++)dp[i][j]=-1e9;
        dp[0][N-1]=0;
        for(int i=0;i<=K;i++)
            for(int j=0;j<=N-1;j++)
            {
                if(j<N-1)
                {
                    if(dp[i][j]+j+1>dp[i+1][j+1])
                        dp[i+1][j+1]=dp[i][j]+j+1,pre[i+1][j+1]={i,j,0};
                }
                else 
                {
                    if(dp[i][j]+j>dp[i+1][j])
                        dp[i+1][j]=dp[i][j]+j,pre[i+1][j]={i,j,0};
                }
                if(dp[i+1][0]<dp[i][j])
                dp[i+1][0]=dp[i][j],pre[i+1][0]={i,j,1};
            }
        // cout<<K<<endl;
        for(int i=0;i<=K;i++)
            for(int j=0;j<N-1;j++)
            {
                if(dp[i][j]+N*(N+1)/2-1==K)
                {
                    ll I=i,J=j;
                    cout<<pre[I][J].c;
                    while(I!=0)
                    {
                        ll aa=pre[I][J].a;
                        ll bb=pre[I][J].b;
                        I=aa,J=bb;
                        cout<<pre[I][J].c;
                    }
                    cout<<'\n';
                    return ;
                }
            }
        cout<<"Impossible"<<'\n';
    }
}B;
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin>>C>>T;
    while(T--)
    {
        cin>>N>>K>>S;
        for(int i=1;i<=N;i++)s[i]=S[i-1]-48;
        if(C<=3){A.main();continue;}
        if(4<=C&&C<=6){B.main();continue;}
    }
    return 0;
}