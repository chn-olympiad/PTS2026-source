#include<bits/stdc++.h>

struct SubSmall{
    int n,m,T;
    int a[255],b[255];
    int qu[255],fr,bk;

    void run(){
        std::cin>>n>>m;
        for(int i=1;i<=n;i++) std::cin>>a[i];
        for(int i=1;i<=m;i++) std::cin>>b[i];
        for(int i=0;i<(1<<(n-m));i++){
            if(m==1&&(i>=(1<<(n-m-1)))) break;
            fr=100; bk=fr+n-1;
            for(int j=1;j<=n;j++){
                qu[fr+j-1]=a[j]; }
            for(int x=0;x<(n-m);x++){
                if((i>>x)&1){
                    int x=qu[fr++]; int y=qu[fr++];
                    qu[++bk]=x^y;
                }else{
                    int x=qu[bk--]; int y=qu[bk--];
                    qu[--fr]=x^y;
                }
            }
            bool ok=true;
            for(int x=1;x<=m;x++){
                if(b[x]!=qu[fr+x-1]){
                    ok=false;
                }
            }
            if(!ok) continue;
            std::cout<<"Yes"<<'\n';
            for(int x=0;x<(n-m);x++){
                if((i>>x)&1) std::cout<<1<<' ';
                else std::cout<<2<<' ';
            }
            std::cout<<'\n';
            return;
        }
        std::cout<<"No"<<'\n';
        return;
    }
    int main(){
        std::cin>>T; while(T--) run();
        return 0;
    }
}sub_small;

struct SubMeq1{
    int n,m;
    int a[255],b[255];
    void run(){
        std::cin>>n>>m;
        int sma,smb; sma=smb=0;
        for(int i=1;i<=n;i++){
            std::cin>>a[i];
            sma^=a[i];
        }
        for(int i=1;i<=m;i++){
            std::cin>>b[i];
            smb^=b[i];
        }
        if(sma==smb){
            std::cout<<"Yes"<<'\n';
            for(int i=1;i<=n-m;i++) std::cout<<1<<' ';
            std::cout<<'\n';
        }else std::cout<<"No"<<'\n';
        return;
    }
    int main(){
        int T; std::cin>>T;
        while(T--) run();
        return 0;
    }
}sub_m_eq_1;

struct SubMeq2{
    static const int N=305;
    static const int L=250;
    int f[N][N][N][2];
    void trans(int i,int l0,int r0,int o0,int l,int r,int o,int x){
        if(f[i-1][l0][r0][o0]){
            f[i][l][r][o]=x;
            return;
        }
        return;
    }
    void prebuild(){
        memset(f,0,sizeof(f));
        f[2][1][1][0]=1;
        f[2][2][2][1]=1;
        for(int i=3;i<=L;i++){
            for(int l=1;l<=i;l++){
                for(int r=l;r<=i;r++){
                    for(int o=0;o<=1;o++){
                        if(l==1&&r==i) continue;
                        if(l==1){
                            if(r==2){
                                trans(i,i-1,i-1,o,1,2,o,1);
                            }else if(r>2){
                                trans(i,r-1,i-2,o^1,1,r,o,1);
                            }
                            if(r+2<=n){
                                trans(i,2,r+1,o,1,r,o,2);
                            }
                        }else if(r==i){
                            if(l==i-1){
                                trans(i,1,1,o,i-1,i,o,2);
                            }else if(l<i-1){
                                trans(i,2,l,o^1,l,i,o,2);
                            }
                            if(l>2){
                                trans(i,l-2,r-2,o,l,i,o,1);
                            }
                        }else{
                            if(l>2){
                                trans(i,l-2,r-2,o,l,r,o,1);
                            }
                            if(r+2<=i){
                                trans(i,l+1,r+1,o,l,r,o,2);
                            }
                        }
                    }
                }
            }
        }
        return;
    }

    int n,m;
    int a[255],b[255];
    int qu[1005],fr,bk;
    void run(){
        std::cin>>n>>m; int sma,smb; sma=smb=0;
        for(int i=1;i<=n;i++) std::cin>>a[i],sma^=a[i];
        for(int i=1;i<=m;i++) std::cin>>b[i],smb^=b[i];
        if(sma!=smb) return (void)(std::cout<<"No"<<'\n');
        for(int l=1;l<=n;l++){
            int cnt=0;
            for(int r=l;r<=n;r++){
                cnt^=a[r];
                if(cnt==b[1]&&f[n][l][r][0]){
                    fr=2*n+1,bk=3*n;
                    for(int i=1;i<=n;i++){
                        qu[2*n+i]=1^(l<=i&&i<=r);
                    }
                    std::cout<<"Yes"<<'\n';
                    for(int i=n;i>m;i--){
                        int o=qu[fr]^1;
                        int l=bk+1,r=fr-1;
                        for(int j=fr;j<=bk;j++) if(qu[j]==o){
                            l=std::min(l,j),r=std::max(r,j);
                        }
                        int use=f[i][l-fr+1][r-fr+1][o];
                        if(use==1){
                            ++bk; qu[bk]=qu[fr]; fr+=2;
                        }else{
                            --fr; qu[fr]=qu[bk]; bk-=2;
                        }
                        std::cout<<use<<' ';
                    }
                    std::cout<<'\n';
                    return;
                }
                if(cnt==b[2]&&f[n][l][r][1]){
                    fr=2*n+1,bk=3*n;
                    for(int i=1;i<=n;i++){
                        qu[2*n+i]=(l<=i&&i<=r);
                    }
                    std::cout<<"Yes"<<'\n';
                    for(int i=n;i>m;i--){
                        int o=qu[fr]^1;
                        int l=bk+1,r=fr-1;
                        for(int j=fr;j<=bk;j++) if(qu[j]==o){
                            l=std::min(l,j),r=std::max(r,j);
                        }
                        int use=f[i][l-fr+1][r-fr+1][o];
                        if(use==1){
                            ++bk; qu[bk]=qu[fr]; fr+=2;
                        }else{
                            --fr; qu[fr]=qu[bk]; bk-=2;
                        }
                        std::cout<<use<<' ';
                    }
                    std::cout<<'\n';
                    return;
                }
            }
        }
        std::cout<<"No"<<'\n';
        return;
    }

    int main(){
        int T; std::cin>>T;
        prebuild();
        for(int i=1;i<=T;i++) run();
        return 0;
    }
}sub_m_eq_2;

struct SubStrange{
    static const int N=255;

    int n,m; 
    int a[N],b[N];
    int f[N][N];
    void run(){
        memset(f,0,sizeof(f));
        int sma,smb; sma=smb=0;
        std::cin>>n>>m;
        for(int i=1;i<=n;i++) std::cin>>a[i],sma^=a[i];
        for(int i=1;i<=m;i++) std::cin>>b[i],smb^=b[i];
        if(sma!=smb){
            std::cout<<"No"<<'\n';
            return;
        }
        if(m==3){
            std::cout<<"Yes"<<'\n';
            while(n>3){
                std::cout<<"2 2 1 ";
                n-=3;
            }
            if(n==5) std::cout<<"2 1 ";
            else if(n==4) std::cout<<"2 ";
            return;
        }
        f[3][3]=1;
        for(int i=4;i<=m;i++){
            for(int j=i;j<=n;j++){
                f[i][j]=0;
                int sm=0;
                for(int x=j;x>=4;x-=3){
                    sm^=a[x];
                    if(sm==b[i]&&f[i-1][x-1]==1){
                        f[i][j]=j-x+1;
                        break;
                    }else if(sm==b[i]&&f[i-1][x-1]>1&&x<j){
                        f[i][j]=j-x+1;
                        break;
                    }
                    sm^=a[x-1];
                    sm^=a[x-2];
                }
            }
        }
        if(!f[m][n]){
            std::cout<<"No"<<'\n';
            return;
        }
        std::cout<<"Yes"<<'\n';
        int p=n;
        int cnt=0;
        for(int i=m;i>=4;i--){
            int o=f[i][p];
            if(o==1) break;
            p-=o;
            while(o>4){
                std::cout<<"2 2 1 ";
                o-=3;
            }
            std::cout<<"2 2 ";
            ++cnt;
        }
        while(cnt--) std::cout<<"1 ";
        std::cout<<'\n';
        return;
    }

    int T;
    int main(){
        std::cin>>T;
        for(int i=1;i<=T;i++) run();
        return 0;
    }
}sub_strange;

int c,T;
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    
    std::cin>>c;
    if(c<=2) return sub_small.main();
    else if(c==3) return sub_m_eq_1.main();
    else if(c>=4&&c<=6) return sub_m_eq_2.main();
    else if(c>=7&&c<=11) return sub_strange.main();

    return 0;
}