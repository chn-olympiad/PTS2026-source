#include<bits/stdc++.h>
using namespace std;
const int N=209;
int C,T,n,m,nw,la,a[N],b[N],c[N],d[N];
void solve1(){
    nw=4;
    la=3;
    d[3]=3;
    for(int i=4;i<=n;i++){
        if((i-la)%3==1&&nw<=m&&(c[i]^c[la])==b[nw]){
            d[nw]=i;
            nw++;
            la=i;
        }
    }
    if(c[n]!=c[la]||(n-la)%3!=0||nw<m){
        puts("No");
        return;
    }
    nw--;
    d[nw]=n;
//    for(int i=3;i<=nw;i++)cout<<d[i]<<" ";
//    cout<<endl;
    la=n;
    puts("Yes");
    for(int i=nw;i>3;i--){
//            cout<<i<<"a"<<la<<" "<<d[i-1]<<" "<<nw<<endl;
        while(la>d[i-1]+4){
            printf("2 2 1 ");
            la-=3;
        }
        printf("2 2 ");
        la-=4;
    }
    for(int i=4;i<=nw;i++){
        printf("1 ");
    }
    puts("");
}
int p,fl,e[N];
void dfs(int x){
    if(x==p+1){
        deque<int> q;
        for(int i=1;i<=n;i++)q.push_back(a[i]);
        for(int i=1;i<=p;i++){
            if(d[i]==1){
                int tt=q.front();
                q.pop_front();
                int mm=q.front();
                q.pop_front();
                q.push_back(tt^mm);
            }
            else{
                int tt=q.back();
                q.pop_back();
                int mm=q.back();
                q.pop_back();
                q.push_front(tt^mm);
            }
        }
        for(int i=1;i<=m;i++){
            if(b[i]!=q.front())return;
            q.pop_front();
        }
        fl=1;
        for(int i=1;i<=p;i++)e[i]=d[i];
        return;
    }
    d[x]=1;
    dfs(x+1);
    d[x]=2;
    dfs(x+1);
}
void solve2(){
    while(T--){
        scanf("%d%d",&n,&m);
        for(int i=1;i<=n;i++){
            scanf("%d",a+i);
        }
        for(int i=1;i<=m;i++){
            scanf("%d",b+i);
        }
        p=n-m;
        fl=0;
        dfs(1);
        if(!fl)puts("No");
        else{
            puts("Yes");
            for(int i=1;i<=n-m;i++){
                printf("%d ",e[i]);
            }
            puts("");
        }
    }
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    scanf("%d%d",&C,&T);
    if(C<=2){
        solve2();
        return 0;
    }
    while(T--){
        scanf("%d%d",&n,&m);
        c[0]=0;
        for(int i=1;i<=n;i++){
            scanf("%d",a+i);
            c[i]=c[i-1]^a[i];
        }
        for(int i=1;i<=m;i++){
            scanf("%d",b+i);
        }
        if(m==1){
            if(b[1]==c[n]){
                puts("Yes");
                for(int i=1;i<=n-m;i++)printf("2 ");
                puts("");
            }
            else puts("No");
            continue;
        }
        if(C>=7&&C<=11){
            solve1();
            continue;
        }
    }
}
