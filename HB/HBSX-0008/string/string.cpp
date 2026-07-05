#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll N=210,K=3010;
ll n,k;
string str;
namespace sl1{
    const ll cap=15;
    string ans;
    void Main(){
        cin>>n>>k>>str; ans.clear();
        for(ll len=str.size();len<=cap;len++){
            for(ll s=0;s<(1<<len);s++){
                string tmp;
                ll gs=0,ok=0;
                for(ll i=0;i<len;i++){
                    char c=((s>>i)&1)+'0';
                    tmp=tmp+c;
                }
                for(ll l=0;l<len;l++){
                    for(ll t=1;l+t<=len;t++){
                        if(tmp.substr(l,t)<str) ++gs;
                        if(tmp.substr(l,t)==str) ++ok;
                    }
                }
                if(ok&&gs==k){
                    ans=tmp;
                    break;
                }
            }
            if(!ans.empty()) break;
        }
        if(ans.empty()){
            cout<<"Impossible\n";
        }else{
            cout<<ans<<'\n';
        }
    }
}
namespace sl2{
    const ll inf=1e18;
    ll a[K],b[K];
    ll n,k,len;
    ll f[K],g[K];
    string ans;
    void Main(){
        cin>>n>>k>>str; ans.clear();
        for(len=1;;len++){
            a[len]=len+1;
            b[len]=0;
            for(ll l=1;l<=len;l++){
                for(ll r=l;r<=min(len,l+(n-1)-1);r++){
                    ++b[len];
                }
            }
            if(b[len]>=k&&len>n) break;
        }
        if(k<b[n]){
            cout<<"Impossible\n";
            return;
        }
        for(ll j=1;j<=k;j++){
            f[j]=inf;
            g[j]=0;
        }
        f[0]=0;
        for(ll i=len;i>=1;i--){
            for(ll j=b[i];j<=k;j++){
                if(f[j]>f[j-b[i]]+a[i]){
                    f[j]=f[j-b[i]]+a[i];
                    g[j]=i;
                }
            }
            if(i==n){
                f[0]=inf;
            }
        }
        for(ll i=k;i;i-=b[g[i]]){
            if(i!=k) ans=ans+'1';
            for(ll j=1;j<=g[i];j++){
                ans=ans+'0';
            }
        }
        reverse(ans.begin(),ans.end());
        cout<<ans<<'\n';
    }
}
namespace sl3{
    void Main(){
        cin>>n>>k>>str;
        cout<<str<<'\n';
    }
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin.tie(0); cout.tie(0); ios::sync_with_stdio(0);
    ll C,T; cin>>C>>T;
    for(ll TT=1;TT<=T;TT++){
        if(C<=3) {
            sl1::Main();
        }else if(C<=6){
            sl2::Main();
        }else{
            sl3::Main();
        }
    }
    return 0;
}