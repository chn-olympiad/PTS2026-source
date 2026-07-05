#include<bits/stdc++.h>
#define raed read
#define Spa putchar(' ')
#define Nxt puts("")
#define Pline puts("--------------------")
namespace FastIO{
    int read_x,read_f,write_top;
    char read_char;
    int write_st[20];
    int read(int &x){
        x=0;
        read_f=1;
        read_char=getchar();
        while(!isdigit(read_char)){
            if(read_char=='-')read_f=-1;
            read_char=getchar();
        }
        while(isdigit(read_char)){
            x=(x<<1)+(x<<3)+(read_char-'0');
            read_char=getchar();
        }
        return x=x*read_f;
    }
    int read(){
        read_x=0;
        read_f=1;
        read_char=getchar();
        while(!isdigit(read_char)){
            if(read_char=='-')read_f=-1;
            read_char=getchar();
        }
        while(isdigit(read_char)){
            read_x=(read_x<<1)+(read_x<<3)+(read_char-'0');
            read_char=getchar();
        }
        return read_x*read_f;
    }
    void write(int x){
        if(x<0)putchar('-'),x=-x;
        do{
            write_st[++write_top]=x%10;
            x/=10;
        }while(x);
        while(write_top)putchar(write_st[write_top--]+'0');
    }
    void tomax(int &x,int y){
        if(x<y)x=y;
        return ;
    }
    void tomin(int &x,int y){
        if(x>y)x=y;
        return ;
    }
}
using namespace FastIO;
using namespace std;
int n,m;
int a[255],b[255];
bool checkin(int l,int r,int x){
    return l<=x&&x<=r;
}
namespace Subtask1{
int ans[20],opt[20];
deque<int>q[20];
void dfs(int p){
    if(p==n-m+1){
        for(int i=1;i<=m;i++)
            if(q[p-1][i-1]!=b[i])
                return ;
        for(int i=1;i<=n-m;i++)
            ans[i]=opt[i];
        return ;
    }
    int x,y;
    q[p]=q[p-1];
    x=q[p].front(),q[p].pop_front();
    y=q[p].front(),q[p].pop_front();
    q[p].push_back(x^y);
    opt[p]=1;
    dfs(p+1);
    q[p]=q[p-1];
    x=q[p].back(),q[p].pop_back();
    y=q[p].back(),q[p].pop_back();
    q[p].push_front(x^y);
    opt[p]=2;
    dfs(p+1);
}
void solve(){
    if(n==m){
        bool flag=1;
        for(int i=1;i<=n;i++)
            if(a[i]!=b[i])flag=0;
        if(flag)puts("Yes"),Nxt;
        else puts("No");
        return ;
    }
    q[0].clear();
    ans[1]=-1;
    for(int i=1;i<=n;i++)
        q[0].push_back(a[i]);
    dfs(1);
    if(~ans[1]){
        puts("Yes");
        for(int i=1;i<=n-m;i++)write(ans[i]),Spa;
        Nxt;
    }else puts("No");
}
}
namespace Subtask2{
void solve(){
    int sum=0;
    for(int i=1;i<=n;i++)
        sum^=a[i];
    if(sum==b[1]){
        puts("Yes");
        for(int i=1;i<n;i++)putchar('1'),Spa;
        Nxt;
    }else puts("No");
}
}
namespace Subtask3{
void solve(){
    puts("No");
}
}
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int type,t;
    read(type),read(t);
    while(t--){
        read(n),read(m);
        for(int i=1;i<=n;i++)read(a[i]);
        for(int i=1;i<=m;i++)read(b[i]);
        // Subtask1::solve();
        if(checkin(1,2,type))Subtask1::solve();
        if(checkin(3,3,type))Subtask2::solve();
        if(checkin(4,25,type))Subtask2::solve();
    }
}