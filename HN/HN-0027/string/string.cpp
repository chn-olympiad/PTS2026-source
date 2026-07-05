#include<bits/stdc++.h>
#define int long long
#define ls(x) ((x)<<1)
#define rs(x) ((x)<<1|1)
#define lowbit(x) ((x)&-(x))
#define mid ((l+r)>>1)
#define pii pair<int,int> 

using namespace std;
const int N=2e5+5,INF=1e9+7;
bool ST;
int n,k,c,T,m;
char s[N],t[N];
int f[N],w[N],to[N],v[N],rev[N],sum[N];
int g[3005][3005],from[3005][3005];
pii Go[3005][3005];
vector<int> out;
bool ED;
bool check(){
    bool in=0;int cnt=0;
    for(int i=1;i<=m;i++) {
        int j=1;
        while(s[j]==t[i+j-1]&&j<=n&&i+j-1<=m) j++;
        if(j>n) in=1,cnt+=n-1;
        else {
            if(s[j]=='0') cnt+=j-1;
            else cnt+=m-i+1;
        }
    }
    if(in&&cnt==k) {
        return 1;
    }
    return 0;
}
void solve() {
    cin>>n>>k;
    for(int i=1;i<=n;i++) cin>>s[i];
    if(c<=3) {
        bool ok=0;
        for(int len=n;len<=15;len++) {
            for(int S=0;S<(1<<len);S++) {
                for(int i=0;i<len;i++) {
                    if((S>>i)&1) t[i+1]='1';
                    else t[i+1]='0';
                }
                bool in=0;int cnt=0;
                for(int i=1;i<=len;i++) {
                    int j=1;
                    while(s[j]==t[i+j-1]&&j<=n&&i+j-1<=len) j++;
                    if(j>n) in=1,cnt+=n-1;
                    else {
                        if(s[j]=='0') cnt+=j-1;
                        else cnt+=len-i+1;
                    }
                }
                if(in&&cnt==k) {
                    ok=1;
                    for(int i=1;i<=len;i++) cout<<t[i];
                    cout<<'\n';
                    break;
                }
            }
            if(ok) break;
        }
        if(!ok) cout<<"Impossible\n";
        return ;
    }
    else if(c<=6) {
        if(n==1) {
            if(k==0) cout<<"0\n";
            else cout<<"Impossible\n";
            return ;
        }
        for(int i=1;i<n;i++) w[i]=(i+1)*i/2;
        int pl=0;
        for(int i=n;;i++) {
            w[i]=w[i-1]+n-1;pl=i;
            if(w[i]>=k) break;
        }
        if(k<w[n]) {
            cout<<"Impossible\n";
            return ;
        }
        for(int i=1;i<=k;i++) f[i]=INF;
        f[0]=0;
        for(int i=1;i<=pl;i++) {
            for(int j=w[i];j<=k;j++) {
                if(f[j]>f[j-w[i]]+i+1) {
                    f[j]=f[j-w[i]]+i+1;
                    to[j]=i;
                }
            }
        }
        int now=k;
        while(now) {
            int x=to[now];
            for(int i=1;i<=x;i++) cout<<0;
            now=now-w[x];
            if(now) cout<<1;
        }
        cout<<'\n';
        return ;
    }
    else if(c<=9) {
        
        for(int i=1;i<=n;i++) w[i]=(i+1)*i/2;
        for(int i=1;i<n;i++) {v[i]=(i+1)*i/2;rev[v[i]]=i;}
        int pl=n;
        // if(n>1) {
            for(int i=n+1;i<=k*2;i++) {
                w[i]=w[i-1]+n-1;pl=i;
                if(w[i]>k) break;
            }
            for(int i=n;i<=k*2;i++) {
                v[i]=v[i-1]+n-1;
                rev[v[i]]=i;
                if(v[i]>k) break;
            }
        // }
        
        for(int i=1;i<=pl;i++) sum[i]=min(n,i);
        if(rev[k]) {
            for(int i=1;i<=rev[k];i++) cout<<1;
            cout<<'\n';
            return ;
        }
        for(int i=0;i<=k;i++) for(int j=0;j<=k;j++) g[i][j]=INF;
        g[0][0]=0;   
        for(int i=1;i<=pl;i++) {
            for(int j=0;j<=k-sum[i];j++) {
                for(int x=0;x+j*i+w[i]<=k;x++) {
                    if(g[j+sum[i]][x+j*i+w[i]]>g[j][x]+i) {
                        g[j+sum[i]][x+j*i+w[i]]=g[j][x]+i;
                        from[j+sum[i]][x+j*i+w[i]]=i;
                        Go[j+sum[i]][x+j*i+w[i]]={j,x};
                    }
                } 
            }
        }
        int ans=INF,To1=-1,To2=-1;
        for(int i=0;v[i]<=k;i++) {
            for(int j=0;j<=k;j++) {
                int x=k-v[i]-i*j;
                if(x<0) break;
                if(ans>g[j][x]+i) {
                    ans=g[j][x]+i;
                    To1=i,To2=j;
                }
            }
        }
        if(ans<INF) {
            out.clear();
            for(int i=1;i<=To1;i++) out.push_back(1);
            int i=To1,j=To2;
            int x=k-v[i]-i*j;
            while(1) {
                int To=from[j][x];
                out.push_back(0);
                for(int i=1;i<To;i++) out.push_back(1);
                pii now=Go[j][x];
                j=now.first,x=now.second;
                if(j==0&&x==0) break;
            }
            m=ans;
            for(int i=1;i<=m;i++) if(out[ans-i]) t[i]='1';else t[i]='0';
            for(int i=1;i<=m;i++) cout<<t[i];
            cout<<'\n';
            // cerr<<check()<<'\n';
        }
        else cout<<"Impossible\n";
    }
}
signed main(){
    // cerr<<(&ED-&ST)/1048576.0<<'\n';
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>c>>T;
    while(T--) {
        solve();
    }
    return 0;
}
/*
g++ string.cpp -o 1 -std=c++14 -O2
*/