#include <bits/stdc++.h>
using namespace std;
#define il inline
const int N=3005;
int n,k,cid,t[N],pre[N],flag=0;
string ss,w[2]={"0","1"},sss;
il int check(int m) {int fl1=0;
    for(int i=1;i<=m-n+1;i++) {int fl=0;
        for(int j=i;j<=i+n-1;j++) {
            if(ss[j-i]-'0'!=t[j]){fl=1;break;}
        }
        if(!fl){fl1=1;break;}
    }if(!fl1)return 0;int id=0;
    for(int i=1;i<=m;i++) {
        string no="";
        for(int j=i;j<=m;j++) {
            no+=w[t[j]];if(no<sss)id++;
        }
    }
    if(id==k)return 1;
    return 0;
}
il void dfs(int step,int ed) {
    if(flag)return;
    if(step==ed+1) {
        if(check(ed))flag=1;
        return;
    }t[step]=0;dfs(step+1,ed);
    if(flag)return;
    t[step]=1;dfs(step+1,ed);
    if(flag)return;
}
il void solveA() {
    for(int i=n;i<=15;i++) {flag=0;
        dfs(1,i);
        if(flag) {
            for(int j=1;j<=i;j++)cout<<t[j];
            cout<<'\n';
            return;
        }
    }cout<<"Impossible\n";return;
}
int f[N],to[N],ll[N];
il void tui(int x) {
    if(!x)return;
    tui(to[x]);
    for(int i=1;i<=ll[x];i++)cout<<'0';
    if(x!=k)cout<<'1';
}
il void solveB() {int l=k;
    int now=n*(n+1)/2-1;
    if(k<now){cout<<"Impossible\n";return;}
    for(int i=1;i<=l;i++) {pre[i]=0;
        for(int j=1;j<=min(n-1,i);j++) {
            pre[i]+=(i-j+1);
        }
        if(pre[i]>l){l=i-1;break;}
    }
    for(int i=1;i<=k;i++) {f[i]=0x3f3f3f3f;
        for(int j=1;j<=l;j++) {
            if(i>=pre[j]&&f[i]>f[i-pre[j]]+j+1) {
                f[i]=f[i-pre[j]]+j+1,to[i]=i-pre[j],ll[i]=j;
            }
        }
    }
    if(f[k]==0x3f3f3f3f){cout<<"Impossible\n";return;}
    tui(k);cout<<'\n';
}
il void solve() {
    cin>>n>>k>>ss;sss=ss;
    if(cid<=3)solveA();
    else if(cid>=4&&cid<=6)solveB();
    else cout<<"Impossible\n";
}
int main() {
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int T;cin>>cid>>T;
    while(T--)
    solve();
    return 0;
}