// night
#include<bits/stdc++.h>
using namespace std;
int read(){
    int x=0;bool f=1;
    char ch=getchar();
    for(;!isdigit(ch);ch=getchar())if(ch=='-')f=!f;
    for(; isdigit(ch);ch=getchar())x=(x<<3)+(x<<1)+(ch^48);
    return f?x:-x;
}
const int N=260;
int c,t;
int n,m;
int a[N],b[N];
bool check(int s){
    deque<int>q;
    for(int i=1;i<=n;i++)q.push_back(a[i]);
    for(int i=0;i<n-m;i++){
        if((s>>i)&1){
            int x=0;
            x^=q.back();q.pop_back();
            x^=q.back();q.pop_back();
            q.push_front(x);
        }
        else{
            int x=0;
            x^=q.front();q.pop_front();
            x^=q.front();q.pop_front();
            q.push_back(x);
        }
    }
    for(int i=1;i<=m;i++,q.pop_front()){
        if(b[i]!=q.front())return 0;
    }
    return 1;
}
void work(){
    n=read(),m=read();
    if(c==1||c==2){
        for(int i=1;i<=n;i++){
            a[i]=read();
        }
        for(int j=1;j<=m;j++){
            b[j]=read();
        }
        for(int i=0;i<(1<<n-m);i++){
            if(check(i)){
                puts("Yes");
                for(int j=0;j<n-m;j++){
                    printf("%d ",((i>>j)&1)+1);
                }
                puts("");
                return ;
            }
        }
        puts("No");
        return;
    }
    puts("No");
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    c=read(),t=read();
    while(t--)work();
    return 0;
}