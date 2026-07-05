#include<bits/stdc++.h>
#define reg register
#define ll long long
#define mp make_pair
#define pi pair<int,int>
#define db double
#define il inline
using namespace std;
il int read(){
    int x=0,f=1;char ch=getchar();
    while(ch<'0'||ch>'9')f=(ch=='-'?-1:f),ch=getchar();
    while(ch>='0'&&ch<='9')x=x*10+(ch-'0'),ch=getchar();
    return x*f;
}
const int N=255;
deque<int>q;
int opt,n,m;
int a[N],b[N];
void solve(){
    n=read(),m=read();
    for(reg int i=1;i<=n;i++){
        a[i]=read();
    }
    for(reg int i=1;i<=m;i++){
        b[i]=read();
    }
    if(opt<=2){
        bool flag=0;
        for(reg int i=0;i<(1<<(n-m));i++){
            while(!q.empty())q.pop_back();
            for(reg int j=1;j<=n;j++)
                q.push_back(a[j]);
            for(reg int j=1;j<=(n-m);j++){
                if(((i>>(j-1))&1)==0){
                    int u=q.front();q.pop_front();
                    int v=q.front();q.pop_front();
                    q.push_back(u^v);
                }else{
                    int u=q.back();q.pop_back();
                    int v=q.back();q.pop_back();
                    q.push_front(u^v);
                }
            }
            bool ok=1;
            for(reg int i=1;i<=m;i++){
                if(q.front()!=b[i])ok=0;
                q.pop_front();
            }
            if(ok){
                flag=1;
                printf("Yes\n");
                for(reg int j=0;j<n-m;j++)
                    printf("%d ",((i>>j)&1)+1);
                printf("\n");
                break;
            }
        }
        if(!flag)printf("No\n");
    }else if(opt<=3){
        int sum=a[1];
        for(reg int i=2;i<=n;i++)
            sum^=a[i];
        if(sum!=b[1])printf("No\n");
        else{
            printf("Yes\n");
            for(reg int i=1;i<n;i++)
                printf("1 ");
            printf("\n");
        }
    }else{
        int suma=a[1];
        for(reg int i=2;i<=n;i++)
            suma^=a[i];
        int sumb=b[1];
        for(reg int i=2;i<=m;i++)
            sumb^=b[i];
        if(suma==sumb){
            printf("Yes\n");
            for(reg int i=1;i<=n-m;i++)
                printf("1 ");
            printf("\n");
        }else{
            printf("No\n");
        }
    }
}
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    opt=read();
    int T=read();
    while(T--){solve();}
    return 0;
}
