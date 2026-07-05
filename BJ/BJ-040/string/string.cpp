#include<bits/stdc++.h>
using namespace std;

int c,T,n,k;
string s;

namespace Sub1 {
string t,ans;
bool flg;
void dfs(int dep,int lim) {
    if(dep>lim) {
        bool f=0;
        int cnt=0;
        //if(lim<=5)cout<<t<<'\n';
        for(int len=1;len<=lim;len++) {
            for(int l=1;l+len-1<=lim;l++) {
                if(t.substr(l,len)==s)f=1;
                if(t.substr(l,len)<s)cnt++;
            }
        }
        if(f&&cnt==k&&!flg) {
            flg=1;
            ans=t.substr(1,lim);
        }
        return;
    }
    t[dep]='0';
    dfs(dep+1,lim);
    t[dep]='1';
    dfs(dep+1,lim);
}
void solve() {
    cin>>n>>k>>s;flg=0;
    string tmp;
    for(int i=0;i<=15;i++)tmp+=' ';
    for(int i=n;i<=15&&!flg;i++)
        t=tmp,dfs(1,i);
    if(flg)cout<<ans<<'\n';
    else cout<<"Impossible\n";
}
int main() {
    while(T--)
        solve();
    return 0;
}
}

namespace Sub2 {

const int N=2005;
int w[N*N],v[N*N],m,f[N][N],g[N][N];
void print(int i,int j) {
    for(;i>=1;i--) {
        if(g[i][j]) {
            cout<<'1';
            for(int cnt=1;cnt<=i;cnt++)cout<<'0';
            //cout<<i<<' ';
            j-=w[i];
        }
    }
    cout<<'\n';
}
void solve() {
    cin>>n>>k>>s;
    for(int i=1;i<=n-1;i++)v[i]=i+1,w[i]=i*(i+1)/2;
    for(m=n;;m++) {
        v[m]=m+1;
        w[m]=(2*m-n+2)*(n-1)/2;
        if(w[m]>k)break;
    }
    //cerr<<m<<'\n';
    memset(f,0x3f,sizeof(f));
    memset(g,0,sizeof(g));
    f[0][0]=0;
    for(int i=1;i<=m;i++) {
        for(int j=0;j<=min(w[i],k);j++)f[i][j]=f[i-1][j];
        for(int j=w[i];j<=k;j++) {
            f[i][j]=f[i-1][j];
            if(f[i][j]>f[i-1][j-w[i]]+v[i]) {
                g[i][j]=1;
                f[i][j]=f[i-1][j-w[i]]+v[i];
            }
            //cout<<i<<' '<<j<<' '<<f[i][j]<<'\n';
        }
    }
    int ans=1e9,pos=0;
    for(int i=n;i<=m;i++) {
        if(f[i-1][k-w[i]]+v[i]-1<ans) {
            ans=f[i-1][k-w[i]]+v[i]-1;
            pos=i;
        }
    }
    //cout<<pos<<' '<<ans<<'\n';
    if(!pos)cout<<"Impossible\n";
    else {
        for(int i=1;i<=pos;i++)cout<<'0';
        print(pos-1,k-w[pos]);
    }
}
int main() {
    while(T--)
        solve();
    return 0;
}
}

int main() {
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>T;
    if(c>=1&&c<=3)return Sub1::main();
    if(c>=4&&c<=6)return Sub2::main();
    return 0;
}
