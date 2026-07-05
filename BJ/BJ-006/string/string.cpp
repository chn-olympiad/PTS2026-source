#include<bits/stdc++.h>

struct SubSmall{
    int n,k;
    int s;
    static const int lim=15;
    void run(){
        std::cin>>n>>k;
        s=0;
        for(int i=0;i<n;i++){
            char c; std::cin>>c; int r=c-'0';
            s=(s<<1)|r;
        }
        for(int i=n;i<=lim;i++){
            for(int j=0;j<(1<<i);j++){
                bool sub=false;
                for(int x=0;x<=i-n;x++){
                    if(((j>>x)&((1<<n)-1))==s){
                        sub=true; break;
                    }
                }
                if(!sub) continue;
                int cnt=0;
                for(int x=1;x<=i;x++){
                    for(int y=0;y<x;y++){
                        int v=(j&((1<<x)-1))>>y;
                        if(x-y>=n){
                            v>>=(x-y-n);
                            if(v<s) cnt++;
                        }else{
                            if(v<=(s>>(n-x+y))) cnt++;
                        }
                    }
                }
                if(cnt==k){
                    for(int x=i-1;x>=0;x--){
                        std::cout<<((j>>x)&1);
                    }
                    std::cout<<'\n';
                    return;
                }
            }
        }
        std::cout<<"Impossible"<<'\n';
        return;
    }
    int main(){
        int T; std::cin>>T;
        for(int i=1;i<=T;i++) run();
        return 0;
    }
}sub_small;

struct SubAll0{
    int n,k;
    int ok[2005],pre[2005];

    int f(int x){
        if(x<n) return x*(x+1)/2;
        return (x-n+2+x)*(n-1)/2;
    }
    void run(){
        std::cin>>n>>k;
        for(int i=1;i<=n;i++){
            char _; std::cin>>_;
        }
        if(n==1||k<f(n)) return (void)(std::cout<<"Impossible"<<'\n');
        memset(ok,0x3f,sizeof(ok));
        memset(pre,0,sizeof(pre));
        ok[0]=-1;
        for(int i=f(n);i<=k;i++){
            for(int j=1;j<=i;j++){
                if(f(j)>i) break;
                if(ok[i-f(j)]+j+1<ok[i]){
                    ok[i]=ok[i-f(j)]+j+1;
                    pre[i]=j;
                }
            }
        }
        int now=k;
        while(true){
            for(int i=1;i<=pre[now];i++){
                std::cout<<0;
            }
            now-=f(pre[now]);
            if(!now) break;
            std::cout<<1;
        }
        std::cout<<'\n';
    }
    int main(){
        int T; std::cin>>T;
        for(int i=1;i<=T;i++) run();
        return 0;
    }
}sub_all_0;

struct SubAll1{
    int n,k;
    std::bitset<3005> f[3005][55][2];
    
    void run(){
        std::cin>>n>>k;
        for(int i=1;i<=n;i++){
            char _; std::cin>>_;
        }
        for(int i=0;i<=k+1;i++){
            for(int j=0;j<=n;j++) f[i][j][0].reset(),f[i][j][1].reset();
        }
        f[0][0][0][0]=1;
        for(int i=1;i<=k+1;i++){
            for(int j=0;j<=n;j++){
                f[i][0][0]|=f[i-1][j][0]<<i;
                f[i][0][1]|=f[i-1][j][1]<<i;

                int d=i;
                if(i>=n&&j>=n-1) d-=(i-n+1);
                f[i][std::min(j+1,n)][j>=n-1]|=f[i-1][j][0]<<d;
                f[i][std::min(j+1,n)][1]|=f[i-1][j][1]<<d;
            }
            for(int j=0;j<=n;j++){
                if(f[i][j][1][k]){
                    int cnt=k; int l=j; int o=1;
                    for(int x=i;x>=1;x--){
                        assert(f[x][l][o][cnt]);
                        if(l){
                            if(l==n){
                                cnt-=n-1;
                                if(f[x-1][n][0][cnt]){
                                    l=n; o=0;
                                }else if(o&&f[x-1][n][1][cnt]){
                                    l=n; o=1;
                                }else if(f[x-1][n-1][0][cnt]){
                                    l=n-1; o=0;
                                }else if(o&&f[x-1][n-1][1][cnt]){
                                    l=n-1; o=1;
                                }
                            }else --l,cnt-=x;
                            std::cout<<1;
                        }else{
                            std::cout<<0;
                            cnt-=x;
                            for(int y=0;y<=n;y++){
                                if(o){
                                    if(f[x-1][y][1][cnt]){
                                        l=y;
                                    }
                                }else{
                                    if(f[x-1][y][0][cnt]){
                                        l=y;
                                    }
                                }
                            }
                        }
                    }
                    std::cout<<'\n';
                    return;
                }
            }
        }
        std::cout<<"Impossible"<<'\n';
        return;
    }
    int main(){
        int T; std::cin>>T;
        while(T--) run();
        return 0;
    }
}sub_all_1;

int c;
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    
    std::ios::sync_with_stdio(false);
    std::cin.tie(0),std::cout.tie(0);
    
    std::cin>>c;
    if(c<=3){
        return sub_small.main();
    }else if(c>=4&&c<=6){
        return sub_all_0.main();
    }else if(c>=7&&c<=9){
        return sub_all_1.main();
    }
    return 0;
}