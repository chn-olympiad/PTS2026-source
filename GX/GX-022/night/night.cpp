#include<bits/stdc++.h>
#define ll long long
using namespace std;
int C,T;
ll a[310],b[310];
void solve1(int N,int M)
{
    ll ans=0;
    for(int i=1;i<=N;i++)
    {
        scanf("%lld",&a[i]);
        ans^=a[i];
    }
    scanf("%lld",&b[1]);
    if(ans==b[1])
    {
        cout<<"Yes"<<endl;
        for(int i=1;i<=N-1;i++) cout<<"1"<<" ";
        cout<<endl;
    }
    else cout<<"No"<<endl;
}
void solve2(int N,int M)
{
    ll s=0;
    for(int i=1;i<=N;i++)
    {
        scanf("%lld",&a[i]);
        s^=a[i];
    }
    for(int i=1;i<=M;i++) scanf("%lld",&b[i]);
    int flag=1;
    for(int i=2;i<=N-1;i++)
    {
        for(int j=i+1;j<=N-1;j++)
        {
            ll si=0;
            for(int k=i;k<=j;k++) si^=a[k];
            if(si==b[1]&&s^si==b[2]||si==b[2]&&s^si==b[1])
            {
                cout<<"Yes"<<endl;
                flag=0;break;
            }
        }
        if(!flag) break;
    }
    if(flag) cout<<"No"<<endl;
}
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    scanf("%d%d",&C,&T);
    if(C==3)
    {
        while(T--)
        {
            int N,M;scanf("%d%d",&N,&M);
            //cout<<N<<" "<<M<<endl;
            solve1(N,M);
        }
    }
    if(4<=C&&C<=6)
    {
        while(T--)
        {
            int N,M;scanf("%d%d",&N,&M);
            //cout<<N<<" "<<M<<endl;
            if(M==2) solve2(N,M);
            else solve1(N,M);
        }
    }
    return 0;
}
