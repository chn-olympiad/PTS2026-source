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
const int maxn=250+10;
int o,n,m,a[maxn],b[maxn];
namespace Solve1{
    vector<int> s,t,stk,res;
    bool dfs(vector<int> now){
        if((int)now.size()==m){
            if(now==t) return res=stk,1;
            return 0;
        }
        vector<int> tmp;
        int sz=now.size();
        tmp.pb(now[sz-2]^now[sz-1]),stk.pb(2);
        for(int i=0;i<sz-2;i++) tmp.pb(now[i]);
        if(dfs(tmp)) return 1;
        tmp.clear(),stk.pop_back(),stk.pb(1);
        for(int i=2;i<sz;i++) tmp.pb(now[i]);
        tmp.pb(now[0]^now[1]);
        if(dfs(tmp)) return 1;
        stk.pop_back();
        return 0;
    }
    void solve(){
        s.clear(),t.clear(),stk.clear();
        for(int i=1;i<=n;i++) s.pb(a[i]);
        for(int i=1;i<=m;i++) t.pb(b[i]);
        if(dfs(s)){
            cout<<"Yes"<<endl;
            for(int x:res) cout<<x<<" ";
            return cout<<endl,void();
        }
        cout<<"No"<<endl;
    }
}
namespace Solve2{
    void solve(){
        int xum=0;
        for(int i=1;i<=n;i++) xum^=a[i];
        if(xum!=b[1]) return cout<<"No"<<endl,void();
        cout<<"Yes"<<endl;
        for(int i=1;i<n;i++) cout<<"1 ";
        cout<<endl;
    }
}
namespace Solve3{
    void solve(){
        if(m==1) return Solve2::solve();
        int all=0;
        for(int i=1;i<=n;i++) all^=a[i];
        for(int i=1;i<=n;i++){
            int xum=0;
            for(int j=i;j<=n;j++){
                int x=i-1,y=n-j;
                xum^=a[j];
                if(x%3==y%3||(j-i+1)%3==0) continue;
                int k=abs(y-x)%3,len=j-i+1;
                bool f1=(k==2),f2=(len%3==2),f3=(x<y);
                // cerr<<i<<" "<<j<<" "<<f1<<" "<<f2<<" "<<f3<<endl;
                if(f1^f2^f3){
                    if(b[1]==xum&&b[2]==(all^xum)){
                        cout<<"Yes"<<endl;
                        if(y>x){
                            while(x--) cout<<"2 1 ",y--;
                            while(y>3) cout<<"2 2 1 ",y-=3;
                            if(y==2) cout<<"2 ";
                        }
                        else{
                            while(y--) cout<<"1 2 ",x--;
                            while(x>3) cout<<"1 1 2 ",x-=3;
                            if(x==2) cout<<"1 ";
                        }
                        if(f1^f3){
                            while(len>3) cout<<"1 1 2 ",len-=3;
                            if(len==2) cout<<"1 ";
                        }
                        else{
                            while(len>3) cout<<"2 2 1 ",len-=3;
                            if(len==2) cout<<"2 ";
                        }
                        return cout<<endl,void();
                    }
                }
                else{
                    if(b[1]==(all^xum)&&b[2]==xum){
                        cout<<"Yes"<<endl;
                        if(y>x){
                            while(x--) cout<<"2 1 ",y--;
                            while(y>3) cout<<"2 2 1 ",y-=3;
                            if(y==2) cout<<"2 ";
                        }
                        else{
                            while(y--) cout<<"1 2 ",x--;
                            while(x>3) cout<<"1 1 2 ",x-=3;
                            if(x==2) cout<<"1 ";
                        }
                        if(f1^f3){
                            while(len>3) cout<<"1 1 2 ",len-=3;
                            if(len==2) cout<<"1 ";
                        }
                        else{
                            while(len>3) cout<<"2 2 1 ",len-=3;
                            if(len==2) cout<<"2 ";
                        }
                        return cout<<endl,void();
                    }
                }
            }
        }
        cout<<"No"<<endl;
    }
}
void solve(){
    cin>>n>>m;
    for(int i=1;i<=n;i++) cin>>a[i];
    for(int i=1;i<=m;i++) cin>>b[i];
    if(o<=2) Solve1::solve();
    else if(o==3) Solve2::solve();
    else if(4<=o&&o<=6) Solve3::solve();
}
int main(){
    FileIO("night");
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    int t=1;
    cin>>o>>t;
    while(t--) solve();
    return 0;
}