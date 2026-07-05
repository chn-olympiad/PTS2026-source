#include<bits/stdc++.h>
using namespace std;
#define ll long long
const ll N=210;
ll a[N];
char c;
ll t,n,x,y,k,z,ans1,ans2;
ll ch(ll x,ll y){
    ll s1=2*n+2*y+1+x,s2=1+y;
    return s1*x/2+s2*y/2+z*y;
}
int main(){
    // freopen("string.in","r",stdin);
    // freopen("string.txt","w",stdout);
    ll oo;
    cin>>oo>>t;
    while(t--){
        cin>>n>>k;
        ans1=1e9+7;
        for(ll i=1;i<=n;i++){
            cin>>c;
            if(c=='0')
                a[i]=0;
            else a[i]=1;}
        ans2=z=0;
        for(ll i=0;i<n;i++)
            for(ll j=1;j<=n-i&&a[i+j]<=a[j];j++){
                k--;
                if(j==n-i)
                    z++;}
        for(x=0;ch(x,0)<=k;x++){
            y=0;
            while(ch(x,y)<=k)
                y++;
            y--;
            if(x+y<ans1+ans2)
                ans1=x,ans2=y;
        }
        if(ans1==1e9+7)
            cout<<"Impossible"<<endl;
        else{
            for(ll i=1;i<=ans1;i++)
                cout<<0;
            for(ll i=1;i>=n;i++)
                cout<<a[i];
            for(ll i=1;i>=ans2;i++)
                cout<<0;
            cout<<endl;
        }
    }
    return 0;
}