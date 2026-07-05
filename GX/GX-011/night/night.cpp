#include<bits/stdc++.h>
using namespace std;
const int N=1e5+7;

int n,m;
int a[N],b[N],c[N];
deque<int>q;
bool f;
int ans[N];
void dfs(int now){
    if(now==0){
        for(int i=1;i<=m;i++){
            if(b[i]!=q.front()){
                for(int j=i-1;j>=1;j--) q.push_front(b[j]);
                return;
            }
            q.pop_front();
        }
        cout<<"Yes\n";
        for(int i=n-m;i>=1;i--) cout<<ans[i]<<' ';
        f=1;return;
    }
    ans[now]=1;
    int a=q.front();
    q.pop_front();
    int b=q.front();
    q.pop_front();
    q.push_back(a^b);
    dfs(now-1);
    if(f) return;
    ans[now]=2;
    q.pop_back();
    q.push_front(b);
    q.push_front(a);
    a=q.back();
    q.pop_back();
    b=q.back();
    q.pop_back();
    q.push_front(a^b);
    dfs(now-1);
    if(f) return;
    q.pop_front();
    q.push_back(b);
    q.push_back(a);
}

int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);

    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int T;
    cin>>n>>T;
    while(T--){
        f=0;
        cin>>n>>m;
        for(int i=1;i<=n;i++){
            cin>>a[i];
            q.push_back(a[i]);
        }
        for(int i=1;i<=m;i++){
            cin>>b[i];
        }
        if(m==1){
            for(int i=2;i<=n;i++) a[i]^=a[i-1];
            if(a[n]==b[1]){
                cout<<"Yes\n";
                for(int i=1;i<=n-1;i++) cout<<1<<" ";
            }
            else{
                cout<<"No";
            }
        }
        // else if(m==2){

        // }
        else{
            dfs(n-m);
            if(!f) cout<<"No";
        }
        cout<<'\n';
    }

    return 0;
}
