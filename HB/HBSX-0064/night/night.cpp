#include <bits/stdc++.h>
using namespace std;
int c,t,n,m,now[800],ori[300],last[300],tim,book[300];
bool flag;
bool judge() {
    int l=n+1,r=2*n;
    for(int i=n+1;i<=2*n;i++) now[i]=ori[i-n];
    for(int i=1;i<=tim;i++) {
        if(book[i]==1) {
            int tmp=now[l]^now[l+1];
            l+=2;
            now[++r]=tmp;
        }
        else {
            int tmp=now[r]^now[r-1];
            r-=2;
            now[--l]=tmp;
        }
    }
    for(int i=l,tmp=1;i<=r;i++,tmp++) if(now[i]!=last[tmp]) return 0;
    return 1;
}
void debug() {
    int l=n+1,r=2*n;
    for(int i=n+1;i<=2*n;i++) now[i]=ori[i-n];
    for(int i=1;i<=tim;i++) {
        if(book[i]==1) {
            int tmp=now[l]^now[l+1];
            l+=2;
            now[++r]=tmp;
        }
        else {
            int tmp=now[r]^now[r-1];
            r-=2;
            now[--l]=tmp;
        }
        // cout<<"now: ";
        // for(int j=l;j<=r;j++) cout<<now[j]<<" ";
        // cout<<'\n';  
    }
}
void dfs(int now,int tar) {
    if(flag) return;
    if(now==tar+1) {
        if(judge()) {
            cout<<"Yes"<<'\n';
            for(int i=1;i<=tim;i++) cout<<book[i]<<" ";
            cout<<'\n';
            flag=1;
            // debug();
        }
        return;
    }
    book[now]=1;
    dfs(now+1,tar);
    book[now]=2;
    dfs(now+1,tar);
}
void solve1_2() {
    flag=0;
    dfs(1,tim);
    if(!flag) cout<<"No"<<'\n';
}
void work() {
    cin>>n>>m;
    for(int i=1;i<=n;i++) cin>>ori[i];
    for(int i=1;i<=m;i++) cin>>last[i];
    tim=n-m;
    if(n==m) {
        for(int i=1;i<=n;i++) if(ori[i]!=last[i]) {cout<<"No"<<'\n'; return;}
        cout<<"Yes"<<'\n';
        cout<<'\n';
        return;
    }
    if(tim<0) {cout<<"No"<<'\n'; return;}
    if(c>=0&&c<=2) {solve1_2(); return;}
}
int main() {
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    cin>>c>>t;
    while(t--) work();
    // cerr<<(double)clock()/CLOCKS_PER_SEC<<'\n';
    return 0;
}
/*
./checker night.in night.out
*/