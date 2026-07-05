#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
template<class T>
void in(T &x){
    x=0; int f=1; char c=getchar();
    while(c<'0'||c>'9'){
        if(c=='-') f=-1;
        c=getchar();
    }
    while(c>='0'&&c<='9'){
        x=x*10+c-'0';
        c=getchar();
    }
    x*=f;
}
const int N=255;
int c,t;
int n,m,a[N],b[N];
struct Deque{
    int a[N<<2],f,t;
    void init(){f=500,t=500;}
    int front(){return a[f];}
    int back(){return a[t-1];}
    void pop_front(){f++;}
    void pop_back(){t--;}
    void push_front(int x){a[--f]=x;}
    void push_back(int x){a[t++]=x;}
    bool chk(int *b){
        // for(int i=f;i<t;i++) printf("%d ",a[i]); putchar('\n');
        for(int i=f;i<t;i++)
            if(a[i]!=b[i-f+1]) return 0;
        return 1;
    }
}q;
int ans[N];
bool dfs(int len){
    if(len==m) return q.chk(b);
    ans[len]=1;
    int x=q.front(); q.pop_front();
    int y=q.front(); q.pop_front();
    q.push_back(x^y);
    if(dfs(len-1)) return 1;
    q.pop_back();
    q.push_front(y);
    q.push_front(x);

    ans[len]=2;
    x=q.back(); q.pop_back();
    y=q.back(); q.pop_back();
    q.push_front(x^y);
    if(dfs(len-1)) return 1;
    q.pop_front();
    q.push_back(y);
    q.push_back(x);
    return 0;
}
void work(){
    in(n); in(m);
    for(int i=1;i<=n;i++) in(a[i]);
    for(int i=1;i<=m;i++) in(b[i]);
    if(c<=2){
        q.init();
        for(int i=1;i<=n;i++) q.push_back(a[i]);
        if(dfs(n)){
            printf("Yes\n");
            for(int i=n;i>m;i--) printf("%d ",ans[i]);
            putchar('\n');
        }else printf("No\n");
    }else if(c==3){
        int tot=0;
        for(int i=1;i<=n;i++) tot^=a[i];
        if(tot==b[1]){
            printf("Yes\n");
            for(int i=1;i<n;i++) printf("1 ");
            putchar('\n');
        }else printf("No\n");
    }
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    in(c); in(t);
    while(t--) work();
    return 0;
}