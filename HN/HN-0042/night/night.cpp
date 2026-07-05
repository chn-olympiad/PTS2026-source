#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=510;
int a[N],b[N],n,m;
bool check(int S){
    deque<int>q;
    for(int i=1;i<=n;++i)q.push_back(a[i]);
    for(int i=0;i<(n-m);++i){
        int op=((S>>i)&1)+1;
        if(op==1){
            int A=q.front();
            q.pop_front();
            int B=q.front();
            q.pop_front();
            q.push_back(A^B);
        }
        if(op==2){
            int A=q.back();
            q.pop_back();
            int B=q.back();
            q.pop_back();
            q.push_front(A^B);
        }
    }
    for(int i=1;i<=m;++i){
        int A=q.front();q.pop_front();
        if(A!=b[i])return 0;
    }
    return 1;
}
void print(int S){
    for(int i=0;i<(n-m);++i)cout<<((S>>i)&1)+1<<' ';
    cout<<'\n';
}
void solve(){
    cin>>n>>m;
    for(int i=1;i<=n;++i)cin>>a[i];
    for(int i=1;i<=m;++i)cin>>b[i];
    if(n==m){
        int D=1;
        for(int i=1;i<=n;++i)D&=(a[i]==b[i]);
        if(D)cout<<"Yes\n\n";
        else cout<<"No\n";
        return;
    }
    for(int S=0;S<(1<<(n-m));++S){
        if(check(S)){
            cout<<"Yes\n";
            print(S);
            return;
        }
    }
    cout<<"No\n";
}
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(false);cin.tie(0),cout.tie(0);
    int C,T;cin>>C>>T;
    while(T--)solve();
    return 0;
}