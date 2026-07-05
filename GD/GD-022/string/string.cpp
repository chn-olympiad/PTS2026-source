#include<bits/stdc++.h>
#define ll long long
#define rg(x) x.begin(),x.end()
#define eb emplace_back
#define ep emplace
#define pii pair<int,int>
#define rep(i,a,b) for(int i=(a);i<=(b);i++)
#define per(i,a,b) for(int i=(a);i>=(b);i--)
bool __st;
using namespace std;
namespace sol0{
    const int N=60,mod=998244353;
    int n,k;
    char s[N];
    void Apeiria(){
        cin>>n>>k>>(s+1);
        int sum=0;
        per(i,n,1) sum=(sum<<1)|(s[i]-48);
        rep(x,n,15)rep(s,0,(1<<x)-1){
            int cnt=0,fl=0;
            rep(i,1,x){
                rep(j,i,x){
                    int k=0;
                    per(t,j,i) k=(k<<1)|(s>>t-1&1);
                    if(sum==k&&j-i+1==n) fl=1;
                    else{
                        int h=1;
                        rep(t,0,min(j-i,n-1))
                            if((k>>t&1)!=(sum>>t&1)){
                                h=0;
                                cnt+=(k>>t&1)<(sum>>t&1);
                                break;
                            }
                        if(h) cnt+=j-i<n-1;
                    }
                }
            }
            if(fl&&cnt==k){
                rep(i,0,x-1) cout<<(s>>i&1);
                cout<<'\n';
                return;
            }
        }
        cout<<"Impossible"<<'\n';
    }
}
namespace sol1{
    const int N=60,mod=998244353;
    int n,k;
    char s[N];
    void Apeiria(){
        cin>>n>>k>>(s+1);
        int x=n-1;
        vector<int> ans;
        if(k<n*(n+1)/2-1){
            cout<<"Impossible"<<'\n';
            return;
        }
        k-=n*(n+1)/2-1;
        while(k){
            int t=min(x+1,n-1);
            if(t>k) x=0,ans.eb(1);
            else k-=t,ans.eb(0),x=t;
        }
        reverse(rg(ans));
        for(int x:ans) cout<<x;
        cout<<'\n';
    }
}
// namespace sol2{
//     const int N=60,mod=998244353;
//     int n,k,f[N][3010];
//     char s[N];
//     void Apeiria(){
//         cin>>n>>k>>(s+1);
//         vector<int> ans;
//         if(k<n*(n+1)/2-1){
//             cout<<"Impossible"<<'\n';
//             return;
//         }
//         k-=n*(n+1)/2-1;
//         f[0][0]=n;
//         rep(i,0,k-1)rep(j,0,n-1)
//     }
// }
bool __ed;
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    int c,T;cin>>c>>T;
    rep(i,1,T){
        if(c<=3) sol0::Apeiria();
        else if(c<=6) sol1::Apeiria();
    }
    // cerr<<'\n'<<clock()<<'\n'<<(&__st-&__ed)/1024./1024;
    return 0;
}
