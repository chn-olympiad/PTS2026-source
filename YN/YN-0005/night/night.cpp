#include<iostream>
#include<cstring>
#include<algorithm>

using namespace std;

const int N=1e3+10;

int C,T,n,m;
int a[N],b[N];

struct ARRAY
{
    int h,t,e[N],ne[N],le[N],idx;
    void reset_a()
    {
        h=1,t=n;
        idx=n+1;
        for(int i=1;i<=n;i++)
        {
            e[i]=a[i];
            ne[i]=i+1;
            le[i]=i-1;
        }
        le[1]=-1,ne[n]=-1;
    }
    void reset_b()
    {
        h=1,t=m;
        idx=m+1;
        for(int i=1;i<=m;i++)
        {
            e[i]=b[i];
            ne[i]=i+1;
            le[i]=i-1;
        }
        le[1]=-1,ne[m]=-1;
    }
    void op1()
    {
        int i=h,j=ne[h];
        le[ne[j]]=-1,h=ne[j];
        e[idx]=e[i]^e[j];
        ne[idx]=-1;
        le[idx]=t;
        ne[t]=idx;
        t=idx++;
        return;
    }
    void op2()
    {
        int i=t,j=le[t];
        ne[le[j]]=-1,t=le[j];
        e[idx]=e[i]^e[j];
        le[idx]=-1;
        ne[idx]=h;
        le[h]=idx;
        h=idx++;
        return;
    }
};

ARRAY la,lb;

bool check(ARRAY x,ARRAY y)
{
    int i,j;
    for(i=x.h,j=y.h;~i&&~j;i=x.ne[i],j=y.ne[j])
        if(x.e[i]!=y.e[i])return 0;
    return i==j&&i==-1;
}

bool dfs(int x,ARRAY t,string s)
{
    if(x==n-m)
    {
        if(check(t,lb))
        {
            cout<<"YES\n";
            cout<<s<<'\n';
            return 1;
        }
        return 0;
    }
    ARRAY tt=t;
    string ss=s+" 1";
    tt.op1();
    if(dfs(x+1,tt,(string)ss))return 1;
    ss=s+" 2";
    tt=t;
    tt.op2();
    if(dfs(x+1,tt,(string)ss))return 1;
    return 0;
}

int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>C>>T;
    while(T--)
    {
        cin>>n>>m;
        if(n>16)cout<<"NO\n";
        else
        {
            for(int i=1;i<=n;i++)cin>>a[i];
            for(int j=1;j<=m;j++)cin>>b[j];
            la.reset_a(),lb.reset_b();
            if(!dfs(0,la,""))cout<<"NO\n";
        }
    }
    return 0;
}