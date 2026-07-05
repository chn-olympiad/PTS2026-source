#include <bits/stdc++.h>

#define ll long long
#define ull unsigned long long
#define pb push_back
#define pii pair<int,int>
#define fi first
#define se second
#define lb lower_bound
#define ub upper_bound
#define In(x) freopen(x".in","r",stdin)
#define Out(x) freopen(x".out","w",stdout)
#define File(x) (In(x),Out(x))
using namespace std;
namespace Sub1{
    const int V=15;
    int n,k;
    string s,ans;
    void dfs(int dep,int m,string t){
        if(dep==m+1){
            bool flag=0;
            int cnt=0;
            for(int i=0;i<m;i++){
                for(int j=i;j<m;j++){
                    string w=t.substr(i,j-i+1);
                    if(w==s) flag=1;
                    if(w<s) cnt++;
                }
            }
            if(flag&&cnt==k) ans=t;
            return;
        }
        if(ans=="-") dfs(dep+1,m,t+'0');
        if(ans=="-") dfs(dep+1,m,t+'1');
    }
    void solve(){
        cin>>n>>k>>s,ans="-";
        for(int i=n;i<=V;i++){
            dfs(1,i,"");
            if(ans!="-") return cout<<ans<<endl,void();
        }
        cout<<"Impossible"<<endl;
    }
}
namespace Sub2{
    const int K=3005,inf=1e9;
    int n,k;
    string s;
    int pre[K],dis[K],val[K];
    void solve(){
        cin>>n>>k>>s;
        k-=n*(n+1)/2-1;
        if(k<0) return cout<<"Impossible"<<endl,void();
        for(int u=0;u<=k;u++) pre[u]=0,dis[u]=inf;
        dis[k]=0,val[1]=n-1;
        for(int i=2;i<n;i++) val[i]=i*(i-1)/2;
        for(int u=k;u>=0;u--){
            if(dis[u]==inf) continue;
            for(int i=1;i<n;i++){
                int d=dis[u]+i,v=u-val[i];
                if(v<0) continue;
                if(d<dis[v]) dis[v]=d,pre[v]=i;
            }
        }
        if(pre[0]==0) return cout<<"Impossible"<<endl,void();
        int u=0,cnt=0;
        string ans="";
        while(u<k){
            if(pre[u]==1) cnt++;
            else{
                ans+='1';
                for(int i=1;i<pre[u];i++) ans+='0';
            }
            u+=val[pre[u]];
        }
        for(int i=1;i<=cnt;i++) cout<<'0';
        cout<<s<<ans<<endl;
    }
}
signed main(){
    File("string");
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    int c,T=1;
    cin>>c>>T;
    if(c<=3) while(T--) Sub1::solve();
    else while(T--) Sub2::solve();
    return 0;
}
/*
ulimit -v 512000
ulimit -s 512000
g++ -std=c++14 -O2 -static -Wall -Wextra -Wshadow string.cpp -o string
time ./string
diff -ZB string2.out string2.ans
*/