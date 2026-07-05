#include<bits/stdc++.h>
using namespace std;
const int N=255;
typedef vector<int> vi;
int c,t,n,m,a[N],sm,b[N],po[N],fla;vi vc;
void sol(int x,int y){
    if(x+y<=1)return;
    if(x>1)printf("1 "),sol(x-2,y+1);
    else if(y>1)printf("2 "),sol(x+1,y-2);
}
void dfs(int x,int y){
    if(x==y){sol(0,po[y+1]-po[y]);return;}
    int u=0,v=po[x+1]-po[x];
    while(v>=2)printf("2 "),++u,v-=2;
    if(v)printf("1 2 "),--u,--v;
    dfs(x-1,y);sol(u,v);
}
void dfs(int x,int y,vi z){
    if(fla)return;
    if(x==m){
        fla=1;
        for(int i=1;i<=m;++i)if(z[i-1]!=b[i])fla=0;
        if(fla){puts("Yes");for(int i=n-m-1;i>=0;--i)printf("%d ",(y>>i&1)+1);puts("");}
        return;
    }
    vi u={};
    for(int i=2;i<z.size();++i)u.push_back(z[i]);u.push_back(z[0]^z[1]);
    dfs(x-1,y*2,u);
    if(fla)return;
    u={z[z.size()-2]^z.back()};
    for(int i=0;i<z.size()-2;++i)u.push_back(z[i]);
    dfs(x-1,y*2+1,u);
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    for(cin>>c>>t;t--;){
        cin>>n>>m;sm=0;
        for(int i=1;i<=n;++i)cin>>a[i],sm^=a[i];
        for(int i=1;i<=m;++i)cin>>b[i];
        if(m==1){
            if(sm!=b[1]){puts("No");continue;}
            puts("Yes");
            for(int i=1;i<n;++i)printf("1 ");puts("");
            continue;
        }
        if(m==2){
            int fl=0;
            for(int i=1;i<=n&&!fl;++i)
            for(int j=i,k=0;j<=n&&!fl;++j){
                k^=a[j];
                if(k==b[1]){
                    int u=(i-1+(n-j)*2)%3;
                    if(u==2&&(j-i+1)%3==1){
                        puts("Yes");fl=1;sol(i-1,n-j);
                        sol(j-i+1,0);puts("");
                    }else if(u==1&&(j-i+1)*2%3==1){
                        puts("Yes");fl=1;sol(i-1,n-j);
                        sol(0,j-i+1);puts("");
                    }
                }
                if(!fl&&k==b[2]){
                    int u=(i-1+(n-j)*2)%3;
                    if(u==2&&(j-i+1)%3==2){
                        puts("Yes");fl=1;sol(i-1,n-j);
                        sol(j-i+1,0);puts("");
                    }else if(u==1&&(j-i+1)*2%3==2){
                        puts("Yes");fl=1;sol(i-1,n-j);
                        sol(0,j-i+1);puts("");
                    }
                }
            }
            if(!fl)puts("No");
            continue;
        }
        if(n<=16){
            fla=0;vc.clear();
            for(int i=1;i<=n;++i)vc.push_back(a[i]);
            dfs(n,0,vc);if(!fla)puts("No");continue;
        }
        if(c>=7&&c<=11){
            int ma=0;
            while(ma<m&&a[ma+1]==b[ma+1])++ma;
            if(ma==n){puts("Yes");continue;}
            if(ma==m)--ma;
            int nw=n+1,fl=1;po[m+1]=n+1;
            for(int i=m;i>ma+1;--i){
                int o=0;po[i]=0;
                while(nw>ma+2){
                    --nw;o^=a[nw];
                    if(o==b[i]&&(po[i+1]-nw)%3==1&&po[i+1]-nw>1){po[i]=nw;break;}
                }
                if(!po[i]){fl=0;break;}
            }
            if(!fl){puts("No");continue;}
            po[ma+1]=ma+1;int su=0;
            //for(int i=ma+1;i<=m;++i)printf("%d ",po[i]);puts("");
            for(int i=po[ma+1];i<po[ma+2];++i)su^=a[i];
            if(!(su==b[ma+1]&&(po[ma+2]-po[ma+1])%3==1)){puts("No");continue;}
            puts("Yes");
            dfs(m,ma+1);puts("");continue;
        }
        puts("No");
    }
}//g++ checker.cpp -o checker -std=gnu++14 -O2 -static