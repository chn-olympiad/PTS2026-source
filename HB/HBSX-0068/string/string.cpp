#include <bits/stdc++.h>
#define ll long long
using namespace std;
const int N=5e4+7,MOD=998244353,INF=1e9+7;
ll C,T,n,k,arr[1000005],p[1000005];
char ch;
int read()
{
    int inp=0,sign=1;
    char ch=getchar();
    while(ch<'0'||ch>'9')
    {
        if(ch=='-') sign=-1;
        ch=getchar();
    }
    while(ch>='0'&&ch<='9')
    {
        inp=inp*10+ch-'0';
        ch=getchar();
    }
    return inp*sign;
}
void init()
{
    for(int i=1;i<=N;i++) p[i]=(i*i-i)/2;
}
signed main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>C>>T;
    init();
    while(T--)
    {
        cin>>n>>k;
        for(int i=1;i<=n;i++)
        {
            cin>>ch;
            arr[i]=ch-'0';
        }
        if(p[n]-1>k||!p[n]&&k>0)
        {
            cout<<"Impossible"<<'\n';
            continue;
        }
        int s=(k+p[n-1])/(n-1),l=n-1,sum=s*(n-1)-p[n-1],len=INF,ans=s;
        for(int i=max(1,s-10);i<=s;i++)
        {
            int o=i;
            sum=i*(n-1)-p[n-1],l=n;
            while(sum<k&&l>=1)
            {
                while(sum+p[l]>k) --l;
                sum+=p[l],o+=l+1;
            }
            if(sum!=k) continue;
            if(o<len) ans=i,len=o;
        }
        sum=ans*(n-1)-p[n-1],l=n;
        if(len==INF)
        {
            cout<<"Impossible"<<'\n';
            continue;
        }
        for(int i=1;i<=ans;i++) cout<<0;
        while(sum<k)
        {
            cout<<1;
            while(sum+p[l]>k&&l>=1) --l;
            for(int i=1;i<=l-1;i++) cout<<0;
            sum+=p[l];
        }
        cout<<'\n';
    }
    return 0;
}
/*
0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100
*/
