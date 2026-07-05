#include<bits/stdc++.h>
using namespace std;
const string fail="Impossible";
const int N=205,inf=1e9;
int n,k,a[N];
string s;
void read(){
    cin>>n>>k>>s;
    for(int i=1;i<=n;i++){
        a[i]=s[i-1]-'0';
    }
}
namespace A{
    void solve(){
        for(int l=n;l<=15;l++)
        for(int S=0;S<1<<l;S++){
            string t;
            for(int i=0;i<l;i++)t+=('0'+(S>>i&1));
            if(t.find(s)==string::npos)continue;
            int cnt=0;
            for(int L=1;L<=l;L++)
                for(int R=L;R<=l;R++)
                    if(t.substr(L-1,R-L+1)<s)
                        cnt++;
            if(cnt==k){
                cout<<t<<endl;
                return;
            }
        }
        cout<<fail<<endl;
    }
}
namespace B{
    const int M=2005;
    int ctr[M],dp[M],frm[M];
    void solve(){
        for(int i=1;i<M;i++){
            ctr[i]=0;
            for(int j=1;j<=i;j++){
                //k-j+1<n&&k<=i
                //k-j+1<=n-1
                //k<=n-2+j
                ctr[i]+=min(n-2+j,i)-j+1;
            }
        }
        memset(dp,0x3f,sizeof(dp));
        dp[0]=0;
        for(int s=0;s<=k;s++)
            for(int i=(s==k?n:1);i<M&&ctr[i]<=s;i++){
                int w=dp[s-ctr[i]]+i+1;
                if(w<dp[s]){
                    dp[s]=w;
                    frm[s]=i;
                }
            }
        if(dp[k]>inf)cout<<fail<<endl;
        else{
            // cerr<<dp[k]<<endl;
            string ans;
            int w=k;
            while(w){
                // cerr<<frm[w]<<"("<<ctr[frm[w]]<<")"<<" ";
                ans+=string(frm[w],'0');
                ans+='1';
                w-=ctr[frm[w]];
            }
            // cerr<<endl;
            ans.pop_back();
            cout<<ans<<endl;
        }
    }
}
namespace C{
    const int M=105;
    bool dp[M][M*M/2];
    int frm[M][M*M/2];
    char ans[M];
    void solve(){
        dp[0][0]=1;
        for(int i=1;i<M;i++){
            dp[i][0]=1;
            for(int j=0;j<M*M/2;j++){
                if(dp[i-1][j])dp[i][j+i]=1,frm[i][j+i]=i-1;
                for(int k=0;k<=i-n-1;k++)
                    if(dp[k][j])dp[i][j+i]=1,frm[i][j+i]=k;
            }
        }
        memset(ans,0,sizeof(ans));
        for(int l=n;l<M;l++){
            int sm=l*(l+1)/2-k;
            if(sm<0)continue;
            cerr<<l<<" "<<sm<<endl;
            for(int i=0;i<=l;i++)
                if(dp[i][sm]){
                    int p=i;
                    while(p){
                        for(int t=p;t<p+n;t++)ans[l-t+1]=1;
                        int nsm=sm-p;
                        p=frm[p][sm];
                        sm=nsm;
                    }
                    for(int i=1;i<=l;i++)cout<<(char)(ans[i]+'0');
                    cout<<endl;
                    return;
                }
        }
        cout<<fail<<endl;
    }
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin.tie(0)->sync_with_stdio(0);
    int c,T;
    cin>>c>>T;
    while(T--){
        read();
        if(1<=c&&c<=3)A::solve();
        else if(4<=c&&c<=6)B::solve();
        else if(7<=c&&c<=9)C::solve();
        else cout<<fail<<endl;
    }
    return 0;
}