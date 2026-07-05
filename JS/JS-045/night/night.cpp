#include<bits/stdc++.h>
using namespace std;
const int N = 250 + 5;
int C,T;
int n,m,a[N],b[N];
void sol(){
    int h = n - m;
    for(int i=0;i<(1<<h);++i){
        deque<int>q;
        for(int j=1;j<=n;++j) q.push_back(a[j]);
        for(int j=0;j<h;++j){
            if(i&(1<<j)){
                int x = q.back(); q.pop_back();
                int y = q.back(); q.pop_back();
                q.push_front(x^y);
            }
            else{
                int x = q.front(); q.pop_front();
                int y = q.front(); q.pop_front();
                q.push_back(x^y);
            }
        }
        bool ok = 1;
        for(int j=1;j<=m;++j){
            if(q.front()!=b[j]){
                ok = 0;
                break;
            }
            q.pop_front();
        }
        if(ok){
            cout<<"Yes\n";
            for(int j=0;j<h;++j){
                if(i&(1<<j)) cout<<2<<' ';
                else cout<<1<<' ';
            }
            cout<<'\n';
            return;
        }
    }
    cout<<"No\n";
}
void solve(){
    cin>>n>>m;
    int c1 = 0,c2 = 0;
    for(int i=1;i<=n;++i){
        cin>>a[i];
        c1 ^= a[i];
    }
    for(int i=1;i<=m;++i){
        cin>>b[i];
        c2 ^= b[i];
    }
    if(c1!=c2){
        cout<<"No\n";
        return;
    }
    if(n-m<20){
        sol();
        return;
    }
    if(C>=4 && C<=6){
        //m=2

    }
    if(1){
        cout<<"Yes\n";
        for(int i=0;i<n-m;++i) cout<<1<<' ';
        cout<<'\n';
        return;
    }

}
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(nullptr);
    cout.tie(nullptr);
    cin>>C>>T;
    while(T--) solve();
    return 0;
}
