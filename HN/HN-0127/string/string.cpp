#include<bits/stdc++.h>
using namespace std;
#define fi first
#define sc second
#define pii pair<int,int>
#define pdd pair<double,double>
#define pb push_back
#define umap unordered_map
#define mset multiset
#define pq priority_queue
#define ull unsigned long long
#define i128 __int128
#define ld long double
#define fixs fixed<<setprecision
#define FileIn(x) freopen(x".in","r",stdin)
#define FileOut(x) freopen(x".out","w",stdout)
#define FileIO(x) FileIn(x),FileOut(x)
const int maxk=2000+10;
vector<string> vec;
int n,k,o;
string s;
void pre(){
    for(int i=1;i<=15;i++){
        for(int j=0;j<(1<<i);j++){
            string str;
            for(int k=0;k<i;k++) str+=(((j>>k)&1)+'0');
            vec.pb(str);
        }
    }
}
namespace Solve1{
    bool chk(string t){
        if(t.find(s)==string::npos) return 0;
        int len=t.size(),cnt=0;
        for(int i=0;i<len;i++){
            for(int j=i;j<len;j++){
                string str=t.substr(i,j-i+1);
                cnt+=(str<s);
            }
        }
        return (cnt==k);
    }
    void solve(){
        for(string t:vec) if(chk(t)) return cout<<t<<endl,void();
        cout<<"Impossible"<<endl;
    }
}
namespace Solve2{
    int pre[2][maxk][55][maxk];
    bitset<maxk> f[2][maxk][55];
    void output(int x,int y,int z){
        string res;
        int fl=1;
        for(int i=x;i;i--){
            if(pre[fl][i][y][z]>=0) res+='1',y=pre[fl][i][y][z];
            else if(pre[fl][i][y][z]==-1) fl=0,res+='0',z-=n;
            else if(pre[fl][i][y][z]==-2) res+='0',z-=n;
            else res+='0',z-=y,y--;
        }
        reverse(res.begin(),res.end());
        cout<<res<<endl;
    }
    void solve(){
        f[0][0][0][0]=1,n--;
        for(int i=1;i<=k;i++){
            for(int j=0;j<=n;j++) for(int l=0;l<=k;l++) f[0][i][j][l]=f[1][i][j][l]=0;
            for(int j=0;j<=n;j++){
                for(int l=0;l<=k;l++){
                    for(int x:{0,1}){
                        if(!f[x][i-1][j][l]) continue;
                        f[x][i][0][l]=1,pre[x][i][0][l]=j;
                        if(j==n&&l+n<=k){
                            if(!x) f[1][i][n][l+n]=1,pre[1][i][n][l+n]=-1;
                            else f[x][i][n][l+n]=1,pre[x][i][n][l+n]=-2;
                        }
                        if(j<n&&l+j+1<=k) f[x][i][j+1][l+j+1]=1,pre[x][i][j+1][l+j+1]=-3;
                    }
                }
            }
        }
        for(int i=1;i<=k;i++){
            for(int j=0;j<=n;j++) if(f[1][i][j][k]) return output(i,j,k);
        }
        cout<<"Impossible"<<endl;
    }
}
void solve(){
    cin>>n>>k>>s;
    if(o<=3) Solve1::solve();
    else if(4<=o&&o<=6) Solve2::solve();
}
int main(){
    FileIO("string");
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    int t=1;
    cin>>o>>t,pre();
    while(t--) solve();
    return 0;
}