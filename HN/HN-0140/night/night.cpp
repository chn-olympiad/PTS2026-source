#include<bits/stdc++.h>
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define debug(a) cout<<#a<<"="<<a<<"\n";
using namespace std;
const long long N=2e5+7,M=998244353;
long long n,m,a[N],b[N],c[N],f[N],ans;
deque<int> q;
void dfs(long long x){
    if(x>n-m){
        while(q.size()) q.pop_back();
        rep(i,1,n){
            q.push_back(a[i]);
        }
        rep(i,1,n-m){
            if(f[i]==1){
                long long x,y;
                x=q.front();
                q.pop_front();
                y=q.front();
                q.pop_front();
                q.push_back(x^y);
            }
            else{
                long long x,y;
                x=q.back();
                q.pop_back();
                y=q.back();
                q.pop_back();
                q.push_front(x^y);
            }
        }
        rep(i,1,m){
            c[i]=q.front();
            q.pop_front();
        }
        bool ff=1;
        rep(i,1,m){
            if(b[i]!=c[i]){
                ff=0;
                break;
            }
        }
        if(ff){
            ans=1;
            cout<<"Yes\n";
            rep(i,1,n-m) cout<<f[i]<<" ";
            cout<<"\n";
        }
        return;
    }
    f[x]=1;
    dfs(x+1);
    if(ans) return;
    f[x]=2;
    dfs(x+1);
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int id,T;
    cin>>id>>T;
    while(T--){
        cin>>n>>m;
        rep(i,1,n){
            cin>>a[i];
        }
        rep(i,1,m){
            cin>>b[i];
        }
        if(id==3){
            long long s=0;
            rep(i,1,n){
                s^=a[i];
            }
            if(s==b[1]){
                cout<<"Yes\n";
                rep(i,1,n-1) cout<<2<<" ";
                cout<<"\n";
            }
            else cout<<"No\n";
            continue;
        }
        ans=0;
        dfs(1);
        if(!ans) cout<<"No\n";
    }
    return 0;
}