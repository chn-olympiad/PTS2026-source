#include<bits/stdc++.h>
using namespace std;
int a[300],b[300],n,m;
int c[105];
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int ca,T;
    cin>>ca>>T;
    if(ca<=2)
    {
        while(T--)
        {
            memset(c,0,sizeof(c));
            cin>>n>>m;
            for(int i=1;i<=n;i++)
            {
                cin>>a[i];
                c[n+i]=a[i];
            }
            int tp=n+1,tl=n+n;
            for(int i=1;i<=m;i++)
                cin>>b[i];
            if(n==m)
            {
                for(int i=1;i<=n;i++)
                {
                    if(a[i]!=b[i])
                    {
                        cout<<"No"<<endl;
                        continue;
                    }
                }
                cout<<"Yes"<<endl<<endl;
                continue;
            }
            bool flag0=0;
            for(int s0=0;s0<(1<<(n-m));s0++)
            {
                for(int i=1;i<=n;i++)
                {
                    c[n+i]=a[i];
                }
                tp=n+1;
                tl=n+n;
                for(int i=1;i<=n-m;i++)
                {
                    if(((1<<i-1)&s0))
                    {
                        c[tp-1]=(c[tl]^c[tl-1]);
                        tp--;
                        tl-=2;
                    }
                    else
                    {
                        c[tl+1]=(c[tp]^c[tp+1]);
                        tl++;
                        tp+=2;
                    }
                }
                bool flag=1;
                for(int i=tp;i<=tl;i++)
                {
                    if(c[i]!=b[i-tp+1])
                        flag=0;
                }
                if(flag)
                {
                    flag0=1;
                    cout<<"Yes"<<endl;
                    for(int i=1;i<=n-m;i++)
                    {
                        if(((1<<i-1)&s0))
                        {
                            cout<<2<<" ";
                        }
                        else
                        {
                            cout<<1<<" ";
                        }
                    }
                    cout<<endl;
                    break;
                }
            }
            if(!flag0)
                cout<<"No"<<endl;
        }

    }
    else if(ca==3 || ca==0)
    {
        while(T--)
        {
            cin>>n>>m;
            for(int i=1;i<=n;i++)
                cin>>a[i];
            for(int i=1;i<=m;i++)
                cin>>b[i];
            int ans0=a[1];
            int ans1=b[1];
            for(int i=2;i<=n;i++)
                ans0=(ans0^a[i]);
            if(ans0==ans1)
            {
                cout<<"Yes"<<endl;
                for(int i=1;i<=n-m;i++)
                    cout<<1<<" ";
                cout<<endl;
            }
            else
                cout<<"No"<<endl;
        }
    }
    else
    {
        while(T--)
        {
            cin>>n>>m;
            for(int i=1;i<=n;i++)
                cin>>a[i];
            for(int i=1;i<=m;i++)
                cin>>b[i];
            int ans0=a[1];
            int ans1=b[1];
            for(int i=2;i<=n;i++)
                ans0=(ans0^a[i]);
            for(int i=2;i<=m;i++)
                ans1=(ans1^b[i]);
            if(ans0==ans1)
            {
                cout<<"Yes"<<endl;
                for(int i=1;i<=n-m;i++)
                {
                    cout<<1<<" ";
                }
                cout<<endl;
            }
            else
            {
                cout<<"No"<<endl;
            }
        }
    }
    return 0;
}
