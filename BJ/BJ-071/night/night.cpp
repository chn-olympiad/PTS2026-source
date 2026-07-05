#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
ll c,t,n,m,a[1010],b[1010];
ll ga,gb,bs[1010],be[1010];
bool check(ll x)
{
    ll a=0,b=x;
    while(b!=1||a!=0)
    {
        if(b>=2)
        {
            a+=b/2;
            b%=2;
        }
        else if(a>=2)
        {
            b+=a/2;
            a%=2;
        }
        else return 0;
    }
    if(b==1&&a==0) return 1;
}
void put(ll x)
{
    ll a=0,b=x;
    while(a!=2||b!=0)
    {
    //    cout<<"*"<<a<<" "<<b<<endl;
        if(b>=2)
        {
            a+=b/2;
            for(int i=1;i<=b/2;i++)
            {
                cout<<"2 ";
            }
            b%=2;
        }
        else if(a>=2)
        {
            b+=a/2;
            for(int i=1;i<=a/2;i++)
            {
                cout<<"1 ";
            }
            a%=2;
        }
    }
}
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin>>c>>t;
//    cout<<check(28)<<" "<<check(19)<<endl;
    while(t--)
    {
        cin>>n>>m;ga=gb=0;
        for(int i=1;i<=n;i++)
        {
            cin>>a[i];ga^=a[i];
        }
        for(int i=1;i<=m;i++)
        {
            cin>>b[i];ga^=b[i];
        }
        if(ga!=gb)
        {
            cout<<"No"<<endl;
            continue;
        }
        if(c==5||c==6)
        {
            if((n-m)%3!=0)
            {
                cout<<"No"<<endl;
                continue;
            }
            ll as=0,j=4;
            for(int i=4;i<=n&&j<=m;i++)
            {
                as^=a[i];
                if(as==b[j])
                {
                    be[j]=i;
                    as=0;j++;
                }
            }
            if(j<m)
            {
                cout<<"No"<<endl;
                continue;
            }
            be[m]=n;be[3]=3;bool flag=false;
         //   for(int j=4;j<=m;j++) cout<<be[j]<<" ";
         //   cout<<endl;
            for(int j=4;j<=m;j++)
            {
            //    cout<<be[j]-be[j-1]<<endl;
                if(check(be[j]-be[j-1])==0)
                {
                    cout<<"No"<<endl;
                    flag=true;
                    break;
                }
            }
            if(flag==true) continue;
            cout<<"Yes"<<endl;
            for(int j=4;j<=m;j++)
            {
                put(be[j]-be[j-1]);
            }
            for(int j=4;j<=m;j++) cout<<"1 ";
            cout<<endl;
        }
    }
    return 0;
}
