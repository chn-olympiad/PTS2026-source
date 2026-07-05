#include <bits/stdc++.h>
#define ll long long
using namespace std;

const ll mod=998244353;

ll qkp(ll a,ll k){
    ll ans=1;
    while (k){
        if (k&1)ans*=a,ans%=mod;
        a*=a,a%=mod;
        k>>=1;
    }
    return ans;
}

inline ll read(){
    ll x=0;char c=getchar();
    while (!isdigit(c))c=getchar();
    while (isdigit(c))x=(x<<1)+(x<<3)+(c^48),c=getchar();
    return x;
}

ll a[255],b[255],c[2005];

int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin.tie(0);cout.tie(0);
    ios::sync_with_stdio(false);
    ll C,T,t=0;
    cin >> C >> T;
    while (T--){
        ll n,m,xo1=0,xo2=0;
        cin >> n >> m;
        //n=5,m=2;
        for (ll i=1;i<=n;i++){
            cin >> a[i];
            //a[i]=(1<<(i-1));
            xo1^=a[i];
        }
       // b[1]=b[2]=0;
        for (ll i=1;i<=m;i++){
            cin >> b[i];
            //for (ll j=0;j<n;j++){
            //    if (t>>j&1)b[1]|=(1<<j);
            //    else b[2]|=(1<<j);
            //}
            xo2^=b[i];
        }
        //xo2=b[1]^b[2];
        //for (ll i=0;i<n;i++)cout<<(t>>i&1);
        //cout<<"-->";
        //t++;

        if (xo1!=xo2){
            cout<<"No\n";
        }else{
            if (m==1){
                cout<<"Yes\n";
                for (ll i=1;i<=n-m;i++)cout<<"1 ";
                cout<<"\n";
            }else if ((n-m)<=16){
                bool ok=0;
                for (ll i=0;i<(1<<(n-m));i++){
                    ll l=n+1,r=n+n;
                    for (ll j=n+1;j<=n+n;j++)c[j]=a[j-n];
                    for (ll j=0;j<n-m;j++){
                        if (i>>j&1){
                            c[++r]=c[l]^c[l+1];
                            l+=2;
                        }else{
                            c[--l]=c[r]^c[r-1];
                            r-=2;
                        }
                    }
                    bool fl=1;
                    for (ll j=l;j<=r;j++)fl&=c[j]==b[j-l+1];
                    if (fl){
                        ok=1;
                        cout<<"Yes\n";
                        for (ll j=0;j<n-m;j++){
                            if (i>>j&1){
                                cout<<"1 ";
                            }else{
                                cout<<"2 ";
                            }
                        }
                        cout<<"\n";
                        break;
                    }
                }
                if (!ok)cout<<"No\n";
            }else{
                if (7<=C&&C<=11){
                    ll l=n+1,r=n+n;
                    for (ll i=l;i<=r;i++)c[i]=a[i-n];
                    for (ll i=0;i<n-m;i++){
                        if (i%3==0||i%3==2){
                            c[--l]=c[r]^c[r-1];
                            r-=2;
                        }else{
                            c[++r]=c[l]^c[l+1];
                            l+=2;
                        }
                    }
                    bool fl=1;
                    for (ll i=l;i<=r;i++)fl&=b[i-l+1]==c[i];
                    if (fl){
                        cout<<"Yes\n";
                        for (ll i=0;i<n-m;i++){
                            if (i%3==1)cout<<"1 ";
                            else cout<<"2 ";
                        }
                        cout<<"\n";
                    }else{
                        cout<<"No\n";
                    }
                }else{
                    cout<<"No\n";
                }
            }
        }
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
