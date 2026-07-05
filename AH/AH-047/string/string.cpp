#include <bits/stdc++.h>
using namespace std;
#define int long long
#define inf 0x3f3f3f3f
int n, k, sum, l, tag;
string str;
bool s[101000], t[101000], ans[101000];
void dfs(int x, int m) {
    if(x==m) {
        sum=0;
        bool f=0, f2=0, sm=0;
        for(int i=0;i<m;i++) {
            f=f2=0;
            for(int j=i;j<m;j++) {
                if(j-i+1<=l&&t[j]<s[j-i]) f=1;
                if(j-i+1<=l&&t[j]!=s[j-i]) f2=1;
                if(j-i+1<=l&&t[j]>s[j-i]&&!f) break;
                if(j-i+1==l&&!f2) sm=1;
                if(j-i+1==l&&!f) break;
                sum++;
            }
        }
        if(sum==k&&sm) {for(int i=0;i<m;i++) ans[i]=t[i];tag=1;}
        return;
    }
    t[x]=0, dfs(x+1,m), t[x]=1, dfs(x+1,m);
    return;
}
void solve1() {
    cin>>n>>k>>str, l=str.length(), tag=0;
    for(int i=0;i<l;i++) s[i]=str[i]-'0';
    for(int i=1;i<=15;i++) {
        dfs(0,i);
        if(tag) {
            for(int j=0;j<i;j++) cout<<ans[j];
            cout<<endl;
            return;
        }
    }
    cout<<"Impossible"<<endl;
    return;
}
void solve2() {
    cin>>n>>k>>str, l=str.length(), tag=0;
    if(n==1) {cout<<"Impossible"<<endl;return;}
    for(int i=0;i<l;i++) s[i]=str[i]-'0';
    int s[100000]={0}, dp[100000]={0}, pre[100000]={0}, ts=0;
    s[0]=0;
    for(int i=1;i<100000&&s[i-1]<=k;i++) {
        ts++;
        if(i>=n) s[i]=s[i-1]+n-1;
        else s[i]=s[i-1]+i;
    }
    if(s[ts]>k) ts--;
    for(int i=0;i<100000;i++) dp[i]=inf;
    for(int i=n;i<=ts;i++) dp[s[i]]=i, pre[s[i]]=i;
    for(int i=1;i<=ts;i++) {
        for(int j=0;j+s[i]<=k;j++) {
            if(dp[j]+s[i]+1<dp[j+s[i]]) dp[j+s[i]]=dp[j]+s[i]+1, pre[j+s[i]]=i;
        }
    }
    if(dp[k]==inf) cout<<"Impossible"<<endl;
    else {
        int ss=k;
        while(ss) {
            if(ss!=k) cout<<1;
            for(int i=1;i<=pre[ss];i++) cout<<0;
            ss-=s[pre[ss]];
        }
        cout<<endl;
    }
    return;
}
signed main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    int c, tt;
    cin>>c>>tt;
    if(c<=3) {
        while(tt--) solve1();
        return 0;
    }
    else {
        while(tt--) solve2();
    }
    return 0;
}
