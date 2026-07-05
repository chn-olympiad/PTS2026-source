#include<bits/stdc++.h>
using namespace std;
const int N=255;
int test_id,T,n,m,a[N],b[N];
namespace sub1{
    int cnt;
    deque<int> dq;
    bool check(int S){
        while(dq.size()) dq.pop_back();
        for(int i=1;i<=n;i++) dq.push_back(a[i]);
        for(int i=0;i<cnt;i++){
            int x,y;
            if(S>>i&1){
                x=dq.front(),dq.pop_front();
                y=dq.front(),dq.pop_front();
                dq.push_back(x^y);
            }
            else{
                x=dq.back(),dq.pop_back();
                y=dq.back(),dq.pop_back();
                dq.push_front(x^y);
            }
        }
        for(int i=m;i>=1;i--){
            int x=dq.back(); dq.pop_back();
            if(x!=b[i]) return false;
        }
        return true;
    }
    void work(){
        cnt=n-m;
        for(int S=0;S<(1<<cnt);S++){
            if(check(S)){
                puts("Yes");
                for(int i=0;i<cnt;i++) 
                    if(S>>i&1) putchar('1'),putchar(' ');
                    else putchar('2'),putchar(' ');
                puts("");
                return;
            }
        }
        puts("No");
    }
}
namespace sub2{
    bool f[N][N][2]; 
    int g[N][N][2],sum[N];
    int get(int l,int r){ return sum[r]^sum[l-1]; }
    void Init(){
        f[1][0][0]=f[0][1][1]=true;
        for(int s=2;s<N;s++){
            for(int x=0;x<=s;x++){
                int y=s-x;
                for(int o:{0,1}){
                    if(x>=2){
                        if(f[x-2][y+1][o]) f[x][y][o]=true,g[x][y][o]=1;
                    } 
                    if(y>=2){
                        if(f[x+1][y-2][o]) f[x][y][o]=true,g[x][y][o]=2;
                    }
                }
            }
        }
    }
    void dfs(int x,int y,int o){
        if(x+y==1) return;
        if(g[x][y][o]==1) putchar('1'),putchar(' '),dfs(x-2,y+1,o);
        else putchar('2'),putchar(' '),dfs(x+1,y-2,o);
    }
    void work(){
        for(int i=1;i<=n;i++) sum[i]=sum[i-1]^a[i];
        for(int l=1;l<=n;l++){
            for(int r=l;r<=n;r++){
                if(l==1&&r==n) continue;
                if(get(l,r)==b[1]){
                    if(f[l-1][n-r][0]&&f[0][r-l+1][0]){
                        puts("Yes");
                        dfs(l-1,n-r,0),dfs(0,r-l+1,0);
                        puts("");
                        return;
                    }
                    if(f[l-1][n-r][1]&&f[r-l+1][0][0]){
                        puts("Yes");
                        dfs(l-1,n-r,1),dfs(r-l+1,0,0);
                        puts("");
                        return;
                    }
                }
                if(get(l,r)==b[2]){
                    if(f[l-1][n-r][0]&&f[0][r-l+1][1]){
                        puts("Yes");
                        dfs(l-1,n-r,0),dfs(0,r-l+1,1);
                        puts("");
                        return;                        
                    }
                    if(f[l-1][n-r][1]&&f[r-l+1][0][1]){
                        puts("Yes");
                        dfs(l-1,n-r,1),dfs(r-l+1,0,1);
                        puts("");
                        return;
                    }                    
                }
            }
        }
        puts("No");
    }
}
void Main(){
    cin>>n>>m;
    int sum1=0,sum2=0;
    for(int i=1;i<=n;i++) cin>>a[i],sum1^=a[i];
    for(int i=1;i<=m;i++) cin>>b[i],sum2^=b[i];
    if(sum1!=sum2){
        puts("No");
        return;
    }
    if(m==1){
        puts("Yes");
        for(int i=1;i<=n-m;i++) putchar('1'),putchar(' ');
        puts("");
        return;
    }
    if(n==m){
        bool flag=true;
        for(int i=1;i<=n;i++) if(a[i]!=b[i]) flag=false;
        if(!flag) puts("No");
        else puts("Yes"),puts("");
        return;
    } 
    if(test_id<=2) sub1::work();
    else if(m==2) sub2::work();
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(false); cin.tie(0);
    cin>>test_id>>T;
    sub2::Init();
    while(T--) Main();
    return 0;
}
