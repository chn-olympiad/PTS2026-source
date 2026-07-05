#include<bits/stdc++.h>
using namespace std;
bool MBG;
#define vec vector
#define pb push_back
#define eb emplace_back
#define SZ(a) ((int)((a).size()))
#define all(a) (a).begin(),(a).end()
#define pii pair<int,int>
#define x first
#define y second
#define exc(e) if(e)continue;
#define stop(e) if(e)break;
#define ret(e) if(e)return;
#define deb(v) cerr<<#v<<'='<<(v)<<"; "
#define debl(v) cerr<<#v<<'='<<(v)<<";\n"
#define inf ((long long)1.1e18)
#define int long long
template<class T>bool Min(T &x,T y){return x>y?x=y,1:0;}
template<class T>bool Max(T &x,T y){return x<y?x=y,1:0;}
const int mod=998244353;
void Add(int &x,int y){x=x+y<mod?x+y:x+y-mod;} 
int fpm(int x,int y){int ans=1;for(;y;y>>=1,x=1ll*x*x%mod)if(y&1)ans=1ll*ans*x%mod;return ans;}
int C;

int n,k;
string s;
bool dp[2][3010][2010],ndp[2][3010][2010];
void work(){
    cin>>n>>k>>s;
    if(s=="0"){
        cout<<"Impossible\n";
        return;
    }
    if(n*(n+1)/2-1>k){
        cout<<"Impossible\n";
        return;
    }
    memset(dp,0,sizeof dp);
    dp[0][0][0]=1;
    for(int len=1;;len++){
        for(int f=0;f<2;f++){
            for(int s=0;s<=k;s++){
                for(int l=0;l<=len;l++)ndp[f][s][l]=0;
            }
        }
        for(int f=0;f<2;f++){
            for(int s=0;s<=k;s++){
                for(int l=0;l<=len;l++){
                    exc(!dp[f][s][l]);
                    if(s+min(l+1,n-1)<=k)ndp[f||l+1>=n][min(l+1,n-1)+s][l+1]=1;
                    ndp[f][s][0]=1;
                }
            }
        }
        for(int f=0;f<2;f++){
            for(int s=0;s<=k;s++){
                for(int l=0;l<=len;l++)dp[f][s][l]=ndp[f][s][l];
            }
        }
        for(int l=0;l<=len;l++){
            if(dp[1][k][l]){
                cout<<len<<'\n';
                return;
            }
        }
    }
}
bool MED;
signed main(){
    // freopen(".in","r",stdin);
    // freopen(".out","w",stdout);
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    int T=1;cin>>C>>T;while(T--)work();
    cerr<<"memory: "<<abs(&MBG-&MED)/1048576.0<<" MB;\n";
}
