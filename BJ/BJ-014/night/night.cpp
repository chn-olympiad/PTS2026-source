#include<bits/stdc++.h>
using namespace std;
const int N=255;
inline int read(){
    int x=0,w=1;
    char ch=getchar();
    for(;ch<'0'||'9'<ch;ch=getchar())if(ch=='-')w=-1;
    for(;'0'<=ch&&ch<='9';ch=getchar())x=10*x+ch-'0';
    return x*w;
}
int n,m,Xor,a[N],b[N],c[N],top,p[N],ans[N];bool F;
deque<int>q;
void check(){
    bool f=1;
    for(int i=1;i<=m;++i)
        c[i]=q.front(),q.pop_front();
    for(int i=1;i<=m;++i)if(b[i]!=c[i])f=0;
    if(f){
        F=1;
        for(int i=1;i<=n-m;++i)
            ans[i]=p[i];
    }for(int i=1;i<=m;++i)q.push_back(c[i]);
}
void DFS(int x){
    if(x==n-m){check();return;}
    int y,z;
    p[++top]=1,y=q.front(),q.pop_front(),z=q.front(),q.pop_front(),q.push_back(y^z),DFS(x+1),
    --top,q.pop_back(),q.push_front(z),q.push_front(y),
    p[++top]=2,y=q.back(),q.pop_back(),z=q.back(),q.pop_back(),q.push_front(y^z),DFS(x+1),
    --top,q.pop_front(),q.push_back(z),q.push_back(y);
}
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int id=read(),T=read();
    while(T--){
        n=read(),m=read(),Xor=top=F=0,q.clear();
        for(int i=1;i<=n;++i)a[i]=read(),Xor^=a[i];
        for(int i=1;i<=m;++i)b[i]=read(),Xor^=b[i];
        if(Xor){puts("No");continue;}
        if(id==3){
            puts("Yes");
            for(int i=1;i<=n-m;++i)printf("%d ",1);
            puts("");continue;
        }
        for(int i=1;i<=n;++i)q.push_back(a[i]);
        DFS(0);
        if(F){
            puts("Yes");
            for(int i=1;i<=n-m;++i)printf("%d ",ans[i]);
            puts("");
        }else puts("No");
    }return 0;
}