#include<bits/stdc++.h>
const int N=200,M=10000;
int n,K;
char st[N+5];
int to[N+5][2],fi[N+5][2],fc[N+5][2];
int getc(int l,int r){
    for(int i=l;i<=r;++i){
        if(st[i]<st[i-l+1])return 1;
        if(st[i]>st[i-l+1])return 0;
    }
    if(r-l+1==n)return 0;
    return 1;
}
std::bitset<3005>tmp[1000005];//pr[N+5][N+5][M+5][2],pr2[N+5][N+5][M+5][2];
int id[M+5][N+5][2];
struct node{
    int o,v,k,c;
};
std::vector<node>e[N+5];
void clean(){
    for(int i=0;i<=n;++i){
        e[i].clear();
        for(int o=0;o<=1;++o)to[i][o]=fi[i][o]=fc[i][o]=0;
    }
}
void work(){
    scanf("%d%d",&n,&K);
    scanf("%s",st+1);
    //printf("%d\n",n),fflush(stdout);
    st[n+1]=0;
    for(int i=0;i<=n;++i){
        for(int o=0;o<=1;++o){
            to[i][o]=fi[i][o]=fc[i][o]=0;
            for(int j=i;j>=0;--j){
                int flag=0;
                for(int k=i-j+1;k<=i;++k){
                    if(st[k]<st[k-(i-j)]){
                        ++fi[i][o];
                        flag=1;
                        break;
                    }
                    if(st[k]>st[k-(i-j)]){
                        flag=1;
                        break;
                    }
                }
                if(flag)continue;
                if(st[j+1]==o+'0'){
                    //if(i==n&&o==1)printf("cc%d\n",j);
                    to[i][o]=j+1;
                    break;
                }
                else{
                    if(st[j+1]>o+'0'){
                        ++fi[i][o];
                    }
                }
            }
            for(int k=to[i][o];k;--k){
                fc[i][o]+=getc(k,to[i][o]);
            }
            e[to[i][o]].push_back((node){o,i,fi[i][o],fc[i][o]});
        }
    }
    int cnt=0;
    for(int i=1;i<=K/std::max(n-1,1)+n*10;++i){
        for(int x=0;x<=n;++x){
            for(int o=0;o<=1;++o){
                id[i][x][o]=++cnt;
            }
        }
    }
    //printf("%d\n",cnt);
    //printf("%d\n",cnt),fflush(stdout);
    for(int i=1;i<=cnt;++i)tmp[i].reset();
    //int xsxs=tmp[1][0];
    //printf("%d\n",xsxs);
    for(int i=0;i<=n;++i)tmp[id[1][i][i==n]][0]=1;
    for(int i=1;i<=K/std::max(n-1,1)+n*10;++i){
        if(tmp[id[i][0][1]][K]==1){
            //printf("A%d\n",i),fflush(stdout);
            for(int le=i,x=0,k=K,o=1;le>1;){
                //printf("%d %d %d %d\n",le,x,k,o),fflush(stdout);
                int flag=0;
                for(int pr=0;pr<=1;++pr){
                    if(flag)break;
                    for(int pr2=0;pr2<=o;++pr2)if(!(o==1&&pr2==0&&x!=n)){
                        if(flag)break;
                        int nle=le-1,nx=to[x][pr],
                        nk=k-fc[x][pr]-fi[x][pr]*(le-1),no=pr2;
                        //printf("%d %d %d %d\n",nle,nx,no,nk),fflush(stdout);
                        if(nk>=0&&tmp[id[nle][nx][no]][nk]==1){
                            printf("%c",pr+'0');
                            le=nle,x=nx,k=nk,o=no;
                            flag=1;
                            break;
                        }
                    }
                }
                //printf("%c",pr[le][x][k][o]+'0');
                //int nle=le-1,nx=to[x][pr[le][x][k][o]],
                //nk=k-fc[x][pr[le][x][k][o]]-fi[x][pr[le][x][k][o]]*(le-1),no=pr2[le][x][k][o];
                //printf("%d %d %d %d %d %d\n",le,x,k,o,fc[x][pr[le][x][k][o]],fi[x][pr[le][x][k][o]]*(le-1));
            }
            printf("\n");
            return;
        }
        for(int x=0;x<=n;++x){
            for(node j:e[x])if(j.c+j.k*i<=K){
                for(int o=0;o<=1;++o){
                    //f[i+1][j.v][o|(j.v==n)]|=(f[i][x][o]<<(j.c+j.k*i));
                    tmp[id[i+1][j.v][o|(j.v==n)]]|=(tmp[id[i][x][o]]<<(j.c+j.k*i));
                    //for(int k=0;k+j.c+j.k*i<=K;++k){
                    //    //if(i+1==2&&j.v==2&&k+j.c+j.k*i==2&&(o|(j.v==n))==1){
                    //    //    printf("cd%d %d %d %d\n",i,x,k,o);
                    //    //}
                    //    f[i+1][j.v][k+j.c+j.k*i][o|(j.v==n)]=1;
                    //}
                }
            }
        }
    }
    printf("Impossible\n");
}
int cid,Tcase;
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    n=1;
    scanf("%d%d",&cid,&Tcase);
    while(Tcase--){
        clean();
        work();
    }
    return 0;
}