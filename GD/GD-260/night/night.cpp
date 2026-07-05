#include<bits/stdc++.h>
using namespace std;
const int N=305;
int a[N],b[N];
deque<int>que;
void work()
{
    int n,m,sum=0;
    cin>>n>>m;
    for(int i=1;i<=n;i++)cin>>a[i],sum^=a[i];
    for(int i=1;i<=m;i++)cin>>b[i];
    if(m==1)
    {
        if(sum==b[1])
        {
            cout<<"Yes\n";
            for(int i=1;i<n;i++)cout<<"1 ";
            cout<<'\n';
        }
        else cout<<"No\n";
        return;
    }
    else if(n==m)
    {
        int flg=true;
        for(int i=1;i<=m;i++)
            if(a[i]!=b[i])flg=false;
        if(flg)cout<<"Yes\n\n";
        else cout<<"No\n";
        return;
    }
    else
    {
        int len=n-m,tot=(1<<len)-1;
        for(int i=0;i<=tot;i++)
        {
            que.clear();
            for(int j=1;j<=n;j++)que.push_back(a[j]);
            for(int j=1;j<=len;j++)
            {
                if((i>>j-1)&1)
                {
                    int x=que.back();
                    que.pop_back();
                    int y=que.back();
                    que.pop_back();
                    que.push_front(x^y);
                }
                else
                {
                    int x=que.front();
                    que.pop_front();
                    int y=que.front();
                    que.pop_front();
                    que.push_back(x^y);
                }
            }
            int flg=true;
            for(int i=1;i<=m;i++)
            {
                if(que.front()!=b[i])flg=false;
                que.pop_front();
            }
            if(flg)
            {
                cout<<"Yes\n";
                for(int j=1;j<=len;j++)cout<<1+((i>>j-1)&1)<<' ';
                cout<<'\n';
                return;
            }
        }
    }
    cout<<"No\n";
}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c,_;
    cin>>c>>_;
    for(;_;_--)work();
    return 0;
}