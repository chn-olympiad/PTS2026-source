#include<iostream>
#include<algorithm>
#include<vector>
using namespace std;
using ll=long long;
const int MAXN=205;
const int MAXK=2005;
ll cc(ll x){
    return x*(x+1)/2;
}
int n,k;
string s;
string t;
void solve(){
    for(int m=1;m<15;m++){
        for(int i=0;i<(1<<m);i++){
            t="";
            for(int j=0;j<m;j++){
                if((i>>j)&1){
                    t+="1";
                }else{
                    t+="0";
                }
            }
            int cnt=0;
            bool ok=false;
            for(int l=0;l<m;l++){
                for(int r=l;r<m;r++){
                    if(t.substr(l,r-l+1)==s){
                        ok=true;
                    }
                    if(t.substr(l,r-l+1)<s){
                        // cerr<<l<<" "<<r<<"\n";
                        cnt++;
                    }
                }
            }
            if(ok&&cnt==k){
                cout<<t<<"\n";
                return;
            }
        }
    }
    cout<<"Impossible\n";
}
ll calc(ll x,ll n){
    if(x<n){
        return cc(x);
    }
    return ((n-1)*(x+1))-cc(n-1);
}
int dp[MAXK];
int dp1[MAXK];
void solve1(){
    // cerr<<"!!!!!!!!!!!!!"<<calc(6,7)<<" "<<calc(7,7)<<" "<<calc(334,7)<<" "<<calc(335,7)<<"\n";
    if(calc(n,n)>k){
        cout<<"Impossible\n";
        return;
    }
    dp[0]=0;
    for(int i=1;i<=k;i++){
        dp[i]=1e9;
        for(int j=0;;j++){
            ll sum=calc(j,n);
            if(sum>i){
                break;
            }
            if(dp[i]>dp[i-sum]+j+1){
                dp1[i]=j;
                dp[i]=dp[i-sum]+j+1;
            }
        }
    }
    int minx=1e9;
    int p=n;
    for(int j=n;;j++){
        ll sum=calc(j,n);
        if(sum>k){
            break;
        }
        if(minx>j+1+dp[k-sum]){
            minx=j+1+dp[k-sum];
            p=j;
        }
    }
    // cerr<<p<<"\n";
    while(k>0){
        for(int i=1;i<=p;i++){
            cout<<"0";
        }
        k-=calc(p,n);
        p=dp1[k];
        if(k>0){
            cout<<"1";
        }
    }
    cout<<"\n";
}
// ll calc2(ll x,ll n){
//     if(x<n){
//         return 0;
//     }
//     return ((x-n+1)*(x+1))-(cc(x)-cc(n));
// }
// string asd;
// void solve2(){
//     // cerr<<"@@@@@@@@@@@@@@\n";
//     if(calc(n,n)>k){
//         // cerr<<calc(n,n)<<" "<<k<<"\n";
//         cout<<"Impossible\n";
//         return;
//     }
//     for(int i=n;i<=k;i++){
//         ll nk=cc(i)-k;
//         if(nk<=0){
//             continue;
//         }
//         asd="";
//         for(int j=1;j<=i;j++){
//             asd+="0";
//         }
//         for(int j=i-n;j>=0;j--){
//             if(nk>j){
//                 nk-=j;
//                 for(int o=j;o<j+n;o++){
//                     asd[o]='1';
//                 }
//                 if(nk<=j-1){
//                     j-=n;
//                 }
//             }
//         }
//         if(nk==0){
//             reverse(asd.begin(),asd.end());
//             cout<<asd;
//             return;
//         }
//     }
//     cout<<"Impossible\n";
// }
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c,T;
    cin>>c>>T;
    while(T--){
        cin>>n>>k;
        cin>>s;
        if(c>=4&&c<=6){
            solve1();
        }else{
            solve();
        }
    }
    return 0;
}