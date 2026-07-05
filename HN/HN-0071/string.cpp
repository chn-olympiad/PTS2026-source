#include<bits/stdc++.h>
using namespace std;
const int MAXN=2e3+10;
int n,k;
string t;
namespace sub1{
    void solve(){
        for(int len=n+1;len<=15;len++){
            for(int j=0;j<(1<<len);++j){
                string s="";
                for(int i=0;i<len;i++){
                    if(j>>i&1) s+='1';
                    else s+='0';
                }int sum=0;
                for(int l=0;l<len;l++){
                    string str="";
                    for(int r=l;r<len;r++){
                        str+=s[r];
                        sum+=(str<t);
                    }
                }if(sum==k){
                    cout<<s<<'\n';return ;
                }
            }
        }cout<<"Impossible"<<'\n';return ;
    }
    void main(){
        solve();
    }
}
int dp[MAXN],v[MAXN],pos[MAXN];
namespace sub2{
    void solve(){
        int h=n*(n+1)/2-1;
        if(h>k||n==1){
            cout<<"Impossible"<<'\n';return ;
        }k-=h;int len=n;cout<<t;int mxt=0,id=0,cnt=0;int mi=2e9;
        while(1){
            if(dp[k]+id<mi){
                mi=dp[k]+id;mxt=id;cnt=k;
            }++id;
            if(k>=n-1) k-=n-1;
            else break;
        }
        for(int j=1;j<=mxt;j++) cout<<0;
        int now=cnt;
        while(now){
            cout<<1;
            for(int j=1;j<=pos[now];++j) cout<<0;
            now-=v[pos[now]];
        }cout<<'\n';
    }
    void main(){
        memset(dp,0x3f,sizeof(dp));
        for(int i=1;i<n;i++) v[i]=(i+1)*i/2;dp[0]=0;
        for(int i=1;i<n;i++){
            for(int j=v[i];j<=k;j++){
                if(dp[j-v[i]]+1+i<dp[j]){
                    pos[j]=i;
                    dp[j]=dp[j-v[i]]+1+i;
                }
            }
        }
        solve();
    }
}
signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL),cout.tie(NULL);
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c,T;cin>>c>>T;
    while(T--){
        cin>>n>>k;cin>>t;
        if(c<=3) sub1::main();
        else if(c<=6) sub2::main();
    }
    return 0;
}