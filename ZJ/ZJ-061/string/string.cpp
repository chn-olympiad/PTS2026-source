//Believe Yourself.
//You Can Do It.
//You Can Win It.
//Win@2026SX_Day1#AK!
//ZJOI2026,Go!
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using ull=unsigned long long;
#define fi first
#define se second
#define mp make_pair
#define debug1(x) cerr<<(#x)<<"="<<(x)<<" ";
#define debug2(x) cerr<<(#x)<<"="<<(x)<<"\n";
template<class T>
inline void operator += (vector<T>&pa,const T &pb){pa.emplace_back(pb);}
int c;
constexpr int maxn=410;
const string IM="Impossible";
bool a[maxn],b[maxn];
int n,k;
namespace SubA{
    bool same(int l,int r){
        for(int i=l;i<=r;i++){
            if(b[i]^a[i-l+1])return 0;
        }    
        return 1;
    }
    bool small(int l,int r){
        for(int i=l;i<=r;i++){
            if(b[i]<a[i-l+1])return 1;
            if(b[i]>a[i-l+1])return 0;
        }
        return (r-l+1)<n;
    }
    void solve(){
        for(int maxs=n;maxs<=15;maxs++){
            for(int S=0;S<(1<<maxs);S++){
                for(int i=1;i<=maxs;i++){
                    b[i]=((S>>(i-1))&1);
                }
                bool g=0;
                for(int i=1;i<=maxs-n+1;i++){
                    if(same(i,i+n-1)){
                        g=1;break;
                    }
                }
                if(!g)continue;
                int ans=0;
                for(int i=1;i<=maxs;i++){
                    for(int j=i;j<=maxs;j++){
                        if(small(i,j))ans++;
                    }
                }
                if(ans==k){
                    for(int i=1;i<=maxs;i++)cout<<b[i];
                    cout<<"\n";
                    return;
                }
            }
        }
        cout<<IM<<"\n";
        return;
    }
}
namespace SubB{
    constexpr int inf=1e9;
    bool a[maxn];
    int s[maxn],f[2010][2010];
    int choose[2010][2010];
    void solve(){
        if(n==1){
            cout<<IM<<"\n";
            return;
        }
        int ans=(n*(n+1)/2)-1;
        if(ans>k){
            cout<<IM<<"\n";
            return;
        }
        string sp;
        for(int i=1;i<=n;i++)sp+=(a[i]?'1':'0');
        for(int i=1;i<=n;i++)s[i]=s[i-1]+i;
        //n-1 个物品 第 i 个物品体积 s[i] 价值 i+1，要装满，求最小价值
        for(int i=0;i<=n;i++){
            for(int j=0;j<=k-ans;j++)f[i][j]=inf;
        }
        f[0][0]=0;
        for(int i=1;i<n;i++){
            for(int j=0;j<=k-ans;j++)f[i][j]=f[i-1][j];
            for(int j=s[i];j<=k-ans;j++){
                int val=f[i][j-s[i]]+i+1;
                if(val<f[i][j]){
                    f[i][j]=val;
                    choose[i][j]=choose[i][j-s[i]]+1;
                }
            }
            /*for(int j=0;j<=k-ans;j++){
                debug1(i);debug2(j);
                debug1(f[i][j]);debug2(choose[i][j]);
            }*/
        }
        string Base=sp,answer="";
        for(int m=k-ans;m>=0;m-=n-1){
            if(m!=k-ans)Base+='0';
            int i1=n-1,i2=m;
            string pos=Base;
            // debug2(pos);
            while(i1){
                // debug1(i1);debug1(i2);debug2(choose[i1][i2]);
                int yi2=i2;
                for(int PP=0;PP<choose[i1][yi2];PP++){
                    pos+='1';
                    for(int P=0;P<i1;P++)pos+='0';
                    i2-=s[i1];
                }
                i1--;
            }
            // debug1(i1);debug2(i2);
            // debug1(m);debug2(pos);
            // assert(!i1 and !i2);
            if(answer.size()==0 or answer.size()>pos.size())answer=pos;
        }
        cout<<answer<<"\n";
    }
}
namespace ARIS2_0{
    void solve(){
        cin>>n>>k;
        for(int i=1;i<=n;i++){
            char c;cin>>c;
            a[i]=(c=='1');
        }
        if(1<=c and c<=3)return SubA::solve();
        if(4<=c and c<=6)return SubB::solve();
    }
}
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    int T=1;
    cin>>c>>T;
    while(T--)ARIS2_0::solve();
}