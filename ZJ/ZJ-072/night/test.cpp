#include<bits/stdc++.h>
#define debug(...) fprintf(stderr,__VA_ARGS__)
#define ll long long
#define rep(k,l,r) for(int k=l;k<=r;++k)
#define per(k,r,l) for(int k=r;k>=l;--k)
#define cl(f,x) memset(f,x,sizeof(f))
#define chkmax(a,b) a=max(a,b)
#define chkmin(a,b) a=min(a,b)
using namespace std;
void file_IO() {
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
}
bool M1;
void solve() {
    string s;
    while(getline(cin,s)) {
        if(isalpha(s[0]))
            cout<<s<<"\n";
    }
}
bool M2;
signed main() {
    // file_IO();
    int testcase=1;
    // scanf("%d%d",&_,&testcase);
    while(testcase--)
        solve();
    debug("used time = %dms\n",(signed)(1000*clock()/CLOCKS_PER_SEC));
    debug("used memory = %dMB\n",(signed)((&M1-&M2)/1024/1024));
    return 0;
}