#include<bits/stdc++.h>
#define ll long long
using namespace std;
int n,m,cz[255];
deque<ll> a,b;
bool can;
void dfs(int u){
    if(can) return;
    if(a.size()==b.size()){
        if(a!=b) return; 
        can=true;
        printf("Yes\n");
        for(int i=1;i<=n-m;i++){
            printf("%d ",cz[i]);
        }
        printf("\n");
        return;
    }
    ll x,y;
    x=a.front(),a.pop_front();
    y=a.front(),a.pop_front();
    a.push_back(x^y);
    cz[u]=1;
    dfs(u+1);
    a.pop_back();
    a.push_front(y);
    a.push_front(x);

    x=a.back(),a.pop_back();
    y=a.back(),a.pop_back();
    a.push_front(x^y);
    cz[u]=2;
    dfs(u+1);
    a.pop_front();
    a.push_back(y);
    a.push_back(x);
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c,T;
    scanf("%d%d",&c,&T);
    while(T--){
        scanf("%d%d",&n,&m);
        ll A=0,B=0;
        for(int i=1;i<=n;i++){ll x;scanf("%lld",&x);a.push_back(x);A^=x;} 
        for(int i=1;i<=m;i++){ll x;scanf("%lld",&x);b.push_back(x);B^=x;}
        if(A!=B) printf("No\n");
        else if(m==1){
            ll x=0;
            while(a.size()){
                x^=a.front();
                a.pop_front();
            }
            if(x==b.front()){
                printf("Yes\n");
                for(int i=1;i<=n-1;i++) printf("1 ");
                printf("\n");
            }
            else printf("No\n");
        }
        else{
            can=false;
            dfs(1);
            if(can==false) printf("No\n");
        }
        a.clear();
        b.clear();
    }
    return 0;
}