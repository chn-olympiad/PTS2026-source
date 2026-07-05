#include<bits/stdc++.h>
#define ll long long
#define INF 1e9
#define LLINF 1e18
#define inf 0x3f3f3f3f
#define ull unsigned ll
#define ld long double
#define FILE1(x) freopen(x".in","r",stdin),freopen(x".out","w",stdout)
#define FILE2(x) freopen(x".in","r",stdin),froepen(x".ans","w",stdout)
#define FILE3(x) freopen(x".in","r",stdin)
#define Mod 998244353
#define N 205
#define M 3505
using namespace std;
int read(){
    int x=0,f=1,ch=getchar();
    for(;!isdigit(ch);ch=getchar()) f=(ch=='-')?-1:1;
    for(;isdigit(ch);ch=getchar()) x=(x<<3)+(x<<1)+(ch^48);
    return x*f;
}
int cid,T,n,m,ans,f[M][2];
string s,Ans;
tuple<int,int,int,int>pre[M][2];
void dfs(int x,string now){
    if(x>15) return;
    if(x){
        int cnt=0;bool ok=false;
        for(int i=1;i<=x;++i){
            for(int j=i,lcp=0;j<=x;++j){
                if(lcp==n){
                    break;
                }
                if(lcp+1<=n && now[j]==s[lcp+1]){
                    ++lcp;
                    if(lcp<n) ++cnt;
                    if(lcp==n) ok=true;
                }
                else if(now[j]<s[lcp+1]){
                    cnt+=x-j+1;
                    break;
                }
                else break;
            }
            // if(now==" 0101"){
            //     cout<<cnt<<'\n';
            // }
        }
        if(cnt==m && ok && x<ans){
            ans=x;
            Ans=now;
        }
    }
    dfs(x+1,now+'0'),dfs(x+1,now+'1');
}
void print(int x,int t){
    if(get<0>(pre[x][t])==x){
        for(int i=1;i<f[x][t];++i) Ans.push_back('0');
        Ans.push_back('1');return;
    }
    print(get<0>(pre[x][t]),get<1>(pre[x][t]));
    print(get<2>(pre[x][t]),get<3>(pre[x][t]));
}
void solve(){
    n=read(),m=read();cin>>s;s=" "+s;
    if(cid<=3){
        ans=INF,Ans="Impossible";
        dfs(0," ");
        if(ans==INF) puts("Impossible");
        else{
            for(int i=1;i<=ans;++i) putchar(Ans[i]);
            puts("");
        }
        return;
    }
    else if(cid<=6){
        if(n==1 && m){
            puts("Impossible");
            return;
        }
        f[0][1]=INF;
        for(int i=1;i<=m;++i) f[i][0]=f[i][1]=INF;
        for(int x=1;;++x){
            int cnt=0;
            for(int j=1;j<=x;++j) cnt+=min(x,j+n-2)-j+1;
            if(cnt>m) break;
            if(x>=n) f[cnt][1]=x+1;
            else f[cnt][0]=x+1;
        }
        for(int i=1;i<=m;++i){
            for(int t=0;t<2;++t) pre[i][t]=tuple<int,int,int,int>{i,t,i,t};
            for(int j=1;j<i;++j){
                for(int t1=0;t1<2;++t1){
                    for(int t2=0;t2<2;++t2){
                        if(f[i][t1|t2]>f[j][t1]+f[i-j][t2]){
                            f[i][t1|t1]=f[j][t1]+f[i-j][t2];
                            pre[i][t1|t2]={j,t1,i-j,t2};
                        }
                    }
                }
            }
        }
        if(f[m][1]==INF) puts("Impossible");
        else{
            Ans="";print(m,1);
            Ans.pop_back();
            puts(Ans.c_str());
        }
    }
}
int main(){
    FILE1("string");
    cid=read(),T=read();
    while(T--) solve();
    return 0;
}