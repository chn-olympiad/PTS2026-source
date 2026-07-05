#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int maxn=3005;
int O;
int n,k,a[maxn];string S;
inline string To_String(int x,int L){
    string T="";
    for(;x;x>>=1) T+=char((x&1)+'0');
    for(;L!=T.size();) T+=char('0');
    reverse(T.begin(),T.end());
    return T;
}
inline bool sub(string t,string s){
    int m=t.size();
    if(m<n) return 0;
    for(int i=0;i<=m-n;++i){
        bool fl=1;
        for(int j=i;j<i+n;++j){
            if(t[j]!=s[j-i]){
                fl=0;
                break;
            }
        }
        if(fl==1) return 1;
    }
    return 0;
}
inline int cmp(string t,string s,int c){
    if(!sub(t,s)) return -1;
    int m=t.size();int res=0;
    for(int l=0;l<m;++l){
        for(int r=l;r<m;++r){
            string x="";
            for(int i=l;i<=r;++i) x+=t[i];
            if(x<s) ++res;
        }
    }
    return res;
}
inline int o(int mid,int n){
    if(mid<n) return (mid+1)*mid/2;
    else return (mid+mid-(n-2))*(n-1)/2;
}
int f[maxn];string h[maxn];
inline void solve(){
    scanf("%d%d",&n,&k);
    for(int i=1;i<=n;++i){
        scanf("%1d",&a[i]);
    }
    S="";
    for(int i=1;i<=n;++i){
        S+=char(a[i]+'0');
    }
    if(O<=3){
        for(int L=1;L<=15;++L){
            for(int i=0;i<=(1<<L)-1;++i){
                if(cmp(To_String(i,L),S,i)==k){
                    cout<<To_String(i,L)<<"\n";
                    return;
                }
            }
        }
        printf("Impossible\n");
        return;
    }
    else if(O<=6){
        int x=n*(n+1)/2-1;
        if(x>k){
            printf("Impossible\n");
            return;
        }
        memset(f,0x3f,sizeof(f));
        f[0]=0;h[0]="";
        for(int i=1;i<=k;++i){
            for(int j=o(i,n);j<=k;++j){
                if(f[j-o(i,n)]+(i+1)<f[j]){
                    f[j]=f[j-o(i,n)]+(i+1);
                    h[j]=h[j-o(i,n)];
                    h[j]+='1';
                    for(int x=1;x<=i;++x) h[j]+='0';
                }
            }
        }
        for(int i=1;i<h[k].size();++i){
            putchar(h[k][i]);
        }
        putchar('\n');
    }
}
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int T;for(scanf("%d%d",&O,&T);T;--T) solve();
    return 0;
}
