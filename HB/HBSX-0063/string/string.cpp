#include <bits/stdc++.h>
using namespace std;
int c,T,n,k;
string s;
inline bool check(int m)
{
    long long q=(2*m-n+2)*(n-1);
    q/=2;
    return q>k;
}
inline int ef()
{
    int r=100000,l=1;
    while(l<r)
    {
        int mid=(l+r+1)>>1;
        if(check(mid))
        {
            r=mid-1;
        }
        else{
            l=mid;
        }
    }
    return l;
}
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    cin>>c>>T;
    while(T--)
    {
        cin>>n>>k;
        cin>>s;
        int p=(n+2)*(n-1);
        p/=2;
        if(p>k)
        {
            cout<<"Impossible\n";
        }
        else if(p==k)
        {
            cout<<s<<"\n";
        }
        else
        {
            if((c>=4&&c<=6)||c==0)
            {
                while(k>0)
                {
                    int l=ef();
                    //cout<<"L:"<<l<<"\n";
                    for(int i=1;i<=l;i++) cout<<"0";
                    long long d;
                    if(l>=n)d=((2*l-n+2)*(n-1))/2;
                    else d=((l+1)*l)/2;
                    k-=d;
                //    cout<<"("<<k<<" "<<l<<" "<<d<<")";
                    if(k>0) cout<<"1";
                }
                cout<<"\n";
            }
        }
    }


    return 0;
}
