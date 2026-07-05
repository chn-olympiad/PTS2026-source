#include<bits/stdc++.h>
#ifdef LOCAL
#define debug(...) fprintf(stderr,__VA_ARGS__)
#else
#define debug(...) __VA_ARGS__
#endif
#define rep(i,l,r) for(int i=(l);i<=(r);i++)
#define per(i,r,l) for(int i=(r);i>=(l);i--)
using namespace std;
int rd() {int x=0,f=1;char c=getchar();while(!isdigit(c))f=c=='-'?-1:f,c=getchar();while(isdigit(c))x=x*10+(c^48),c=getchar();return x*f;}
const int N=255;
int n,m,a[N],b[N];
namespace tc12 {
    vector<int> op;
    bool dfs(deque<int> cur) {
        // for(int x:cur) debug("%d ",x);debug("\n");
        int k=cur.size();
        if(k==m) {
            rep(i,0,m-1) if(cur[i]!=b[i+1]) return 0;
            return 1;
        }
        deque<int> nxt=cur;
        nxt.push_back(nxt[0]^nxt[1]);
        nxt.pop_front(),nxt.pop_front();
        if(dfs(nxt)) return op.push_back(1),1;
        nxt=cur;
        nxt.push_front(nxt[k-1]^nxt[k-2]);
        nxt.pop_back(),nxt.pop_back();
        if(dfs(nxt)) return op.push_back(2),1;
        return 0;
    }
    void main() {
        deque<int> cur;
        rep(i,1,n) cur.push_back(a[i]);
        op.clear();
        if(dfs(cur)) {
            puts("Yes");
            reverse(op.begin(),op.end());
            for(int o:op) printf("%d ",o);
            puts("");
        }
        else puts("No");
    }
}
namespace tc3 {
    void main() {
        int S=0;
        rep(i,1,n) S^=a[i];
        if(S!=b[1]) puts("No");
        else {
            puts("Yes");
            rep(i,1,n-1) printf("1 ");
            puts("");
        }
    }
}
namespace tc456 {
    int s[N];
    int query(int l,int r) {return s[r]^s[l-1];}
    bool solve() {
        rep(L,0,n) {
            rep(R,0,n) {
                if(L+R>=n-1) continue;
                if(L%3==R%3) continue;
                if((L+1)%3==R%3) {
                    if((query(1,L)^query(n-R+1,n))==b[1]&&(n-L-R)%3==2) {
                        puts("Yes");
                        rep(i,1,n-2) printf("1 ");
                        puts("");
                        return 1;
                    }
                    if((query(1,L)^query(n-R+1,n))==b[2]&&(n-L-R)%3==1) {
                        puts("Yes");
                        rep(i,1,n-2) printf("1 ");
                        puts("");
                        return 1;
                    }
                }
            }
        }
        return 0;
    }
    void main() {
        rep(i,1,n) s[i]=s[i-1]^a[i];
        if(query(1,n)!=(b[1]^b[2])) {
            puts("No");
            return;
        }
        if(solve()) return;
        reverse(a+1,a+1+n),reverse(b+1,b+1+m);
        rep(i,1,n) s[i]=s[i-1]^a[i];
        if(solve()) return;
        puts("No");
    }
}
namespace all {
    int s[N];
    int query(int l,int r) {return s[r]^s[l-1];}
    bool dp[N][N];
    bool solve() {
        rep(L,0,n) {
            dp[L][1]=1;
            rep(i,L,n) rep(x,1,m) if(dp[i][x]) rep(j,i+1,n) if((j-i)%3==2&&query(i+1,j)==b[x+1]) dp[j][x+1]=1;

            rep(R,0,n) {
                if(L+R>=n-1) continue;
                if(L%3==R%3) continue;
                if((L+1)%3==R%3) {
                    //pointer right
                    if((query(1,L)^query(n-R+1,n))==b[1]&&(n-L-R)%3==2) {
                        puts("Yes");
                        rep(i,1,n-2) printf("1 ");
                        puts("");
                        return 1;
                    }
                    if((query(1,L)^query(n-R+1,n))==b[2]&&(n-L-R)%3==1) {
                        puts("Yes");
                        rep(i,1,n-2) printf("1 ");
                        puts("");
                        return 1;
                    }
                }
            }
        }
        return 0;
    }
    void main() {
        rep(i,1,n) s[i]=s[i-1]^a[i];
        if(query(1,n)!=(b[1]^b[2])) {
            puts("No");
            return;
        }
        if(solve()) return;
        reverse(a+1,a+1+n),reverse(b+1,b+1+m);
        rep(i,1,n) s[i]=s[i-1]^a[i];
        if(solve()) return;
        puts("No");
    }
}
signed main() {
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c=rd(),T=rd();
    while(T--) {
        n=rd(),m=rd();
        rep(i,1,n) a[i]=rd();
        rep(i,1,m) b[i]=rd();
        if(c<=2) tc12::main();
        else if(m==1) tc3::main();
        else if(m==2) tc456::main();
        else all::main();
    }
    return 0;
}
//g++ -std=c++14 -O2 -Wall -fsanitize=address,undefined -o night night.cpp -DLOCAL
//for i in 1 2 3; do echo $i; ./night < night$i.in > night$i.out; ./checker night$i.in night$i.out; done