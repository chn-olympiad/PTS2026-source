#include<bits/stdc++.h>
using namespace std;
const int N=405,M=3005,inf=1e9;

int read(){
    int ans=0;
    char c=getchar();
    bool f=0;
    for(;!isdigit(c);c=getchar())if(c=='-')f=1;
    for(;isdigit(c);c=getchar())ans=(ans<<=1)+(ans<<2)+(c^48);
    return f?-ans:ans;
}

void print(int x){
    if(x<0)x=-x,putchar('-');
    if(x>9)print(x/10);
    putchar(x%10|48);
}

int n,k;
bool s[N];

void gets(){
    char c=getchar();
    while(c!='0'&&c!='1')c=getchar();
    for(int i=1;i<=n;++i)s[i]=c-'0',c=getchar();
}

namespace solve2{
    int f[M],g[M];

    void init(int n,int m){
        --n;
        f[0]=0;
        for(int i=1;i<=m;++i){
            f[i]=inf;
            for(int j=1;j<=n;++j){
                int v=j*(j+1)/2;
                if(v>i)break;
                if(f[i-v]+j+1<f[i]){
                    g[i]=j;
                    f[i]=f[i-v]+j+1;
                }
            }
            if(i>=n&&f[i-n]+1<=f[i]){
                f[i]=f[i-n]+1;
                g[i]=-1;
            }
        }
    }

    // int ans[M],cnt;

    void solve2(){
        n=read();k=read();gets();
        int sum=n*(n+1)/2-1;
        if(k<sum)return puts("Impossible"),void();
        k-=sum;
        init(n,k);
        for(int i=1;i<=n;++i)putchar('0');
        int p=k;
        while(p){
            if(g[p]==-1){
                putchar('0');
                p-=n-1;
            }
            else{
                putchar('1');
                for(int i=1;i<=g[p];++i)
                    putchar('0');
                p-=g[p]*(g[p]+1)/2;
            }
        }
        putchar('\n');
    }
}

namespace solve1{
    int m;
    bool t[N],ans[N],flag;

    bool check(int l,int r){
        for(int i=l,j=1;i<=r&&j<=n;++i,++j){
            if(s[j]!=t[i])
                if(t[i]<s[j])return 1;
                else return 0;
        }
        if(r-l+1<n)return 1;
        else return 0;
    }

    void dfs(int d){
        if(flag)return;
        if(d==m+1){
            bool f1=0;
            for(int i=1;i<=m-n+1;++i){
                bool f2=1;
                for(int j=1;j<=n;++j)
                    if(s[j]!=t[i+j-1]){f2=0;break;}
                if(f2){f1=1;break;}
            }
            if(!f1)return;
            int cnt=0;
            for(int i=1;i<=m;++i)
                for(int j=i;j<=m;++j)
                    cnt+=check(i,j);
            if(cnt==k){
                for(int i=1;i<=m;++i)
                    ans[i]=t[i];
                flag=1;
            }
            return;
        }
        t[d]=0;dfs(d+1);
        t[d]=1;dfs(d+1);
    }

    void solve1(){
        n=read();k=read();gets();flag=0;
        for(m=n;m<=15;++m){
            dfs(1);
            if(flag){
                for(int i=1;i<=m;++i)print(ans[i]);
                putchar('\n');return;
            }
        }
        puts("Impossible");
    }
}

namespace solve3{    
    int f[1000000],g[1000000];

    void init(int n,int m){
        f[0]=0;
        for(int i=1;i<=m;++i){
            f[i]=inf;
            for(int j=1;j<=n;++j){
                int v=j*(j+1)/2;
                if(v>i)break;
                if(f[i-v]+j+n<f[i]){
                    g[i]=j;
                    f[i]=f[i-v]+j+n;
                }
            }
        }
    }
    void solve3(){
        n=read();k=read();gets();
        int sum=n*(n+1)/2-1;
        if(k<sum)return puts("Impossible"),void();
        for(int len=n;1;++len){
            int plan=len*(len+1)/2-k;
            if(plan<=0)continue;
            if(plan>(len-n+1)*(len-n+2)/2){
                return puts("Impossible"),void();
            }
            init(n,sum);
            if(f[sum]<=len){
                int p=plan;
                while(p){
                    putchar('0');
                    for(int i=1;i<=g[p]+n-1;++i)
                        putchar('1');
                    p-=g[p]*(g[p]+1)/2;
                }
                for(int i=f[sum];i<=len;++i)putchar('0');
                putchar('\n');
                return;
            }
            // else break;
        }
        puts("Impossible");
    }
}


signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c=read(),T=read();
    while(T--){
        if(c<=3)
            solve1::solve1();
        else if(4<=c&&c<=6)
            solve2::solve2();
        else if(7<=c&&c<=9)
            solve3::solve3();
    }
    return 0;
}
/*
4 2
4 10
0000

4 10
0000
*/