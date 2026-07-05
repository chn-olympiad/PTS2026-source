#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int maxn=255;
int O;
int n,m,a[maxn],b[maxn];
bool Fl;vector<int>ans,res;
inline bool calc(){
    deque<int>d;
    for(int i=1;i<=n;++i) d.push_back(a[i]);
    for(auto x:ans){
        if(x==1){
            int a=d.front();d.pop_front();
            int b=d.front();d.pop_front();
            d.push_back(a^b);
        }
        else{
            int a=d.back();d.pop_back();
            int b=d.back();d.pop_back();
            d.push_front(a^b);
        }
    }
    for(int i=1;i<=m;++i){
        if(d.front()!=b[i]) return 0;
        d.pop_front();
    }
    return 1;
}
inline void dfs(int x){
    if(Fl) return;
    if(x>n-m){
        if(calc()) Fl=1,res=ans;
        return;
    }
    ans.push_back(1);
    dfs(x+1);
    ans.pop_back();
    ans.push_back(2);
    dfs(x+1);
    ans.pop_back();
}
inline void solve(){
    scanf("%d%d",&n,&m);
    for(int i=1;i<=n;++i){
        scanf("%d",&a[i]);
    }
    for(int i=1;i<=m;++i){
        scanf("%d",&b[i]);
    }
    int A=0,B=0;
    for(int i=1;i<=n;++i){
        A^=a[i];
    }
    for(int i=1;i<=m;++i){
        B^=b[i];
    }
    if(A!=B){
        printf("No\n");
        return;
    }
    if(O<=2){
        Fl=0;
        dfs(1);
        if(!Fl) printf("No\n");
        else{
            printf("Yes\n");
            for(auto x:res){
                printf("%d ",x);
            }
            putchar('\n');
        }
        return;
    }
    if(O==3){
        printf("Yes\n");
        for(int i=1;i<=n-m;++i){
            printf("%d%c",1," \n"[i==n-m]);
        }
        return;
    }
    printf("Yes\n");
    for(int i=1;i<=n-m;++i){
        printf("2%c"," \n"[i==n-m]);
    }
}
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int T;for(scanf("%d%d",&O,&T);T;--T) solve();
    return 0;
}
