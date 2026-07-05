#include<bits/stdc++.h>
#ifdef LOCAL
#define debug(...) fprintf(stderr,__VA_ARGS__)
#else
#define debug(...) __VA_ARGS__
#endif
#define rep(i,l,rf) for(int i=(l);i<=(rf);i++)
#define per(i,rf,l) for(int i=(rf);i>=(l);i--)
using namespace std;
int rd() {int x=0,f=1;char c=getchar();while(!isdigit(c))f=c=='-'?-1:f,c=getchar();while(isdigit(c))x=x*10+(c^48),c=getchar();return x*f;}
const int N=55,M=2005,inf=0x3f3f3f3f;
int n,k;
string s;
namespace A {
    string t;
    void main() {
        cin>>n>>k>>s;
        rep(len,1,15) {
            t.resize(len);
            rep(S,0,(1<<len)-1) {
                rep(i,0,len-1) t[i]=((S>>i)&1)+'0';
                int cnt=0;
                bool flg=0;
                rep(l,0,len-1) rep(rf,l,len-1) {
                    cnt+=(t.substr(l,rf-l+1)<s);
                    flg|=(t.substr(l,rf-l+1)==s);
                    if(cnt>k) break;
                }
                if(cnt==k&&flg) {
                    cout<<t<<endl;
                    return;
                }
            }
        }
        puts("Impossible");
    }
}
namespace B {
    int f[M],g[M][2],fr[M][2],rf[M][2];
    void main() {
        cin>>n>>k>>s;
        rep(i,1,2000) f[i]=f[i-1]+min(n-1,i);
        memset(g,63,sizeof(g));
        g[0][0]=0;
        rep(j,1,2000) rep(i,f[j],k) rep(x,0,1) {
            int v=g[i-f[j]][x]+j+1;
            int y=x|(j>=n);
            if(v<g[i][y]) g[i][y]=v,fr[i][y]=j,rf[i][y]=x;
        }
        if(g[k][1]<inf) {
            int x=1;
            vector<int> V;
            while(k) {
                V.push_back(fr[k][x]);
                tie(k,x)=make_tuple(k-f[fr[k][x]],rf[k][x]);
            }
            string ans;
            for(int x:V) {rep(i,1,x)ans+='0';ans+='1';}
            ans.pop_back();
            cout<<ans<<'\n';
        }
        else puts("Impossible");
    }
}
namespace C {
    const int L=300;
    int c[M],f[M][M][2],fr[M][M][2],rf[M][M][2];
    void main() {
        cin>>n>>k>>s;
        rep(i,1,2000) c[i]=c[i-1]+min(n-1,i);
        memset(f,63,sizeof(f));
        f[0][0][0]=0;
        rep(i,0,L) rep(x,0,1) rep(t,0,L) rep(j,0,k) {
            int g=i*(t+1)+c[t]+min(t+1,n);
            int v=f[i][j][x]+t+1;
            int I=i+min(t+1,n),J=j+g,X=x|(t>=n);
            if(I>L||J>k) continue;
            if(v<f[I][J][X]) f[I][J][X]=v,fr[I][J][X]=t,rf[I][J][X]=x;
        }
        int mni=-1,mnt=-1,mnl=inf;
        rep(i,0,L) rep(t,0,k) if(c[t]+i*t<=k) {
            if(f[i][k-c[t]-i*t][1]<inf&&f[i][k-c[t]-i*t][1]+t<mnl) mnl=f[i][k-c[t]-i*t][1]+t,mni=i,mnt=t;
            if(f[i][k-c[t]-i*t][0]<inf&&f[i][k-c[t]-i*t][0]+t<mnl&&t>=n) mnl=f[i][k-c[t]-i*t][0]+t,mni=i,mnt=t;
        }
        int i=mni,t=mnt;
        if(~i) {
            vector<int> V;
            V.push_back(t);
            int x=1;
            k-=c[t]+i*t;
            while(k) {
                int t=fr[i][k][x];
                V.push_back(t);
                x=rf[i][k][x];
                i-=min(t,n-1)+1;
                k-=i*(t+1)+c[t]+min(t+1,n);
            }
            reverse(V.begin(),V.end());
            string ans;
            for(int x:V) {rep(i,1,x)ans+='1';ans+='0';}
            ans.pop_back();
            cout<<ans<<'\n';
            return;
        }
        puts("Impossible");
    }
}
signed main() {
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c=rd(),T=rd();
    while(T--) {
        if(c<=3) A::main();
        else if(c<=6) B::main();
        else if(c<=9) C::main();
    }
    return 0;
}
//g++ -std=c++14 -O2 -Wall -fsanitize=address,undefined -o string string.cpp -DLOCAL
//for i in 1 2 3; do echo $i; ./string < string$i.in > string$i.out; ./checker string$i.in string$i.out; done