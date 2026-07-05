#include<bits/stdc++.h>
#define int long long
#define N 250
using namespace std;
int t,n,m,c,a[N+5],b[N+5],opt[N+5];
deque<int>s,u;
int read(){
    int f=1,g=0;
    char ch=getchar();
    while(ch<'0'||ch>'9'){
        // cerr<<"ch=="<<ch<<"\n";
        if(ch=='-')f=-1;
        ch=getchar();
    }
    while('0'<=ch&&ch<='9'){
        g=g*10+ch-'0';
        ch=getchar();
    }
    return f*g;
}
void print(int x){
    if(x<0){
        putchar('-');
        x*=-1;
    }
    if(x>9)print(x/10);
    putchar(x%10+'0');
    return;
}
bool dfs(int x){
    if(clock()>=CLOCKS_PER_SEC*0.9){
        return 0;
    }
    if(x==m){
        bool flag=0;
        u=s;
        for(int i=1;i<=m;i++){
            if(u.front()!=b[i]){
                flag=1;
                break;
            }
            u.pop_front();
        }
        u=s;
        return !flag;
    }
    int u,v;
    opt[n-x+1]=1;
    u=s.front(),s.pop_front();
    v=s.front(),s.pop_front();
    s.push_back(u^v);
    if(dfs(x-1)){
        s.pop_back(),s.push_front(v),s.push_front(u);
        return 1;
    }
    s.pop_back(),s.push_front(v),s.push_front(u);
    opt[n-x+1]=2;
    u=s.back(),s.pop_back();
    v=s.back(),s.pop_back();
    s.push_front(u^v);
    if(dfs(x-1)){
        s.pop_front(),s.push_back(v),s.push_back(u);
        return 1;
    }
    s.pop_front(),s.push_back(v),s.push_back(u);
    return 0;
}
main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    c=read(),t=read();//cerr<<"t="<<t<<"\n";
    while(t--){
        n=read(),m=read();
        for(int i=1;i<=n;i++)a[i]=read();
        for(int i=1;i<=m;i++)b[i]=read();
        if(m==1){
            int sum=0;
            for(int i=1;i<=n;i++)sum^=a[i];
            if(sum==b[1]){
                printf("Yes\n");
                for(int i=1;i<=n-m;i++)print(1),putchar(' ');
                putchar('\n');
            }
            else printf("No\n");
            continue;
        }
        s.clear();
        for(int i=1;i<=n;i++)s.push_back(a[i]);
        if(dfs(n)){
            printf("Yes\n");
            for(int i=1;i<=n-m;i++)print(opt[i]),putchar(' ');
            putchar('\n');
        }
        else printf("No\n");
    }
    return 0;
}
/*
In the last hour, I don't have any idea 
*/