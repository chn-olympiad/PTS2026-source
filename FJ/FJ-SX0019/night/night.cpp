#include <bits/stdc++.h>
using namespace std;
const int N=5100,mod=998244353;
int n,m;
int a[N],b[N];
deque <int> dq;
bool ans;
inline bool check(){
    for(int i=1;i<=m;i++)
        if(b[i]!=dq[i-1])
            return 0;
    return 1;
}
void dfs(int c,int s){
    if(ans)
        return ;
    if(c==n-m){
        if(check()){
            puts("Yes");
            for(int p=0;p<n-m;p++){
                printf("%d",1+((s>>p)&1));
                if(p!=n-m-1)
                    putchar(' ');
            }
            puts("");
            ans=1;
        }
        return ;
    }
    {
        int x=dq.front();
        dq.pop_front();
        int y=dq.front();
        dq.pop_front();
        dq.push_back(x^y);
        dfs(c+1,s);
        dq.pop_back();
        dq.push_front(y);
        dq.push_front(x);
    }
    {
        int x=dq.back();
        dq.pop_back();
        int y=dq.back();
        dq.pop_back();
        dq.push_front(x^y);
        dfs(c+1,s|(1<<c));
        dq.pop_front();
        dq.push_back(y);
        dq.push_back(x);
    }
}
void solve(){
    scanf("%d%d",&n,&m);
    for(int i=1;i<=n;i++)
        scanf("%d",&a[i]);
    for(int i=1;i<=m;i++)
        scanf("%d",&b[i]);
    if(n<=16){
        ans=0;
        dq.clear();
        for(int i=1;i<=n;i++)
            dq.push_back(a[i]);
        dfs(0,0);
        if(ans==0)
            puts("No");
        return ;
    }
    if(m==1){
        int x=0;
        for(int i=1;i<=n;i++)
            x^=a[i];
        if(x==b[1]){
            puts("Yes");
            for(int i=1;i<=n-m;i++)
                printf("1 ");
            puts("");
        }
        else
            puts("No");
        return ;
    }
    puts("No");
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int cid,T;
    scanf("%d%d",&cid,&T);
    while(T--)
        solve();
    return 0;
}