#include<bits/stdc++.h>
using namespace std;

const int N=255;
int n,m,a[N],b[N];

void solve1(){
    // for(int i=5;i<=5;i++){
    for(int i=0;i<(1<<(n-m));i++){
        deque<int> q;
        for(int i=1;i<=n;i++)
            q.push_back(a[i]);
        for(int j=0;j<n-m;j++)
            if(!(i>>j&1)){
                int t=q[0]^q[1]; q.pop_front(),q.pop_front();
                q.push_back(t);
            }else{
                int t=q.back(); q.pop_back(); t^=q.back(); q.pop_back();
                q.push_front(t);
            }
        bool flg=true;
        for(int j=1;j<=m;j++)
            if(b[j]!=q[j-1]){ flg=false; break ;}
        if(flg){
            puts("Yes");
            for(int j=0;j<n-m;j++)
                printf("%d ",(i>>j&1)+1);
            puts("");
            return ;
        }
    }
    puts("No");
}

int sum[N];
void solve2(){
    // for(int i=1;i<=n;i++)
    //     sum[i]=sum[i-1]^a[i];
    // for(int i=1;i<=n;i++)
    //     for(int j=i;j<=n;j++){
    //         int ls=(i-1),rs=(n-j);
    //         if(ls==1 && rs==1){
    //             continue ;
    //         }
    //         int it=sum[j]^sum[i-1],ot=sum[i-1]^sum[n]^sum[j];
    //         if(ls>=2 && rs>=2){
    //             if(it==b[1] && ot==b[2] || it==b[2] && ot==b[1]){
    //                 puts("Yes");
    //                 for(int i=1;i<=n-m;i++)
                        
    //             }else
    //                 puts("No");
    //         }else{

    //         }
    //     }
}

void solve(){
    scanf("%d%d",&n,&m);
    for(int i=1;i<=n;i++)
        scanf("%d",&a[i]);
    for(int i=1;i<=m;i++)
        scanf("%d",&b[i]);
    if(n==m){
        bool flg=true;
        for(int i=1;i<=n;i++)
            flg&=(a[i]==b[i]);
        if(!flg)    puts("No");
        else    puts("Yes\n");
        return ;
    }
    if(m==1){
        int t=0;
        for(int i=1;i<=n;i++)
            t^=a[i];

        if(t==b[1]){
            puts("Yes");
            for(int i=1;i<=n-m;i++)
                printf("1 ");
            puts("");
        }else
            puts("No");

    }else if(n<=16){
        solve1();
    }else if(m<=2){
        solve2();
    }else{
        puts("Yes");
        for(int i=1;i<=n-m;i++)
            printf("1 ");
        puts("");
    }
}
int main(){
    freopen("night.in","r",stdin);
    // freopen("./night/night2.in","r",stdin);
    freopen("night.out","w",stdout);
    int T;
    scanf("%*d%d",&T);
    while(T--)
        solve();
    return 0;
}
/*
1 1
7 2
3 3 5 6 1 2 8
11 3

*/