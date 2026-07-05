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
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
}
bool M1;
const int N=2e3+5,M=5e2+5;
char s[N];
bitset<N> f[M][2];
int n,k;
int calc(int l,int r) {
    return (l+r)*(r-l+1)/2;
}
void solve() {
    scanf("%d%d",&n,&k);
    scanf("%s",s+1);
    int c=0;
    rep(i,1,n)
        c+=s[i]==48;
    rep(len,1,150) {
        rep(i,0,len)
            f[i][0].reset(),f[i][1].reset();
        f[0][0][0]=1;
        rep(i,0,len) {
            rep(op,0,1) {
                rep(p,(i!=0),len-i) {
                    rep(q,(i+p!=len),len-i-p) {
                        int val=c==0? (calc(len-(i+p)+1,len-i)+(q>=n? (i+p+q-(n-1)-(i+p)+1)*(n-1)+calc(len-(i+p+q)+1,len-(i+p+q-(n-1)+1)+1)
                        :calc(len-(i+p+q)+1,len-(i+p)))):
                        c==n? (p>=c? calc(1,c-1)+(c-1)*(p-(c-1)):calc(1,p)):
                        (p>=c? calc(len-i-p+c+1,len-i)+(q<n-c? len-(i+p-c+1)+1:n-1)+calc(1,c-1):calc(1,p));
                        if(val<=k)
                            f[i+p+q][op||(p>=c&&q>=n-c)]|=f[i][op]<<val;
                    }
                }                    
            }
        }
        if(f[len][1][k]) {
            string ans="";
            int op=1,tlen=len;
            while(tlen) {
                bool flag=true;
                rep(q,(tlen!=len),tlen) {
                    rep(p,(q!=tlen),tlen-q) {
                        int i=tlen-p-q;
                        int val=c==0? (calc(len-(i+p)+1,len-i)+(q>=n? (i+p+q-(n-1)-(i+p)+1)*(n-1)+calc(len-(i+p+q)+1,len-(i+p+q-(n-1)+1)+1)
                        :calc(len-(i+p+q)+1,len-(i+p)))):
                        c==n? (p>=c? calc(1,c-1)+(c-1)*(p-(c-1)):calc(1,p)):
                        (p>=c? calc(len-i-p+c+1,len-i)+(q<n-c? len-(i+p-c+1)+1:n-1)+calc(1,c-1):calc(1,p));
                        if(k<val)
                            continue;
                        if((p>=c&&q>=n-c)||!op) {
                            if(f[tlen-p-q][0][k-val]) {
                                rep(i,1,q)
                                    ans+="1";
                                rep(i,1,p)
                                    ans+="0";
                                tlen=tlen-p-q;
                                op=0;
                                k-=val;
                                flag=false;
                                break;
                            }
                        }
                        if(op) {
                            if(f[tlen-p-q][1][k-val]) {
                                rep(i,1,q)
                                    ans+="1";
                                rep(i,1,p)
                                    ans+="0";
                                tlen=tlen-p-q;
                                op=1;
                                k-=val;
                                flag=false;
                                break;
                            }
                        }
                    }
                    if(!flag)
                        break;
                }
            }
            reverse(ans.begin(),ans.end());
            cout<<ans<<"\n";
            return;
        }
    }
    puts("Impossible");
}
bool M2;
signed main() {
    file_IO();
    int _,testcase=1;
    scanf("%d%d",&_,&testcase);
    while(testcase--)
        solve();
    debug("used time = %dms\n",(signed)(1000*clock()/CLOCKS_PER_SEC));
    debug("used memory = %dMB\n",(signed)((&M1-&M2)/1024/1024));
    return 0;
}