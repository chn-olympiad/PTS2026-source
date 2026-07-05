#include<cstdio>
#include<cstring>
#include<cstdlib>
#define O_ 350007156ll
#define O__ 358024708ll
#define int long long
#define maxdep 12
#define SZ 8192ll
#define mod 998244353
using namespace std;
int powO_[9000];
int powO__[9000];
int stkdat[14][9000];
int stkans[14][9000];
int dat[9000]={0,1};
void NTT(int dep,int sz,int pos){
    if(sz==1){
        stkans[dep][pos]=stkdat[dep][pos];
        return;
    }else{
        for(int i=0;i<sz;i+=2){
            stkdat[dep+1][pos+(i>>1)]=stkdat[dep][pos+i];
        }
        for(int i=1;i<sz;i+=2){
            stkdat[dep+1][pos+(i>>1)+(sz>>1)]=stkdat[dep][pos+i];
        }
        NTT(dep+1,sz>>1,pos);
        NTT(dep+1,sz>>1,pos+(sz>>1));
        for(int i=0;i<sz>>1;i++){
            stkans[dep][i+pos]=(stkans[dep+1][i+pos]+powO_[i<<dep]*stkans[dep+1][i+(sz>>1)+pos]%mod)%mod;
        }
        for(int i=0;i<sz>>1;i++){
            stkans[dep][i+(sz>>1)+pos]=(stkans[dep+1][i+pos]+powO_[(i+(sz>>1))<<dep]*stkans[dep+1][i+(sz>>1)+pos]%mod)%mod;
        }
    }
}
void INTT(int dep,int sz,int pos){
    if(sz==1){
        stkans[dep][pos]=stkdat[dep][pos];
        return;
    }else{
        for(int i=0;i<sz;i+=2){
            stkdat[dep+1][pos+(i>>1)]=stkdat[dep][pos+i];
        }
        for(int i=1;i<sz;i+=2){
            stkdat[dep+1][pos+(i>>1)+(sz>>1)]=stkdat[dep][pos+i];
        }
        INTT(dep+1,sz>>1,pos);
        INTT(dep+1,sz>>1,pos+(sz>>1));
        for(int i=0;i<sz>>1;i++){
            stkans[dep][i+pos]=(stkans[dep+1][i+pos]+powO__[i<<dep]*stkans[dep+1][i+(sz>>1)+pos]%mod)%mod;
        }
        for(int i=0;i<sz>>1;i++){
            stkans[dep][i+(sz>>1)+pos]=(stkans[dep+1][i+pos]+powO__[(i+(sz>>1))<<dep]*stkans[dep+1][i+(sz>>1)+pos]%mod)%mod;
        }
    }
}
int fastpow(int a,int x){
    if(x==0)return 1;
    int tmp=fastpow(a,x>>1);
    return tmp*tmp%mod*(x&1?a:1)%mod;
}
int SZ_=0;
int tmp[9000];
void fastmul(int *a,int *b,int *c){
    memcpy(stkdat[0],a,SZ*sizeof(long long));
    NTT(0,SZ,0);
    memcpy(tmp,stkans[0],SZ*sizeof(long long));
    memcpy(stkdat[0],b,SZ*sizeof(long long));
    NTT(0,SZ,0);
    memcpy(stkdat[0],stkans[0],SZ*sizeof(long long ));
    for(int i=0;i<SZ;i++){
        stkdat[0][i]*=tmp[i];
        stkdat[0][i]%=mod;
    }

    INTT(0,SZ,0);
    memcpy(c,stkans[0],SZ*sizeof(long long));
    for(int i=0;i<SZ;i++){
        c[i]*=SZ_;
        c[i]%=mod;
    }
}
void fastdiv(int *b,int *a,int *c){
    memcpy(stkdat[0],a,SZ*sizeof(long long));
    NTT(0,SZ,0);
    memcpy(tmp,stkans[0],SZ*sizeof(long long));
    memcpy(stkdat[0],b,SZ*sizeof(long long));
    NTT(0,SZ,0);
    for(int i=0;i<SZ;i++){
        stkdat[0][i]*=fastpow(tmp[i],mod-2);
        stkdat[0][i]%=mod;
    }
    INTT(0,SZ,0);
    memcpy(c,stkans[0],SZ*sizeof(long long));
    for(int i=0;i<SZ;i++){
        c[i]*=SZ_;
        c[i]%=mod;
    }
}
void inc(int *a,int *b){
    for(int i=0;i<SZ;i++){
        a[i]+=b[i];
        a[i]%=mod;
    }
}
int dp[5010][9000];
int temp[5010][9000];
int multi[5010][9000];
int P[5010];
int N;
int E[10010],nxt[10010],V[5010];
int vis[5010];
int sz[5010];
int cnt=0;
void addedge(int u,int v){
    E[++cnt]=v;
    nxt[cnt]=V[u];
    V[u]=cnt;
}
void dfs(int rt,int fa){
    multi[rt][0]=1;
    if(V[rt]!=0){
        for(int i=V[rt];i!=0;i=nxt[i]){
            if(E[i]!=fa){
                dfs(E[i],rt);
                sz[rt]+=sz[E[i]];
            }
            fastmul(multi[rt],dp[E[i]],multi[rt]);
        }
        for(int i=V[rt];i!=0;i=nxt[i]){
            if(E[i]!=fa){
                fastdiv(multi[rt],dp[E[i]],temp[rt]);
            }
            for(int j=0;j<SZ;j++){

            }

        }
    }else{
        dp[rt][1]=1;
        sz[rt]=1;
        return;
    }
}
signed main(){
    SZ_=fastpow(SZ,mod-2);
    powO_[0]=powO__[0]=1;
    for(int i=1;i<SZ;i++){
        powO_[i]=powO_[i-1]*O_%mod;
    }
    for(int i=1;i<SZ;i++){
        powO__[i]=powO__[i-1]*O__%mod;
    }
    //scanf("%d",N);
    memset(dat,0x00,sizeof(dat));
    dat[0]=1;

    dat[1]=1;
    fastmul(dat,dat,dat);
    for(int i=0;i<SZ;i++){
        printf("%lld",dat[i]);
    }
    printf("%d#%d",O_,O__);
    return 0;
}
