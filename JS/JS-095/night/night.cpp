#include<bits/stdc++.h>
#define int long long
#define maxn 260

using namespace std;

int c,t;
int n,m;
int a[maxn],b[maxn];
int ans[maxn];
deque<int> q;

void solve3(){
    while(t--){
        cin>>n>>m;
        for(int i=1;i<=n;i++) cin>>a[i];
        for(int i=1;i<=m;i++) cin>>b[i];
        int ans=0;
        for(int i=1;i<=n;i++) ans=ans^a[i];
        if(ans!=b[1]) cout<<"No\n";
        else{
            cout<<"Yes\n";
            for(int i=1;i<=n-m;i++) cout<<"1 ";
            cout<<"\n";
        }
    }
}

bool check(){
    q.clear();
    if(n<m) return false;
    for(int i=1;i<=n;i++) q.push_back(a[i]);
    for(int i=1;i<=n-m;i++){
        if(ans[i]==1){
            int x=q.front();q.pop_front();
            int y=q.front();q.pop_front();
            q.push_back(x^y);
        }
        else{
            int x=q.back();q.pop_back();
            int y=q.back();q.pop_back();
            q.push_front(x^y);
        }
    }
    for(int i=1;i<=m;i++){
        int num=q.front();
        q.pop_front();
        if(num!=b[i]) return false;
    }
    return true;
}

bool flag=false;
int answe[maxn];

void dfs(int x){
    if(x==n-m+1){
        if(check()){
            flag=true;
            for(int i=1;i<=n-m;i++) answe[i]=ans[i];
        }
        return ;
    }
    ans[x]=1;
    dfs(x+1);
    ans[x]=2;
    dfs(x+1);
}

void solve12(){
    while(t--){
        cin>>n>>m;
        for(int i=1;i<=n;i++) cin>>a[i];
        for(int i=1;i<=m;i++) cin>>b[i];
        flag=false;
        dfs(1);
        if(flag==true){
            cout<<"Yes\n";
            for(int i=1;i<=n-m;i++) cout<<answe[i]<<" ";
            cout<<"\n";
        }
        else cout<<"No\n";
    }
}

signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    cin>>c>>t;
    if(c==3) solve3();
    else if(c==1 || c==2) solve12();
    return 0;
}