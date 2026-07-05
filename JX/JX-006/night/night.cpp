#include<bits/stdc++.h>
using namespace std;
const int N=250;
int c,t,n,m,ans[N];
deque<int> a,b;
bool dfs(int x,deque<int> a,deque<int> b)
{
    //cout<<x<<endl;
    if(x>n-m)
    {
        //for(int i=0;i<a.size();i++)
         //   cout<<a[i]<<" ";
        //cout<<endl;
        //cout<<a.size()<<" "<<b.size()<<endl;
        while(a.size())
        {
            if(a.front()!=b.front())
                return 0;
            //cout<<a.front()<<" "<<b.front()<<endl;
            a.pop_front();
            b.pop_front();
        }
        return 1;
    }
    //cout<<x<<endl;
    deque<int> na=a,nna=a;

    int ll=nna.back();
    nna.pop_back();
    int rr=nna.back();
    nna.pop_back();
    nna.emplace_front(ll^rr);
    if(dfs(x+1,nna,b))
    {
        ans[x]=2;
        return 1;
    }

    int l=na.front();
    na.pop_front();
    int r=na.front();
    na.pop_front();
    na.emplace_back(l^r);
    if(dfs(x+1,na,b))
    {
        ans[x]=1;
        return 1;
    }

    return 0;
}
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>t;
    while(t--)
    {
        if(a.size())
            a.clear();
        if(b.size())
            b.clear();
        cin>>n>>m;
        for(int i=1;i<=n;i++)
        {
            int x;
            cin>>x;
            a.push_back(x);
        }
        for(int i=1;i<=m;i++)
        {
            int x;
            cin>>x;
            b.push_back(x);
        }
        if(n==1&&a.front()!=b.front())
        {
            printf("No\n");
            continue;
        }
        bool f=1;
        for(int i=1;i<=n;i++)
            if(a[i]!=b[i])
            {
                f=0;
                break;
            }
        if(f)
        {
            printf("Yes\n\n");
            continue;
        }
        if(m==1)
        {
            int sum=0;
            while(a.size())
            {
                sum^=a.front();
                a.pop_front();
            }
            if(sum!=b.front()) printf("No\n");
            else
            {
                printf("Yes\n");
                for(int i=1;i<=n-m;i++)
                    printf("1 ");
                printf("\n");
            }
            continue;
        }
        if(dfs(1,a,b))
        {
            cout<<"Yes"<<endl;
            for(int i=1;i<=n-m;i++)
                cout<<ans[i]<<" ";
            cout<<endl;
        }
        else
            cout<<"No"<<endl;
    }
    return 0;
}
