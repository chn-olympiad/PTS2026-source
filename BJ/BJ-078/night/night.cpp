#include<bits/stdc++.h>
using namespace std;
#define rep(i,a,b) for(int i=(a);i<=(b);i++)
#define per(i,a,b) for(int i=(a);i>=(b);i--)
#define pb push_back
typedef long long ll;
constexpr int N=1005,mod=998244353;
int _case,T,n,m,a[N],b[N];
namespace A{
    int s[N],c[N];
    inline bool dfs(int d){
        if(d>n-m){
            int l=1+n,r=n*2;
            rep(i,l,r)c[i]=a[i];
            rep(i,1,n-m){
                if(s[i]==1){
                    r++;
                    c[r]=c[l]^c[l+1];
                    l+=2;
                }
                else{
                    l--;
                    c[l]=c[r]^c[r-1];
                    r-=2;
                }
            }
            rep(i,0,m-1){
                if(c[l+i]!=b[1+i])return 0;
            }
            return 1;
        }
        s[d]=1;
        if(dfs(d+1))return 1;
        s[d]=2;
        if(dfs(d+1))return 1;
        return 0;
    }
    inline void mian(){
        cin>>n>>m;
        rep(i,1,n)cin>>a[i+n];
        rep(i,1,m)cin>>b[i];
        if(dfs(1)){
            cout<<"Yes\n";
            rep(i,1,n-m)cout<<s[i]<<" ";
            cout<<"\n";
        }
        else cout<<"No\n";
    }
}
inline void mian(){
    if(_case<=2)return A::mian();
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin>>_case>>T;
    while(T--)mian();
    return 0;
}