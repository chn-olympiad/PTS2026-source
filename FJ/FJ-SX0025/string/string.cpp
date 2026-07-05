#include<bits/stdc++.h>
using namespace std;
const int N=250,K=3000,T1=15,INF=1e9;
int n,k;
string s;
char t1[N+2];
int find(int l,int r){
    for(int i=0;i<n&&i<=r-l;i++){
        if(s[i]==t1[l+i]) continue;
        if(t1[l+i]<s[i]) return 1;
        else return 0;
    }
    if(r-l+1<n) return 1;
    else if(r-l+1==n) return 2;
    return 0;
}
bool check(int m){
    bool flag=0;
    int cnt=0;
    for(int l=1;l<=m;l++){
        for(int r=l;r<=m;r++){
            int t=find(l,r);
            if(t==2) flag=1;
            if(t==1) cnt++;
        }
    }
    return flag&&cnt==k;
}
int now;
char ans[2*K+2];
void dfs(int i){
    if(check(i-1)){
        now=i-1;
        for(int j=1;j<=now;j++){
            ans[j]=t1[j];
        }
    }
    if(i>=now){
        return;
    }
    t1[i]='0';
    dfs(i+1);
    t1[i]='1';
    dfs(i+1);
}
void solve1(){
    cin>>n>>k>>s;
    now=T1+1;
    dfs(1);
    if(now==T1+1){
        cout<<"Impossible\n";
        return;
    }
    for(int i=1;i<=now;i++) cout<<ans[i];
    cout<<"\n";
}
int f[K+2],g[K+2];
void solve2(){
    cin>>n>>k>>s;
    if(n*(n+1)/2-1>k){
        cout<<"Impossible\n";
        return;
    }
    k-=(n*(n+1)/2-1);
    for(int i=1;i<=k;i++){
        f[i]=INF;
        g[i]=0;
    }
    for(int i=n-1;i<=k;i++){
        f[i]=f[i-(n-1)]+1;
        g[i]=n;
    }
    for(int i=1;i<n;i++){
        int val=i*(i+1)/2;
        for(int j=val;j<=k;j++){
            if(f[j]>f[j-val]+i+1){
                f[j]=f[j-val]+i+1;
                g[j]=i;
            }
        }
    }
    int cnt=0;
    vector<int> temp;
    while(k){
        int t=g[k];
        if(t<n) temp.emplace_back(t);
        else cnt++;
        int val=(t<n?t*(t+1)/2:n-1);
        k-=val;
    }
    for(int i=1;i<=n;i++){
        ans[i]='0';
    }
    now=n;
    while(cnt--) ans[++now]='0';
    for(int x:temp){
        ans[++now]='1';
        for(int i=1;i<=x;i++) ans[++now]='0';
    }
    for(int i=1;i<=now;i++) cout<<ans[i];
    cout<<"\n";
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin.tie(0)->sync_with_stdio(0);
    int c,t;
    cin>>c>>t;
    while(t--){
        if(4<=c&&c<=6) solve2();
        else solve1();
    }
    return 0;
}