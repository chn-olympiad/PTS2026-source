#include <bits/stdc++.h>
#define ll long long
#define pb push_back
#define R read()
#define fi first
#define se second
#define debug(...) fprintf(stderr,__VA_ARGS__)
using namespace std;
inline int read(){
    int x=0,fl=1; char c=getchar();
    while(c<'0'||c>'9') (c=='-'?fl=-1:1),c=getchar();
    while(c>='0'&&c<='9') x=x*10+c-'0',c=getchar();
    return x*fl;
}
const int inf=0x3f3f3f3f,N=205,K=3005;
const ll INF=0x3f3f3f3f3f3f3f3f;
int C,n,k;
char s[N];
namespace solve1{
    int f[K][2];
    pair<int,int> pre[K][2];
    int F(int x){
        if(x<n) return x*(x+1)>>1;
        return (x+x-(n-1)+1)*(n-1)>>1;
    }
    void Main(){
        if(n==1){ puts("Impossible"); return; }
        memset(f,0x3f,sizeof f);
        f[0][0]=0;
        for(int i=0;i<=k;i++){
            // debug("%d\n",i);
            for(int o=0;o<2;o++)
                for(int j=1;i+F(j)<=k;j++){
                    int x=i+F(j),y=j>=n||o;
                    if(f[i][o]+j+1<f[x][y])
                        f[x][y]=f[i][o]+j+1,pre[x][y]={j,o};
                }
        }
        if(f[k][1]>=inf){ puts("Impossible"); return; }
        int x=k,y=1;
        while(x){
            // debug("%d %d %d\n",x,y,pre[x][y].fi);
            if(x<k) putchar('1');
            for(int i=1;i<=pre[x][y].fi;i++)
                putchar('0');
            auto w=pre[x][y];
            x-=F(w.fi);
            y=w.se;
            // assert(w.fi);
        }
        puts("");
    }
}
void upd(){
    for(int l=1;l<=n;l++){
        for(int r=l;r<=n;r++){
            if(l==1&&r==n) continue;
            char flag=0;
            for(int i=1;i<=r-l+1;i++){
                if(s[l+i-1]<s[i]) break;
                if(s[l+i-1]>s[i]){ flag=1; break; }
            }
            k-=!flag;
        }
    }
}
namespace solve2{
    void Main(){
        string str=s+1;
        pair<int,string> ans={inf,""};
        for(int len=n;len<=15;len++){
            for(int S=0;S<(1<<len);S++){
                bool flag=0;
                string t;
                for(int i=0;i<len;i++) t+=(S>>i&1)+'0';
                // if(t=="0101") debug("qwq\n");
                for(int i=0;i+n<=t.size();i++){
                    if(t.substr(i,n)==str)
                    { flag=1; break; }
                }
                if(!flag) continue;
                // if(t=="0101") debug("qwq\n");
                int cnt=0;
                for(int l=0;l<len;l++){
                    for(int r=l+1;r<=len;r++)
                        cnt+=(t.substr(l,r-l)<str);
                }
                // if(t=="0101") debug("qwq %d\n",cnt);
                if(cnt==k)
                    ans=min(ans,make_pair(len,t));
            }
        }
        if(ans.fi==inf) puts("Impossible");
        else printf("%s\n",ans.se.c_str());
    }
}
void solve(){
    n=R,k=R,scanf("%s",s+1);
    // if(k<0){ puts("Impossible"); return; }
    if(*max_element(s+1,s+n+1)=='0') solve1::Main();
    else if(C<=3) solve2::Main();
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    C=R;
    for(int T=R;T--;solve());
    return 0;
}