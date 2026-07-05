// industry
#include<bits/stdc++.h>
using namespace std;
int read(){
    int x=0;bool f=1;
    char ch=getchar();
    for(;!isdigit(ch);ch=getchar())if(ch=='-')f=!f;
    for(; isdigit(ch);ch=getchar())x=(x<<3)+(x<<1)+(ch^48);
    return f?x:-x;
}
int c;
const int N=1e5+5;
int n;
int h[N],cnt,to[N<<1],nxt[N<<1];
void add(int u,int v){
    to[++cnt]=v;
    nxt[cnt]=h[u];
    h[u]=cnt;
}
struct zjy{
    multiset<zjy>s;
    bool operator<(const zjy &o)const{
        auto i=s.begin(),j=o.s.begin();
        for(;i!=s.end()&&j!=o.s.end();i++,j++){
            if(!(*i==*j))return *j<*i;
        }
        if(i!=s.end()&&j==o.s.end())return 1;
        return 0;
    }
    bool operator==(const zjy &o)const{
        auto i=s.begin(),j=o.s.begin();
        for(;i!=s.end()&&j!=o.s.end();i++,j++){
            if(!(*i==*j))return 0;
        }
        if(i==s.end()&&j==o.s.end())return 1;
        return 0;
    }
};
zjy a[N];
multiset<zjy>rk;
void dfs(int u,int dad){
    a[u].s.clear();
    for(int e=h[u];e;e=nxt[e]){
        int v=to[e];
        if(v==dad)continue;
        dfs(v,u);
        a[u].s.insert(a[v]);
        for(auto i:a[v].s){
            a[u].s.insert(i);
        }
    }
    rk.insert(a[u]);
}
int m;
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    c=read();
    n=read();
    for(int i=1;i<n;i++){
        int u=read(),v=read();
        add(u,v),add(v,u);
    }
    m=read();
    while(m--){
        int s=read(),t=read(),ox=read(),oy=read(),r=read();
        rk.clear();
        dfs(s,s);
        int pos=0;
        for(auto i=rk.begin();i!=rk.end();i++){
            pos++;
            if(*i==a[t])break;
        }
        if(pos<=r)puts("1");
        else puts("0");
    }
    return 0;
}