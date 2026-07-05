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
const int N=255;
int used[N][N][2];
bool check(int a,int b,int c) {
    if(a<0||b<0||a+b==0)
        return false;
    if(used[a][b][c]!=-1)
        return used[a][b][c];
    if(a+b==1)
        return b==c;
    used[a][b][c]=check(a-2,b+1,c)||check(a+1,b-2,c);
    return used[a][b][c];
}
int a[N],b[N],pre[N];
int calc(int l,int r) {
    return pre[r]^pre[l-1];
}
bool f[N][N];
void solve() {
    int n,m;
    scanf("%d%d",&n,&m);
    rep(i,1,n)
        scanf("%d",&a[i]),pre[i]=pre[i-1]^a[i];
    rep(i,1,m)
        scanf("%d",&b[i]);
    rep(i,0,n) {
        rep(j,0,n-i) {
            if(!check(j,i,1))
                continue;
            rep(k,j+1,n-i+1) {
                rep(t,k,n-i+(k==n-i+1)) {
                    if(k!=n-i+1&&(!check(t-k+1,0,0)||calc(k,t)!=b[1]))
                        continue;
                    bool flag=true;
                    rep(p,t+1,n-i) {
                        if(a[p]!=b[p-t+1]) {
                            flag=false;
                            break;
                        }
                    }
                    if(!flag)
                        break;
                    if((calc(1,j)^calc(n-i+1,n))!=b[n-i-t+2])
                        continue;
                    cl(f,false);
                    f[j][n-i-t+2]=true;
                    rep(p,j,k-1) {
                        rep(c,n-i-t+2,m-1) {
                            if(!f[p][c])
                                continue;
                            rep(q,p+1,k-1) {
                                if(check(q-p,0,1)&&calc(p+1,q)==b[c+1])
                                    f[q][c+1]=true;
                            }
                        }
                    }
                    if(f[k-1][m]) {
                        puts("Yes");
                        rep(i,1,n-m)
                            printf("1 ");
                        puts("");
                        return;
                    }
                }
            }
        }
    }
    rep(i,0,n) {
        rep(j,0,n-i) {
            if(!check(j,i,0))
                continue;
            rep(k,j,n-i) {
                rep(t,j+1-(k==j),k) {
                    if(k!=j&&(!check(0,k-t+1,1)||calc(t,k)!=b[m]))
                        continue;
                    bool flag=true;
                    rep(p,j+1,t-1) {
                        if(a[p]!=b[m-(t-p)]) {
                            flag=false;
                            break;
                        }
                    }
                    if(!flag)
                        break;
                    if((calc(1,j)^calc(n-i+1,n))!=b[m-(t-j)])
                        continue;
                    cl(f,false);
                    f[n-i+1][m-(t-j)]=true;
                    per(p,n-i+1,k+1) {
                        rep(c,2,m-(t-j)) {
                            if(!f[p][c])
                                continue;
                            rep(q,k+1,p-1) {
                                if(check(0,p-q,0)&&calc(q,p-1)==b[c-1])
                                    f[q][c-1]=true;
                            }
                        }
                    }
                    if(f[k+1][1]) {
                        puts("Yes");
                        rep(i,1,n-m)
                            printf("1 ");
                        puts("");
                        return;
                    }
                }
            }
        }
    }
    puts("No");
}
bool M2;
signed main() {
    file_IO();
    cl(used,-1);
    int _,testcase=1;
    scanf("%d%d",&_,&testcase);
    while(testcase--)
        solve();
    debug("used time = %dms\n",(signed)(1000*clock()/CLOCKS_PER_SEC));
    debug("used memory = %dMB\n",(signed)((&M1-&M2)/1024/1024));
    return 0;
}