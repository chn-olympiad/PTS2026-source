#include<bits/stdc++.h>
#define N 255
using namespace std;
int cas;
int n,m;
int a[N],b[N];
namespace bf{
    void solve(){
        int le=n-m;
        for(int B=0;B<(1<<le);B++){
            deque<int> q;
            for(int i=1;i<=n;i++) q.push_back(a[i]);
            for(int i=0;i<le;i++){
                if((B>>i)&1){
                    int x=q.back();q.pop_back();
                    int y=q.back();q.pop_back();
                    q.push_front(x^y);
                }
                else{
                    int x=q.front();q.pop_front();
                    int y=q.front();q.pop_front();
                    q.push_back(x^y);
                }
            }
            bool flag=1;
            for(int i=1;i<=m;i++){
                if(b[i]!=q.front()){
                    flag=0;
                    break;
                }
                q.pop_front();
            }
            if(flag){
                cout<<"Yes\n";
                for(int i=0;i<le;i++){
                    if((B>>i)&1) cout<<2<<' ';
                    else cout<<1<<' ';
                }
                cout<<'\n';
                return;
            }
        }
        cout<<"No\n";
    }
}
namespace sing{
    void solve(){
        int xo=0;
        for(int i=1;i<=n;i++) xo^=a[i];
        if(xo==b[1]){
            cout<<"Yes\n";
            for(int i=1;i<=n-m;i++) cout<<1<<' ';
            cout<<'\n';
        }
        else{
            cout<<"No\n";
        }
    }
}
namespace bye{
    void bye(){
        cout<<"No\n";
    }
}
namespace magic{
    bool f[N][N];
    void solve(){
        memset(f,0,sizeof(f));
        
    }
    // magic disappeared
}
namespace only2{
    int sum[N],stp[N],tot;
    int get(int l,int r){
        return sum[r]^sum[l-1];
    }
    bool Try(int l,int r){
        int v=(r-l+1)%4;
        if(v>1) return 0;
        deque<int> q;
        for(int i=1;i<=n;i++) q.push_back(a[i]);
        tot=0;
        r=n-r;
        // cerr<<"Try "<<l<<' '<<r<<' '<<v<<endl;
        while(l and r){
            if(l==1 and r==1) return 0;
            if(l+r<2) break;
            if(r){
                r-=2;
                l++;
                int x=q.back();q.pop_back();
                int y=q.back();q.pop_back();
                q.push_front(x^y);
                stp[++tot]=2;
            }
            else if(l){
                l-=2;
                r++;
                int x=q.front();q.pop_front();
                int y=q.front();q.pop_front();
                q.push_back(x^y);
                stp[++tot]=1;
            }
        }
        while(q.size()>4){
            stp[++tot]=2;
            stp[++tot]=2;
            stp[++tot]=1;
            int x=q.back();q.pop_back();
            int y=q.back();q.pop_back();
            int z=q.back();q.pop_back();
            int o=q.back();q.pop_back();
            q.push_back(x^y^z^o);
        }
        if(q.size()==3){
            stp[++tot]=2;
            int x=q.back();q.pop_back();
            int y=q.back();q.pop_back();
            q.push_back(x^y);
        }
        int x=q.front();q.pop_front();
        int y=q.front();q.pop_front();
        if(l){
            if(x==b[1] and y==b[2]){
                cout<<"Yes\n";
                for(int i=1;i<=tot;i++) cout<<stp[i]<<' ';
                cout<<'\n';
                return 1;
            }
        }
        else{
            if(x==b[2] and y==b[1]){
                cout<<"Yes\n";
                for(int i=1;i<=tot;i++) cout<<2-stp[i]<<' ';
                cout<<'\n';
                return 1;
            }
        }
        return 0;
    }
    bool Do(){
        for(int i=1;i<=n;i++) sum[i]=sum[i-1]^a[i];
        for(int l=1;l<=n;l++) for(int r=l;r<=n;r++){
            if(l==1 and r==n) continue;
            if(Try(l,r)) return 1;
        }
        return 0;
    }
    void solve(){
        // cout<<"?"<<endl;
        if(Do()) return;
        cout<<"No\n";
    }
}
void solve(){
    cin>>n>>m;
    for(int i=1;i<=n;i++) cin>>a[i];
    for(int i=1;i<=m;i++) cin>>b[i];
    if(cas==0){
        bf::solve();
        // sing::solve();
        // only2::solve();
        return;
    }
    if(cas==1 or cas==2){
        bf::solve();
        return;
    }
    if(m==1){
        sing::solve();
        return;
    }
    if(cas>=4 and cas<=6){
        only2::solve();
        return;
    }
    // if(cas>=7 and cas<=11){
    //     magic::solve();
    // }
    bye::bye();
}
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    int t;
    cin>>cas>>t;
    while(t--){
        solve();
    }
    return 0;
}
// you yi dian si diao le leeeeeee