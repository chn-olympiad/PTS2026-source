#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int inf=1e9;
const ll INF=1e18;

void solve(){
    int n,m;cin>>n>>m;
    deque<int>a;
    vector<int>b(m+1);
    for(int i=1; i<=n; i++){
        int x;cin>>x;
        a.push_back(x);
    }
    for(int i=1; i<=m; i++)cin>>b[i];

    bool f=false;
    int t=n-m;
    vector<int>oper(t);
    function <void(int,int)>dfs=[&](int now,int tot){
        if (f)return;
        if (now>=tot){
            auto o=a;
            for (int i=0; i<t; i++){
                if (oper[i]==1){
                    int x=o.front();o.pop_front();
                    int y=o.front();o.pop_front();
                    o.push_back(x^y);
                }else{
                    int x=o.back();o.pop_back();
                    int y=o.back();o.pop_back();
                    o.push_front(x^y);
                }
            }for (int i=1; i<=m; i++){
                if (o.front()!=b[i])return;
                o.pop_front();
            }
            f=true;
            cout<<"Yes\n";
            for (int i=0; i<t; i++)cout<<oper[i]<<" ";
            cout<<endl;
            return;
        }
        oper[now]=1;
        dfs(now+1,tot);
        oper[now]=2;
        dfs(now+1,tot);
    };

    dfs(0,t);
    if (!f)cout<<"No\n";
}

int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    int __,_;cin>>__>>_;
    while (_--)solve();
    return 0;
}