#include <bits/stdc++.h>
using namespace std;
const int maxn=255;
int read(){
    int ret=0,f=1;char ch=getchar();
    while(!isdigit(ch)){if(ch=='-')f=-f;ch=getchar();}
    while( isdigit(ch)){ret=(ret<<3)+(ret<<1)+(ch&15);ch=getchar();}
    return ret*f;
}
int n,m,c,T;
namespace Sub1{
    int a[maxn],cur[maxn*3],tar[maxn];
    bool flg=0;
    void DFS(int l,int r,int s){
        if(flg) return ;
        if(r-l+1==m){
            bool res=1;
            for(int t=1;t<=m;++t){
                if(tar[t]!=cur[l-1+t]){
                    res=0;
                    break;
                }
            }
            if(res){
                printf("Yes\n");
                flg=1;
                for(int i=1;i<=n-m;++i){
                    if((s>>(n-m-i))&1){
                        printf("%d ",2);
                    }else{
                        printf("%d ",1);
                    }
                }
                printf("\n");
            }
            return ;
        }
        int h1=cur[l],h2=cur[l+1];
        cur[r+1]=cur[l]^cur[l+1];
        DFS(l+2,r+1,s<<1  );
        cur[l]=h1;cur[l+1]=h2;
        h1=cur[r];h2=cur[r-1];
        cur[l-1]=cur[r]^cur[r-1];
        DFS(l-1,r-2,s<<1|1);
        cur[r]=h1;cur[r-1]=h2;
        return ;
    }
    void main(){
        while(T--){
            n=read(),m=read();
            for(int i=1;i<=n;++i) a[i]=read();
            for(int i=1;i<=m;++i) tar[i]=read();
            for(int t=1;t<=n;++t) cur[n+t]=a[t];
            flg=0;DFS(n+1,2*n,0);
            if(!flg){
                printf("No\n");
            }
        }
    }
}
namespace Sub2{
    int a[maxn],tar[maxn],V1,V2;
    void main(){
        while(T--){
            n=read(),m=read();V1=V2=0;
            for(int i=1;i<=n;++i) a[i]=read();
            for(int i=1;i<=m;++i) tar[i]=read();
            for(int i=1;i<=n;++i) V1^=a[i];
            for(int i=1;i<=m;++i) V2^=tar[i];
            if(V1!=V2){
                printf("No\n");
            }else{
                printf("Yes\n");
                for(int i=1;i<=n-m;++i) printf("1 ");
                printf("\n");
            }
        }
    }
}
namespace Sub3{
    int a[maxn],tar[maxn],pre[maxn],l[maxn],r[maxn],num[maxn];
    void main(){
        while(T--){
            n=read(),m=read();
            for(int i=1;i<=n;++i) a[i]=read();
            for(int i=1;i<=n;++i) pre[i]=pre[i-1]^a[i];
            for(int i=1;i<=m;++i) tar[i]=read(),num[i]=0;
            bool flg=1;
            int i=4,j=4,V=a[i];
            while(i<=n&&j<=m&&a[i]==tar[j]){
                l[j]=r[j]=i;
                i++;j++;V=a[i];
            }
            for(int t=j;t<=m;++t){
                int R=i+3;
                while(R<=n&&(pre[R]^pre[i-1])!=tar[t]) R+=3;
                if(R<=n){
                    l[t]=i;r[t]=R;
                    i=R+1;
                }else flg=0;
            }
            if(i<=n){
                int v=0;
                for(int t=i;t<=n;++t) v^=a[t];
                if(v!=0||(n-i+1)%3!=0) flg=0;
            }
            if(!flg){
                printf("No\n");
            }else{
                printf("Yes\n");
                for(int t=m;t>=4;--t){
                    if(l[t]==r[t]) break;
                    if((r[t]-l[t]+1)&1){
                        for(int p=1;p<=(r[t]-l[t]+1)/2;++p){
                            printf("2 ");
                            num[t]++;
                        }
                        printf("1 2 ");num[t]+=2;
                    }else{
                        for(int p=1;p<=(r[t]-l[t]+1)/2;++p){
                            printf("2 ");
                            num[t]++;
                        }
                    }
                }
                for(int t=4;t<=m;++t){
                    if(l[t]==r[t]) continue;
                    while(num[t]<r[t]-l[t]){
                        if(num[t]+3<=r[t]-l[t]){
                            printf("1 1 2 ");
                            num[t]+=3;
                        }else{
                            printf("1 ");
                            num[t]+=1;
                        }
                    }
                }
                printf("\n");
            } 
        }
    }
}
namespace Sub4{
    int a[maxn],tar[maxn],pre[maxn],suf[maxn];
    void main(){
        while(T--){
            n=read(),m=read();
            for(int i=1;i<=n;++i) a[i]=read();
            for(int i=1;i<=m;++i) tar[i]=read();
            for(int i=1;i<=n;++i) pre[i]=pre[i-1]^a[i];
            if(pre[n]!=(tar[1]^tar[2])){
                printf("No\n");
                continue;
            }
            bool flg=0;
            for(int l=0;l<=n;++l){
                if(flg) break;
                for(int r=0;l+r<n;++r){
                    if(flg) break;
                    if(abs(r-l)%3==0) continue;
                    if((n-l-r)%3==0) continue;
                    if(abs(r-l)%3==1){
                        if((n-l-r)%3==1){
                            if(r>l){
                                if(tar[1]==(pre[n-r]^pre[l])){
                                    flg=1;printf("Yes\n");
                                    for(int i=1;i<=l;++i) printf("2 1 ");
                                    for(int i=1;i<=(r-l)/3;++i){
                                        printf("2 2 1 ");
                                    }
                                    for(int i=1;i<=(n-l-r)/3;++i){
                                        printf("1 1 2 ");
                                    }
                                    printf("\n");
                                }
                            }else{
                                if(tar[2]==(pre[n-r]^pre[l])){
                                    flg=1;printf("Yes\n");
                                    for(int i=1;i<=r;++i) printf("1 2 ");
                                    for(int i=1;i<=(l-r)/3;++i){
                                        printf("1 1 2 ");
                                    }
                                    for(int i=1;i<=(n-l-r)/3;++i){
                                        printf("2 2 1 ");
                                    }
                                    printf("\n");
                                }
                            }
                        }else{
                            if(r>l){
                                if(tar[2]==(pre[n-r]^pre[l])){
                                    flg=1;printf("Yes\n");
                                    for(int i=1;i<=l;++i) printf("2 1 ");
                                    for(int i=1;i<=(r-l)/3;++i){
                                        printf("2 2 1 ");
                                    }
                                    for(int i=1;i<=(n-l-r)/3;++i){
                                        printf("1 1 2 ");
                                    }
                                    printf("1\n");
                                }
                            }else{
                                if(tar[1]==(pre[n-r]^pre[l])){
                                    flg=1;printf("Yes\n");
                                    for(int i=1;i<=r;++i) printf("1 2 ");
                                    for(int i=1;i<=(l-r)/3;++i){
                                        printf("1 1 2 ");
                                    }
                                    for(int i=1;i<=(n-l-r)/3;++i){
                                        printf("2 2 1 ");
                                    }
                                    printf("2\n");
                                }
                            }
                        }
                    }else{
                        if((n-l-r)%3==1){
                            if(r>l){
                                if(tar[2]==(pre[n-r]^pre[l])){
                                    flg=1;printf("Yes\n");
                                    for(int i=1;i<=l;++i) printf("2 1 ");
                                    for(int i=1;i<=(r-l)/3;++i){
                                        printf("2 2 1 ");
                                    }
                                    printf("2 ");
                                    for(int i=1;i<=(n-l-r)/3;++i){
                                        printf("2 2 1 ");
                                    }
                                    printf("\n");
                                }
                            }else{
                                if(tar[1]==(pre[n-r]^pre[l])){
                                    flg=1;printf("Yes\n");
                                    for(int i=1;i<=r;++i) printf("1 2 ");
                                    for(int i=1;i<=(l-r)/3;++i){
                                        printf("1 1 2 ");
                                    }
                                    printf("1 ");
                                    for(int i=1;i<=(n-l-r)/3;++i){
                                        printf("1 1 2 ");
                                    }
                                    printf("\n");
                                }
                            }
                        }else{
                            if(r>l){
                                if(tar[1]==(pre[n-r]^pre[l])){
                                    flg=1;printf("Yes\n");
                                    for(int i=1;i<=l;++i) printf("2 1 ");
                                    for(int i=1;i<=(r-l)/3;++i){
                                        printf("2 2 1 ");
                                    }
                                    printf("2 ");
                                    for(int i=1;i<=(n-l-r)/3;++i){
                                        printf("2 2 1 ");
                                    }
                                    printf("2\n");
                                }
                            }else{
                                if(tar[2]==(pre[n-r]^pre[l])){
                                    flg=1;printf("Yes\n");
                                    for(int i=1;i<=r;++i) printf("1 2 ");
                                    for(int i=1;i<=(l-r)/3;++i){
                                        printf("1 1 2 ");
                                    }
                                    printf("1 ");
                                    for(int i=1;i<=(n-l-r)/3;++i){
                                        printf("1 1 2 ");
                                    }
                                    printf("1\n");
                                }
                            }
                        }
                    }
                }
            }
            if(!flg){
                printf("No\n");
            }
        }
    }
}
int a[maxn],tar[maxn],V1,V2;
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    c=read(),T=read();
    if(1<=c&&c<=2) Sub1::main();else
    if(3<=c&&c<=3) Sub2::main();else
    if(4<=c&&c<=6) Sub4::main();else
    if(7<=c&&c<=9) Sub3::main();else{
        while(T--){
            n=read(),m=read();
            for(int i=1;i<=n;++i) a[i]=read();
            for(int i=1;i<=m;++i) tar[i]=read();
            for(int i=1;i<=n;++i) V1^=a[i];
            for(int i=1;i<=m;++i) V2^=tar[i];
            bool flg=1;
            if(V1!=V2){
                flg=0;
            }
            if(n==m){
                for(int i=1;i<=n;++i){
                    if(a[i]!=tar[i]){
                        flg=0;
                    }
                }
            }
            if(!flg){
                printf("No\n");
            }else{
                printf("Yes\n");
                for(int t=1;t<=n-m;++t) printf("1 ");
                printf("\n");
            }
        }
    }
    return 0;
}