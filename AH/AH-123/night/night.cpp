#include <bits/stdc++.h>
#define int long long
using namespace std;
int c,t,n,m,a[255],b[255];
bool flag;
deque<int> q,dfsans;
void dfs(int n){
//    for(int i=1;i<=n;i++){
//        if(q.empty()){
//            cout<<-1<<"\n\n";
//            break;
//        }
//        cout<<q.front()<<' ';
//        q.push_back(q.front());
//        q.pop_front();
//    }
//    cout<<'\n';
    if(n==m){
        bool ok=true;
        for(int i=1;i<=m;i++){
            if(q.front()!=b[i]) ok=false;
            q.push_back(q.front());
            q.pop_front();
        }
        if(ok){
            cout<<"Yes\n";
            while(!dfsans.empty()){
                cout<<dfsans.front()<<' ';
                dfsans.pop_front();
            }
            cout<<'\n';
            flag=true;
        }
        return;
    }
    dfsans.push_back(1);
    int x=q.front();q.pop_front();
    int y=q.front();q.pop_front();
    q.push_back(x^y);
    dfs(n-1);
    if(flag) return;
    q.pop_back();
    q.push_front(y),q.push_front(x);
    dfsans.pop_back();
    dfsans.push_back(2);
    x=q.back();q.pop_back();
    y=q.back();q.pop_back();
    q.push_front(x^y);
    if(flag) return;
    dfs(n-1);
}
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>c>>t;
    while(t--){
        cin>>n>>m;
        for(int i=1;i<=n;i++) cin>>a[i];
        for(int i=1;i<=m;i++) cin>>b[i];
        if(c==1||c==2){
            q.clear(),dfsans.clear();
            flag=false;
            for(int i=1;i<=n;i++) q.push_back(a[i]);
            dfs(n);
            if(!flag) cout<<"No\n";
        }
    }
    return 0;
}
