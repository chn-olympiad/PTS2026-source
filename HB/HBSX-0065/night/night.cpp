#include <bits/stdc++.h>
#define N 255
using namespace std;
int c,t,n,m;
namespace case3
{
    int a[N],b[N];

    void solve()
    {
        while(t--)
        {
            int yx=0,yy=0;
            cin>>n>>m;
            for(int i=1;i<=n;i++)cin>>a[i],yx^=a[i];
            for(int i=1;i<=m;i++)cin>>b[i],yy^=b[i];
            if(yy==yx)
            {
                cout<<"Yes\n";
                for(int i=1;i<=n-m;i++)cout<<"1 ";
                cout<<"\n";
            }
            else cout<<"No\n";
        }
    }
}
namespace bl
{
    vector<int>a,b;
    set<vector<int> >vis;
    int path[N];
    int flg;
    void Mobius(int step,vector<int>cur)
    {
        if(flg || vis.find(cur)!=vis.end())return;
        if(step==n-m)
        {
            if(cur==b)
            {
                flg=1;
                cout<<"Yes\n";
                for(int i=1;i<=step;i++)cout<<path[i]<<" ";cout<<"\n";
            }
            return;
        }
        vis.insert(cur);
        int len=cur.size();
        vector<int>nxt(len-1);
        for(int i=0;i<len-2;i++)nxt[i]=cur[i+2];
        nxt[len-2]=cur[0]^cur[1];
        path[step+1]=1;
        Mobius(step+1,nxt);

        for(int i=0;i<len-2;i++)nxt[i+1]=cur[i];
        nxt[0]=cur[len-2]^cur[len-1];
        path[step+1]=2;
        Mobius(step+1,nxt);
    }
    void solve()
    {
        while(t--)
        {
            cin>>n>>m;
            a.clear(),b.clear(),vis.clear();
            flg=0;
            for(int i=1,x;i<=n;i++)cin>>x,a.push_back(x),path[i]=0;
            for(int i=1,x;i<=m;i++)cin>>x,b.push_back(x);
            Mobius(0,a);
            if(!flg)cout<<"No\n";
        }
    }
}
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>c>>t;
    if(c==3)case3::solve();
    else bl::solve();
    return 0;
}