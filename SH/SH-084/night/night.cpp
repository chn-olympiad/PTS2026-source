#include<iostream>
#include<deque>
#include<vector>
using namespace std;
using ll=long long;
const int MAXN=255;
int n,m;
int a[MAXN],b[MAXN];
deque<int> q;
void solve(){
    scanf("%d %d",&n,&m);
    int xora=0,xorb=0;
    for(int i=1;i<=n;i++){
        scanf("%d",&a[i]);
        xora^=a[i];
    }
    for(int i=1;i<=m;i++){
        scanf("%d",&b[i]);
        xorb^=b[i];
    }
    if(xora!=xorb){
        printf("No\n");
        return;
    }
    if(m==1){
        printf("Yes\n");
        for(int i=1;i<n;i++){
            printf("1 ");
        }
        printf("\n");
        return;
    }
    // if(m==2){
    //     int ida=-1;
    //     int idb=-1;
    //     for(int i=1;i<=n;i++){
    //         if(a[i]==b[1]){
    //             ida=i;
    //             idb=1;
    //             break;
    //         }
    //         if(a[i]==b[2]){
    //             ida=i;
    //             idb=2;
    //             break;
    //         }
    //     }
    //     return;
    // }
    int qu=n-m;
    if(qu==0){
        bool ok=true;
        for(int i=1;i<=n;i++){
            if(a[i]!=b[i]){
                ok=false;
            }
        }
        if(ok){
            printf("Yes\n\n");
        }else{
            printf("No\n");
        }
        return;
    }
    for(int i=0;i<(1<<qu);i++){
        while(!q.empty()){
            q.pop_back();
        }
        for(int j=1;j<=n;j++){
            q.push_back(a[j]);
        }
        // cerr<<"####"<<i<<"\n";
        // for(int j=0;j<n;j++){
        //     cerr<<q[j]<<" ";
        // }
        // cerr<<"\n";
        for(int j=0;j<qu;j++){
            if((i>>j)&1){
                int x=q.front();
                q.pop_front();
                x^=q.front();
                q.pop_front();
                q.push_back(x);
            }else{
                int x=q.back();
                q.pop_back();
                x^=q.back();
                q.pop_back();
                q.push_front(x);
            }
        }
        // for(int j=0;j<m;j++){
        //     cerr<<q[j]<<" ";
        // }
        // cerr<<"\n";
        bool ok=true;
        for(int j=0;j<m;j++){
            if(q[j]!=b[j+1]){
                ok=false;
                break;
            }
        }
        if(!ok){
            continue;
        }
        printf("Yes\n");
        for(int j=0;j<qu;j++){
            if((i>>j)&1){
                printf("1 ");
            }else{
                printf("2 ");
            }
        }
        printf("\n");
        return;
    }
    printf("No\n");
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c,T;
    scanf("%d %d",&c,&T);
    while(T--){
        solve();
    }
    return 0;
}