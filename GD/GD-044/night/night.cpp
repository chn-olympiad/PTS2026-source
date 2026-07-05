#include <bits/stdc++.h>
#define vector basic_string
#define pii array<int,2>
using namespace std;
int read(){
    int s=0,f=1;
    char ch=getchar();
    while(!isdigit(ch)){
        if(ch=='-') f=-1;
        ch=getchar();
    }
    while(isdigit(ch)){
        s=s*10+(ch-'0');
        ch=getchar();
    }
    return s*f;
}
bool St;
namespace KLY{
    vector<int>a,b;
    int fl;
    void dfs(vector<int>c,vector<int> ls){
        if(fl) return ;
        // printf("%lld ",(int)c.size());
        if(b==c){
            fl=1;
            puts("Yes");
            for(int v:ls) printf("%lld ",v);
            puts("");
            return ;
        }
        if(c.size()<=b.size()) return ;
        vector<int>d;
        int len=c.size();
        d+=c[len-2]^c[len-1];
        for(int i=0;i<len-2;i++) d+=c[i];
        ls+=2ll;
        dfs(d,ls);
        ls.pop_back(),d.clear();
        len=c.size();
        for(int i=2;i<len;i++) d+=c[i];
        d+=c[0]^c[1];
        ls+=1ll;
        dfs(d,ls);
        ls.pop_back();
    }
    int n,m;
    void solve(){
        n=read(),m=read(),fl=0;
        a=vector<int>(n,0ll),b=vector<int>(m,0ll);
        for(int &v:a) v=read();
        for(int &v:b) v=read();
        if(m==1){
            for(int v:a) b[0]^=v;
            if(b[0]) puts("No");
            else{
                puts("Yes");
                for(int i=0;i<n-1;i++) printf("1 ");puts("");
            }
            return ;
        }
        dfs(a,{});
        if(!fl) puts("No");
    }
}
int c,t;
bool Ed;
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    // clock_t st=clock();
    c=read(),t=read();
    while(t--) KLY::solve();
    // fprintf(stderr,"%.2lfs\n",(clock()-st)*1.0/CLOCKS_PER_SEC);
    // fprintf(stderr,"%.2lfMb\n",(&St-&Ed)/1048576.0);
    return 0;
}