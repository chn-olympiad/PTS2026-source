#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll N=2009;
ll c,T,n,k,cnt[N],f[N],g[N],lst[N],lstg[N];
string s;
bool ok(ll x,ll len){
    string t="";
    for(ll i=0;i<len;i++) t.push_back((char)('0'+x%2)),x/=2;
    reverse(t.begin(),t.end());
    if(t.find(s)==-1) return 0;
    ll cnt=0;
    for(ll i=0;i<len;i++)
        for(ll j=1;i+j-1<len;j++)
            if(t.substr(i,j)<s) cnt++;
    return cnt==k;
}
void solve(){
    cin>>n>>k>>s;
    if(c<=3){
        for(ll len=n;len<=15;len++)
            for(ll i=0;i<(1ll<<len);i++)
                if(ok(i,len)){
                    string t="";
                    for(ll j=0;j<len;j++) t.push_back((char)('0'+i%2)),i/=2;
                    reverse(t.begin(),t.end());
                    cout<<t<<endl;
                    return;
                }
        cout<<"Impossible\n";
        return;
    }
    if(c<=6){
        if(n*(n+1)/2-1>k){cout<<"Impossible\n";return;}
        cnt[1]=0;
        for(ll i=1;i<=1000;i++)
            if(i<n) cnt[i+1]=i*(i+1)/2;
            else cnt[i+1]=n*(n-1)/2+(i-n+1)*(n-1);
        n++;
        f[0]=0,lst[0]=-1;
        for(ll i=1;i<=k;i++){
            f[i]=1e18;
            for(ll j=1;cnt[j]<=i;j++)
                if(f[i-cnt[j]]+j<f[i])
                    f[i]=f[i-cnt[j]]+j,lst[i]=j;
            g[i]=1e18;
            for(ll j=n;cnt[j]<=i;j++)
                if(f[i-cnt[j]]+j<g[i])
                    g[i]=f[i-cnt[j]]+j,lstg[i]=j;
        }
        bool flag=1;
        while(k){
            for(ll i=1;i<(flag?lstg[k]:lst[k]);i++) cout<<'0';
            if(k>cnt[(flag?lstg[k]:lst[k])]) cout<<'1';
            k-=cnt[(flag?lstg[k]:lst[k])];
            if(flag) flag=0;
        }
        return;
    }
    cout<<"Impossible\n";
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>T;
    while(T--) solve();
    return 0;
}
