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
const int N=255;
int n,m,a[N],b[N];
namespace Sub1{
    int s[N],v[N];
    bool ans;
    void dfs(int dep,int l,int r){
        if(dep==n-m+1){
            bool flag=1;
            for(int i=l;i<=r;i++) if(s[i]!=b[i-l+1]) {flag=0;break;}
            if(flag){
                ans=1;
                cout<<"Yes"<<endl;
                for(int i=1;i<=n-m;i++) cout<<v[i]<<' ';
                cout<<endl;
            }
            return;
        }
        int x;
        if(ans==0) v[dep]=1,x=s[r+1],s[r+1]=s[l]^s[l+1],dfs(dep+1,l+2,r+1),s[r+1]=x;
        if(ans==0) v[dep]=2,x=s[l-1],s[l-1]=s[r]^s[r-1],dfs(dep+1,l-1,r-2),s[l-1]=x;
    }
    void brute(){
        ans=0;
        if(m==1){
            int x=0;
            for(int i=1;i<=n;i++) x^=a[i];
            if(x==b[1]){
                cout<<"Yes"<<endl;
                for(int i=1;i<n;i++) cout<<1<<' ';
                cout<<endl;
            }
            else cout<<"No"<<endl;
            return;
        }
        for(int i=n+1;i<=n+n;i++) s[i]=a[i-n];
        dfs(1,n+1,n+n);
        if(ans==0) cout<<"No"<<endl;
    }
    void solve(){
        cin>>n>>m;
        for(int i=1;i<=n;i++) cin>>a[i];
        for(int i=1;i<=m;i++) cin>>b[i];
        brute();
    }
}
namespace Sub2{
    void solve(){
        cin>>n>>m;
        int x=0;
        for(int i=1;i<=n;i++) cin>>a[i],x^=a[i];
        for(int i=1;i<=m;i++) cin>>b[i];
        if(x==b[1]){
            cout<<"Yes"<<endl;
            for(int i=1;i<n;i++) cout<<1<<' ';
            cout<<endl;
        }
        else cout<<"No"<<endl;
    }
}
namespace Sub4{
    const int N=255;
    int n,m,a[N],b[N];
    stack <int> ans;
    int dfs(int s,int t,int now,bool type){
        if(s==m+1){
            return t;
        }
        else if(t>n){
            return -1;
        }
        else if(type){
            now^=a[t+1]^a[t+2]^a[t+3];
            t+=3;
            ans.push(2);
            ans.push(2);
            return dfs(s,t,now,0);
        }
        else{
            if(b[s]==now){
                return dfs(s+1,t+1,a[t+1],1);
            }
            else{
                ans.push(1);
                ans.push(2);
                ans.push(2);
                now^=a[t+1]^a[t+2]^a[t+3];
                t+=3;
                return dfs(s,t,now,0);
            }
        }
    }
    void solve(){
        cin>>n>>m;
        for(int i=1;i<=n;i++) cin>>a[i];
        for(int i=1;i<=m;i++) cin>>b[i];
        if(n<=10) return Sub1::brute(),void();
        while(!ans.empty()) ans.pop();
        int pos=1;
        for(pos=1;pos<=m;pos++) if(a[pos]!=b[pos]) break;
        int res=dfs(pos,pos,a[pos],1);
        if(res==-1) return cout<<"No"<<endl,void();
        if(res<=n){
            if((n-res)%3!=2) return cout<<"No"<<endl,void();
            int x=0;
            for(int i=res;i<=n;i++) x^=a[i];
            if(x!=0) return cout<<"No"<<endl,void();
            for(int i=res;i<=n;i+=3) ans.push(2),ans.push(1),ans.push(2);
        }
        cout<<"Yes"<<endl;
        while(!ans.empty()) cout<<ans.top()<<' ',ans.pop();
        for(int i=pos;i<=m;i++) cout<<1<<' ';
        cout<<endl;
    }
}
signed main(){
    File("night");
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    int c,T=1;
    cin>>c>>T;
    if(c<=2) while(T--) Sub1::solve();
    else if(c<=3) while(T--) Sub2::solve();
    else while(T--) Sub4::solve();
    return 0;
}
/*
ulimit -v 512000
ulimit -s 512000
g++ -std=c++14 -O2 -static -Wall -Wextra -Wshadow night.cpp -o night
time ./night
diff -ZB night.out night.ans
*/