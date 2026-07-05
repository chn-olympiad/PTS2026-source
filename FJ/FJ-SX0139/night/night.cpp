#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int cc,T,n,m,a[N],b[N],c[N],cou,d[N];
deque<int> Q;
void dfs(int x){
    /*cout<<"c : ";
    for(int i=1;i<=n-x;i++){
        c[i]=Q.front();Q.pop_front();
        cout<<c[i]<<" ";
    }
    cout<<endl;*/
    //for(int i=1;i<=n-x;i++) Q.push_back(c[i]);
    if(cou) return;
    if(x==n-m){
        int flag=1;
        for(int i=1;i<=m;i++){
            int p=Q.front();Q.pop_front();
            c[i]=p;
            if(p!=b[i]){
                flag=0;
                for(int j=i;j>=1;j--) Q.push_front(c[j]);
                break;
            }
        }
        if(!flag) return;
        cou=1;
        puts("Yes");
        for(int i=0;i<x;i++) printf("%d ",d[i]);puts("");
        return; 
    }
    int a=Q.front();Q.pop_front();
    int b=Q.front();Q.pop_front();
    Q.push_back(a^b),d[x]=1;
    dfs(x+1);
    if(cou) return;
    Q.pop_back(),Q.push_front(b),Q.push_front(a);
    a=Q.back();Q.pop_back();
    b=Q.back();Q.pop_back();
    Q.push_front(a^b),d[x]=2;
    dfs(x+1);
    if(cou) return;
    Q.pop_front(),Q.push_back(b),Q.push_back(a);
}
void solve(){
    scanf("%d%d",&n,&m);
    for(int i=1;i<=n;i++) scanf("%d",&a[i]);
    for(int i=1;i<=m;i++) scanf("%d",&b[i]);
    if(m==1){
        int res=0;
        for(int i=1;i<=n;i++) res^=a[i];
        if(res==b[1]){
            puts("Yes");
            for(int i=1;i<n;i++) printf("1 ");
            puts("");
        }else puts("No");
        return;
    }
    if(n<=16){
        while(!Q.empty()) Q.pop_back();
        for(int i=1;i<=n;i++) Q.push_back(a[i]);
        cou=0,dfs(0);
        if(!cou) puts("No");
        return;
    }
    int s1=0,s2=0;
    for(int i=1;i<=n;i++) s1^=a[i];
    for(int i=1;i<=m;i++) s2^=b[i];
    if(s1==s2){
        puts("Yes");
        for(int i=1;i<=n-m;i++) printf("1 ");
        puts("");
    }else puts("No");
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    scanf("%d%d",&cc,&T);
    while(T--) solve();
    return 0;
}
/*
0 3
2 2
1 2
1 2
3 2
3 4 2
6 3
5 3
2 3 4 5 6
6 1 1
*/