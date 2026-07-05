#include<bits/stdc++.h>
using namespace std;
const int N=255;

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

int n,m,a[N],b[N];

namespace solve1{
    int ans[N],t[N],c[N];
    bool check(){
        int l=n,r=n+n-1;
        for(int i=1;i<=n;++i)c[i+l-1]=a[i];
        for(int i=1;i<=n-m;++i){
            if(t[i]==1){
                c[++r]=c[l]^c[l+1];
                l+=2;
            }
            else{
                c[--l]=c[r]^c[r-1];
                r-=2;
            }
        }
        for(int i=1,j=l;i<=m;++i,++j){
            if(c[j]!=b[i])return 0;
        }
        return 1;
    }

    bool flag=0;
    void dfs(int d){
        if(flag)return;
        if(d==n-m+1){
            if(check()){
                for(int i=1;i<=n-m;++i)ans[i]=t[i];
                flag=1;
            }
            return;
        }
        t[d]=1;
        dfs(d+1);
        t[d]=2;
        dfs(d+1);
    }

    void solve1(){
        n=read();m=read();flag=0;
        for(int i=1;i<=n;++i)a[i]=read();
        for(int i=1;i<=m;++i)b[i]=read();
        dfs(1);
        if(flag){
            puts("Yes");
            for(int i=1;i<=n-m;++i){
                print(ans[i]);putchar(' ');
            }
            putchar('\n');
        }
        else{
            puts("No");
        }
    }
}

namespace solve2{
    void solve2(){
        n=read();m=read();
        for(int i=1;i<=n;++i)a[i]=read();
        for(int i=1;i<=m;++i)b[i]=read();
        int v=0;
        for(int i=1;i<=n;++i)
            v^=a[i];
        if(v==b[1]){
            puts("Yes");
            for(int i=1;i<n;++i)putchar('1'),putchar(' ');
            putchar('\n');
        }
        else 
            puts("No");
    }
}

void debug(){
    int n=read(),m=read();
    while(n+m>2||n==2||m==2){
        n+=m/2;m%=2;
        m+=n/2;n%=2;
    }
    if(n+m==2)puts("No");
    else if(n)puts("fir");
    else if(m)puts("end");
}

void putans(int n,int m){
    while(n+m>=2){
        while(m>1)putchar('2'),putchar(' '),++n,m-=2;
        while(n>1)putchar('1'),putchar(' '),++m,n-=2;
    }
}

void putans2(int n){
    while(n>4){
        printf("2 2 1 ");
        n-=3;
    }
    printf("2 2 ");
}

namespace solve3{
    int pre[N],suf[N];
    void solve3(){
        n=read();m=read();
        int v=0;
        for(int i=1;i<=n;++i)
            a[i]=read(),v^=a[i];
        for(int i=1;i<=m;++i)b[i]=read();
        if(v!=(b[1]^b[2])){
            puts("No");return;
        }
        pre[0]=0;
        for(int i=1;i<=n;++i)pre[i]=pre[i-1]^a[i];
        suf[n+1]=0;
        for(int i=n;i>=1;--i)suf[i]=suf[i+1]^a[i];
        for(int i=0;i<=n;++i){
            for(int j=0;j+i<n;++j){
                int val=pre[i]^suf[n-j+1];
                int p1=((i-j)%3+3)%3,p2=(n-i-j)%3;
                if(val==b[1]){
                    if(p1==1&&p2==1){
                        puts("Yes");
                        putans(i,j);
                        putans(0,n-i-j);
                        putchar('\n');
                        return;
                    }
                    else if(p1==2&&p2==2){
                        puts("Yes");
                        putans(i,j);
                        putans(n-i-j,0);
                        putchar('\n');
                        return;
                    }
                }
                if(val==b[2]){
                    if(p1==2&&p2==1){
                        puts("Yes");
                        putans(i,j);
                        putans(n-i-j,0);
                        putchar('\n');
                        return;
                    }
                    else if(p1==1&&p2==2){
                        puts("Yes");
                        putans(i,j);
                        putans(0,n-i-j);
                        putchar('\n');
                        return;
                    }
                }
            }
        }
        puts("No");
    }
}

namespace solve4{
    int s[N];
    void solve4(){
        n=read();m=read();
        int v=0;
        for(int i=1;i<=n;++i)
            a[i]=read(),v^=a[i];
        for(int i=1;i<=m;++i)
            b[i]=read(),v^=b[i];
        if(v!=0){
            puts("No");return;
        }
        s[0]=0;
        for(int i=1;i<=n;++i)s[i]=s[i-1]^a[i];
        int fir=0;
        for(int i=4;i<=m;++i){
            if(a[i]!=b[i]){
                fir=i;break;
            }
        }
        if(!fir)fir=m;
        for(int i=fir;i>=4;--i){
            int j=i,k=n;bool fg=1;
            for(j=m;j>i;--j){
                bool flag=0;
                for(int l=k-3;l>=i;l-=3){
                    if((s[k]^s[l-1])==b[j]){
                        k=l-1;
                        flag=1;
                        break;
                    }
                }
                if(!flag){
                    fg=0;
                    break;
                }
            }
            if(fg){
                if(k-i+1>=4&&(k-i+1)%3==1){
                    puts("Yes");
                    j=m,k=n;
                    for(;j>i;--j){
                        for(int l=k-3;l>=i;l-=3){
                            if((s[k]^s[l-1])==b[j]){
                                putans2(k-l+1);
                                k=l-1;
                                break;
                            }
                        }
                    }
                    putans2(k-i+1);
                    for(int l=i;l<=m;++l)putchar('1'),putchar(' ');
                    putchar('\n');
                    return;
                }
            }
        }
        puts("No");
    }
}

void solve5(){
    n=read();m=read();
    int v=0;
    for(int i=1;i<=n;++i)
        a[i]=read(),v^=a[i];
    for(int i=1;i<=m;++i)
        b[i]=read(),v^=b[i];
    if(v!=0){
        puts("No");return;
    }
    puts("Yes");
    for(int i=1;i<=n-m;++i)putchar('1'),putchar(' ');
    putchar('\n');
}

signed main(){
    // while(1)debug();
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c=read(),T=read();
    while(T--){
        if(c<=2)
            solve1::solve1();
        else if(c==3)
            solve2::solve2();
        else if(4<=c&&c<=6)
            solve3::solve3();
        else if(7<=c&&c<=11)
            solve4::solve4();
        else solve5();
    }
    return 0;
}
/*
0 100
10 2
1 2 3 4 5 6 7 8 9 10
15 4
*/