#include<bits/stdc++.h>
using namespace std;
#define maxn 255
#define ll long long 
#define frp freopen
#define fio(in,out) frp(in,"r",stdin),frp(out,"w",stdout)
void bug(){cout<<endl;}
template<typename T,typename ... Ts>
void bug(T x,Ts ... y){cout<<x<<" ",bug(y...);}
template<typename T=int>
T read(){
    T res=0,f=1;char c;
    for(;(c=getchar())<'0'||c>'9';c=='-'?f=-f:0);
    while(c>='0'&&c<='9')res=(res<<3)+(res<<1)+c-'0',c=getchar();
    return res*f;
}
int n,m,a[maxn],b[maxn];
vector<int>v;
deque<int> q;
bool FL;
void dfs(deque<int> q){
    if(q.size()==m){
        int i=1;bool fl=1;
        while(q.size()){
            if(q.front()!=b[i])fl=0;
            q.pop_front(),++i;
        }
        if(fl){
            puts("Yes");FL=1;
            for(auto t:v)printf("%d ",t);puts("");
        }
        return;
    }
    deque<int>nw=q;
    int x=q.front();q.pop_front();
    int y=q.front();q.pop_front();
    q.push_back(x^y);
    v.push_back(1);
    dfs(q);
    v.erase(prev(v.end()));
    if(FL)return;
    q=nw;
    x=q.back();q.pop_back();
    y=q.back();q.pop_back();
    q.push_front(x^y);
    v.push_back(2);
    dfs(q);
    v.erase(prev(v.end()));

}
int main(){
    fio("night.in","night.out");
    read();
    int i,T=read();
    while(T--)
    {
        n=read(),m=read();FL=0;
        for(i=1;i<=n;++i)a[i]=read();
        for(i=1;i<=m;++i)b[i]=read();
        if(m==1){
            int s=0;
            for(i=1;i<=n;++i)s^=a[i];
            if(s==b[1]){
                puts("Yes");
                for(i=1;i<=n-1;++i)printf("1 ");puts("");
            }
            else puts("No");
            continue;
        }
        if(n<=16){
            while(q.size())q.pop_front();
            for(i=1;i<=n;++i)q.push_back(a[i]);
            v.clear();
            dfs(q);
            if(!FL)puts("No");
            continue;
        }
        int x=0,y=0;
        for(i=1;i<=n;++i)x^=a[i];
        for(i=1;i<=n;++i)y^=b[i];
        if(x!=y){
            puts("No");
            continue;
        }
        puts("Yes");
        for(i=1;i<=n-m;++i)printf("1 ");puts("");
    }
    return 0;
}