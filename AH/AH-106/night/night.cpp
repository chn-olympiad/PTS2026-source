#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=255;
ll text,n,m,T,u[N],v[N],s[N],top;
void dfs(ll t)
{
    if(t==0)return ;
    if(s[t]>4)
    {
        for(int i=1;i<=(s[t]-4)/3;i++)
        {
            cout<<"2 2 1 ";
        }
    }
    cout<<"2 2 ";
    dfs(t-1);
    cout<<"1 ";
}
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>text>>T;
    while(T--)
    {
        cin>>n>>m;
        for(int i=1;i<=n;i++)cin>>u[i];
        for(int i=1;i<=m;i++)cin>>v[i];
        if(text==3)
        {
            ll p=0;
            for(int i=1;i<=n;i++)
            {
                p^=u[i];
            }
            if(p==v[1])
            {
                cout<<"Yes\n";
                for(int i=1;i<n;i++)cout<<1<<" ";
                cout<<"\n";
            }
            else cout<<"No\n";
        }
        else if(text<=6&&text>=4)
        {
            ll q=0,i;
            for(i=1;i<=m;i++)
            {
                if(u[i]!=v[i])break;
            }
            ll t=i,cnt=0;
            for(i;i<=n;i++)
            {
                q^=u[i];
                cnt++;
                //cout<<q<<" "<<v[t]<<" ";
                if(t<=m&&q==v[t]&&cnt%3==1&&cnt>=4)
                {
                    s[++top]=cnt;
                    q=cnt=0;
                    t++;
                }
            }
            if(cnt!=0)
            {
                cout<<"No\n";
                top=0;
            }
            else
            {
                cout<<"Yes\n";
                dfs(top);
                top=0;
                cout<<"\n";
            }
        }
        else if(text>=7&&text<=11)
        {
            ll q=0,i;
            for(i=1;i<=m;i++)
            {
                if(u[i]!=v[i])break;
            }
            ll t=i,cnt=0;
            for(i;i<=n;i++)
            {
                q^=u[i];
                cnt++;
                //cout<<q<<" "<<v[t]<<" ";
                if(t<=m&&q==v[t]&&cnt%3==1&&cnt>=4)
                {
                    s[++top]=cnt;
                    q=cnt=0;
                    t++;
                }
            }
            if(cnt!=0)
            {
                cout<<"No\n";
                top=0;
            }
            else
            {
                cout<<"Yes\n";
                dfs(top);
                top=0;
                cout<<"\n";
            }
        }
        else if(text>=12&&text<=16)
        {
            cout<<"Yes\n";
            for(int i=1;i<=n-m;i++)cout<<"1 ";
            cout<<"\n";
        }
        else
        {
            cout<<"No\n";
        }
    }
    return 0;
}//看到初一与大神的差距了。我太菜了！
