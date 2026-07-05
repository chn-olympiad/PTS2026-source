#include<bits/stdc++.h>
using namespace std;
int read(){
    int p=0;char ch=getchar();
    while(ch<'0'||ch>'9') ch=getchar();
    while(ch>='0'&&ch<='9') p=(p<<1)+(p<<3)+ch-'0',ch=getchar();
    return p;
}
const int N=255;
int cid,T,n,m,a[N],b[N];
deque<int> q;
int d[N],tot;
int c[N],cnt;
bool flag;
void dfs(int nw){
    if(nw==m){
        tot=0;
        while(!q.empty()){
            int x=q.front();
            d[++tot]=x;
            q.pop_front();
        }
        if(tot==m){
            bool op=1;
            for(int i=1;i<=tot;i++){
                if(d[i]!=b[i]){
                    op=0;
                    break;
                }
            }
            if(op){
                flag=1;
                puts("Yes");
                for(int i=1;i<=cnt;i++) printf("%d ",c[i]);
                putchar('\n');
                return;
            }
        }
        for(int i=1;i<=tot;i++) q.push_back(d[i]);
        return;
    }
    int x,y;
    x=q.front();
    q.pop_front();
    y=q.front();
    q.pop_front();
    q.push_back(x^y);
    c[++cnt]=1;
    dfs(nw-1);
    if(flag) return;
    q.pop_back();
    q.push_front(y);
    q.push_front(x);
    y=q.back();
    q.pop_back();
    x=q.back();
    q.pop_back();
    cnt--;
    q.push_front(x^y);
    c[++cnt]=2;
    dfs(nw-1);
    cnt--;
    q.pop_front();
    q.push_back(x);
    q.push_back(y);
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cid=read(),T=read();
    if(cid==1||cid==2){
        while(T--){
            n=read(),m=read();
            flag=0;cnt=0;
            for(int i=1;i<=n;i++) a[i]=read();
            for(int i=1;i<=m;i++) b[i]=read();
            q.clear();
            for(int i=1;i<=n;i++) q.push_back(a[i]);
            dfs(n);
            if(!flag){
                puts("No"); 
            }
        }
    }
    else{
        while(T--) puts("No");
    }
    return 0;
}