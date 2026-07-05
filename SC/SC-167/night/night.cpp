#include<cstdio>
#include<vector>
#include<deque>
namespace bf{
    std::deque<int>A[16],B;
    int ans[16];
    bool fl;
    int n,m;
    void dfs(int step=1){
        if(step>n-m){
            if(A[step-1]==B&&!fl){
                fl=1;
                puts("Yes");
                for(int i=1;i<=n-m;i++)printf("%d ",ans[i]);puts("");
            }
            return;
        }
        A[step]=A[step-1],ans[step]=1;
        A[step].push_back(A[step].front()),A[step].pop_front(),A[step].back()^=A[step].front(),A[step].pop_front();
        dfs(step+1);

        A[step]=A[step-1],ans[step]=2;
        A[step].push_front(A[step].back()),A[step].pop_back(),A[step].front()^=A[step].back(),A[step].pop_back();
        dfs(step+1);
    }
    void solve(){
        scanf("%d%d",&n,&m);
        while(A[0].size())A[0].pop_back();
        while(B.size())B.pop_back();
        for(int i=1;i<=n;i++){
            int a;
            scanf("%d",&a);
            A[0].push_back(a);
        }
        for(int i=1;i<=m;i++){
            int a;
            scanf("%d",&a);
            B.push_back(a);
        }
        fl=0;
        dfs();
        if(!fl)puts("No");
    }
}
namespace solve1{
    int n,m,a,x;
    void solve(){
        scanf("%d%d",&n,&m),x=0;
        for(int i=1;i<=n+m;i++)scanf("%d",&a),x^=a;
        if(!x){
            puts("Yes");
            for(int i=1;i<=n-m;i++)printf("1 ");
            puts("");
        }
        else puts("No");
    }
}
namespace guess{
    int n,m,a[1005],b[1005],s[1005];
    bool f[1005][1005];
    bool chk(int x,int xx){
        if(xx<=n)return (xx-x)%3==1;
        if(x+1>n)return (xx-x)%3==2;
        int ll=n-x,rr=xx-n+1;
        return (ll%3==2&&rr%3==0)||(ll%3==1||rr%3==2);
    }
    void solve(){
        scanf("%d%d",&n,&m);
        for(int i=1;i<=n;i++)scanf("%d",&a[i]),a[i+n]=i;
        for(int i=1;i<=2*n;i++)s[i]=s[i-1]^a[i];
        for(int i=1;i<=m;i++)scanf("%d",&b[i]);
        for(int t=1;t<=n;t++){
            for(int i=1;i<=2*n;i++)for(int j=1;j<=m;j++)f[i][j]=0;
            f[t-1][0]=1;
            for(int i=t;i<t+n;i++)for(int j=1;j<=m;j++)for(int ii=t-1;ii<i;ii++)if(f[ii][j-1]&&(s[i]^s[ii])==b[j]&&chk(ii,i)){
                f[i][j]=1;
            }
            if(f[t+n-1][m]){
                puts("Yes");
                for(int i=1;i<=n-m;i++)printf("1 ");
                puts("");
                return;
            }
        }
        puts("No");
    }
}
int main(){
    int c,t;
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    scanf("%d%d",&c,&t);
    if(c<=2)while(t--)bf::solve();
    if(c==3)while(t--)solve1::solve();
    else while(t--)guess::solve();
}