#include <bits/stdc++.h>
using namespace std;

using ll=long long;
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c,T;
    cin>>c>>T;
    while(T--)
    {
        ll n,k;
        string s;
        cin>>n>>k>>s;
        bool px=0;
        for(ll i=n;i<=15;i++)
        {
            for(ll j=0;j<1<<i;j++)
            {
                string t;
                for(ll k=0;k<i;k++)t+='0'+(j>>k&1);
                bool ok=0;
                for(ll k=0;k<i-n+1;k++)if(t.substr(k,n)==s)ok=1;
                if(!ok)continue;
                ll cnt=0;
                for(ll l=0;l<i;l++)
                {
                    for(ll r=1;r<i-l+1;r++)
                    {
                        if(t.substr(l,r)<s)cnt++;
                    }
                }
                if(cnt==k)
                {
                    cout<<t<<'\n';
                    px=1;
                    break;
                }
            }
            if(px)break;
        }
        if(!px)cout<<"Impossible"<<'\n';
    }
    return 0;
}