#include<bits/stdc++.h>
#define int long long
using namespace std;
int read(){
    int x=0,f=1; char ch=getchar();
    while(!isdigit(ch)){
        if(ch=='-') f=-1;
        ch=getchar();
    }
    while(isdigit(ch)){
        x=x*10+ch-'0';
        ch=getchar();
    }
    return x*f;
}

const int N=5005, MOD=998244353;
int a[N],b[N], n, m, ans[N];
bool flag=0;

bool check(){
    deque<int> dq;
    for(int i=1;i<=n;i++) dq.push_back(a[i]);
    for(int i=1;i<=n-m;i++){
        int op=ans[i];
        if (op == 1) {
            int x = dq.front(); dq.pop_front();
            int y = dq.front(); dq.pop_front();
            dq.push_back(x ^ y);
        } else if (op == 2) {
            int x = dq.back(); dq.pop_back();
            int y = dq.back(); dq.pop_back();
            dq.push_front(x ^ y);
        }
    }
    for(int i=1;i<=m;i++){
        if(dq[i-1]!=b[i]) return 0;
    }
    return 1;
}

void dfs(int x,int l){
    if(x>l){
        if(check()) {
            flag=1;
            cout<<"Yes\n";
            for(int i=1;i<=l;i++)
                cout<<ans[i]<<" ";
            cout<<"\n";
        }
        return;
    }
    if(flag) return;
    ans[x]=1; dfs(x+1,l);
    if(flag) return;
    ans[x]=2; dfs(x+1,l);
}

signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int C=read(),T=read();
    while(T--){
        flag=0;
        n=read(),m=read();
        for(int i=1;i<=n;i++) a[i]=read();
        for(int i=1;i<=m;i++) b[i]=read();
        dfs(1,n-m);
        if(!flag) cout<<"No\n";
    }
}