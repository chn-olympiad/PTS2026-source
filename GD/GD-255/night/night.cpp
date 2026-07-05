#include<bits/stdc++.h>
#define ll long long
using namespace std;
namespace sub1_2{
    const int N=1005;
    int a[N],b[N];
    vector<int>rec;
    int n,m;
    int fin;
    void dfs(int l,int r){
        if(fin) return;
        if(r-l+1==m){
            bool bz=1;
            for(int i=l,j=1;i<=r;i++,j++)
                bz&=(a[i]==b[j]);
            if(bz){
                fin=1;
                printf("Yes\n");
                for(int x:rec)
                    printf("%d ",x);
                putchar('\n');
            }
            return;
        }
        int nx=a[r+1];
        a[r+1]=(a[l]^a[l+1]);
        rec.push_back(1);
        dfs(l+2,r+1);
        rec.pop_back();
        a[r+1]=nx;
        nx=a[l-1];
        a[l-1]=(a[r-1]^a[r]);
        rec.push_back(2);
        dfs(l-1,r-2);
        rec.pop_back();
        a[l-1]=nx;
    }
    void solve(){
        cin>>n>>m;
        for(int i=n+1;i<=n*2;i++)
            cin>>a[i];
        for(int i=1;i<=m;i++)
            cin>>b[i];
        int sum=0;
        for(int i=n+1;i<=n*2;i++)
            sum^=a[i];
        for(int i=1;i<=m;i++)
            sum^=b[i];
        if(sum){
            printf("No\n");
            return;
        }
        fin=0;
        rec.clear();
        dfs(n+1,n*2);
        if(!fin) printf("No\n");
    }
}
namespace sub3{
    void solve(){
        int n,m;
        cin>>n>>m;
        int sum=0;
        for(int i=1,x;i<=n;i++){
            scanf("%d",&x);
            sum^=x;
        }
        int nx;
        scanf("%d",&nx);
        if(sum!=nx) printf("No\n");
        else{
            printf("Yes\n");
            for(int i=1;i<n;i++)
                printf("1 ");
            putchar('\n');
        }
    }
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c,t;
    cin>>c>>t;
    for(;t;--t){
        if(c==3) sub3::solve();
        else sub1_2::solve();
    }
}