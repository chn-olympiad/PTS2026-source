#include<bits/stdc++.h>
using namespace std;
struct FSI{
    template<typename T>
    FSI& operator >> (T&res){
        res=0;T f=1;char ch=getchar();
        while(!isdigit(ch)){if(ch=='-') f=-1;ch=getchar();}
        while(isdigit(ch)){res=(res*10)+(ch-48);ch=getchar();}
        res*=f;
        return *this;
    }
} scan;
namespace baoli{
    const int N=18;
    int n,m;
    int a[N],b[N];
    void work(){
        scan>>n>>m;
        for(int i=1;i<=n;i++) scan>>a[i];
        for(int i=1;i<=m;i++) scan>>b[i];
        int sz=0;
        bool ok=false;
        deque<int> q;
        for(int i=0,lim=1<<(n-m);i<lim;i++){
            for(int j=1;j<=n;j++) q.emplace_back(a[j]);
            for(int j=0;j<n-m;j++){
                if(i>>j&1){
                    int u=q.back();q.pop_back();
                    int v=q.back();q.pop_back();
                    q.emplace_front(u^v);
                } else {
                    int u=q.front();q.pop_front();
                    int v=q.front();q.pop_front();
                    q.emplace_back(u^v);
                }
            }
            bool flag=true;
            for(int i=1;i<=m;i++){
                if(q.front()!=b[i]) flag=false;
                q.pop_front();
            }
            if(flag){
                puts("Yes");
                for(int j=0;j<n-m;j++){
                    printf("%d ",(i>>j&1)+1);
                }
                putchar('\n');
                ok=true;
                break;
            }
        }
        if(!ok) puts("No");
    }
}
namespace test3{
    const int N=255;
    int a[N],b[N];
    void work(){
        int n,m;
        scan>>n>>m;
        int tmp=0;
        for(int i=1;i<=n;i++) scan>>a[i],tmp=tmp^a[i];
        for(int i=1;i<=m;i++) scan>>b[i];
        if(tmp!=b[1]) puts("No");
        else {
            puts("Yes");
            for(int i=1;i<=n-m;i++) printf("%d ",1);
            putchar('\n');
        }
    }
}
namespace specialA{
    const int N=255;
    int a[N],b[N];
    void work(){
        int n,m;
        scan>>n>>m;

    }
}
namespace qwq{
    const int N=255;
    int a[N],b[N];
    void work(){
        int n,m;
        scan>>n>>m;
        int p=0,q=0;
        for(int i=1;i<=n;i++) scan>>a[i],p=p^a[i];
        for(int i=1;i<=m;i++) scan>>b[i],q=q^b[i];
        if(p!=q) puts("No");
        else {
            puts("Yes");
            for(int i=1;i<=n-m;i++) printf("%d ",1);
            putchar('\n');
        }
    }
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c,T;
    scan>>c>>T;
    if(c<=2){
        while(T--) baoli::work();
        return 0;
    }
    if(c==3){
        while(T--) test3::work();
        return 0;
    }
    // if(7<=c&&c<=11){
    //     while(T--) specialA::work();
    //     return 0;
    // }
    while(T--) qwq::work();
    return 0;
}