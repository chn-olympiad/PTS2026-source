#include<bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi first
#define se second
#define debug(...) fprintf(stderr,__VA_ARGS__)
#define mems(arr,x) memset(arr,x,sizeof(arr))
#define memc(arr1,arr2) memcpy(arr1,arr2,sizeof(arr2))
using namespace std;
bool mem1;
inline void gmn(int &x,int y){(x>y)&&(x=y);}
inline void gmx(int &x,int y){(x<y)&&(x=y);}
const int mod=998244353;
namespace FastMod{
    inline void madd(int &x,int y){x+=y;(x>=mod)&&(x-=mod);}
    inline void mdel(int &x,int y){x-=y;(x<0)&&(x+=mod);}
    inline void mmul(int &x,int y){x=1ull*x*y%mod;}
    inline int imadd(int x,int y){madd(x,y);return x;}
    inline int imdel(int x,int y){mdel(x,y);return x;}
    inline int immul(int x,int y){mmul(x,y);return x;}
    inline int qpow(int x,int y){int res=1;while(y){if(y&1)mmul(res,x);mmul(x,x);y>>=1;}return res;}
}
using namespace FastMod;
namespace OIMATT{
    const int maxn=260;
    int n,m;
    int a[maxn],b[maxn],c[maxn];
    deque<int> dq;
    bool dfs(int x){
        if(dq.size()==m){
            for(int i=0;i<m;i++)if(dq[i]!=b[i+1])return false;
            puts("Yes");for(int i=1;i<=n-m;i++)printf("%d ",c[i]);puts("");
            return true;
        }
        c[x]=1;int l1=dq[0],l2=dq[1];
        dq.pop_front();dq.pop_front();dq.push_back(l1^l2);
        if(dfs(x+1))return true;
        dq.pop_back();dq.push_front(l2);dq.push_front(l1);
        c[x]=2;l1=dq.back();dq.pop_back();l2=dq.back();dq.pop_back();dq.push_front(l1^l2);
        if(dfs(x+1))return true;
        dq.pop_front();dq.push_back(l2);dq.push_back(l1);
        return false;
    }
    void baoli(){
        dq.clear();for(int i=1;i<=n;i++)dq.push_back(a[i]);
        if(!dfs(1)) puts("No");
    }
    struct Linear_basis{
        int p[30];
        inline void ins(int x){
            for(int i=29;~i;i--){
                bool o=x&(1<<i);
                if(!o)  continue;
                if(!p[i])   return p[i]=x,void();
                x^=p[i];
            }
        }
        inline bool query(int x){
            for(int i=29;~i;i--){
                bool o=x&(1<<i);
                if(!o)  continue;
                if(!p[i])   return false;
                x^=p[i];
            }
            return true;
        }
        void clear(){mems(p,0);}
    }lb;
    int pre[maxn],suf[maxn];
    void matt(int _cases){
        scanf("%d%d",&n,&m);
        int xa=0,xb=0;
        for(int i=1;i<=n;i++)   scanf("%d",&a[i]),xa^=a[i];
        for(int i=1;i<=m;i++)   scanf("%d",&b[i]),xb^=b[i];
        lb.clear();for(int i=1;i<=n;i++)lb.ins(a[i]);
        for(int i=1;i<=m;i++)if(!lb.query(b[i]))return puts("No"),void();
        if(xa^xb)   return puts("No"),void();
        if(n<=16)   return baoli();
        if(m==1){
            puts("Yes");
            for(int i=1;i<=n-m;i++) printf("1 ");
            puts("");return;
        }
        else{
            for(int i=1;i<=n;i++)   pre[i]=pre[i-1]^a[i];
            suf[n+1]=0;for(int i=n;i;i--)   suf[i]=suf[i+1]^a[i];
            for(int i=1;i<=n;i++){
                for(int j=i+2;j<=n;j++){
                    if((pre[i]^suf[j])==b[1]||(pre[i]^suf[j])==b[2]){
                        puts("Yes");
                        for(int k=1;k<=n-m;k++)printf("1 ");puts("");
                        return;
                    }
                }
            }
            puts("No");
            return;
        }
    }
    int TT;
    void dfs2(int x){
        if(x==m){
            iota(a+1,a+n+1,1);
            int xs=0;for(int i=1;i<=n;i++)xs^=a[i];
            for(int i=1;i<m;i++)xs^=b[i];
            b[m]=xs;
            // do{
                printf("%d %d\n",n,m);
                for(int i=1;i<=n;i++)   printf("%d ",a[i]);puts("");
                for(int i=1;i<=m;i++)   printf("%d ",b[i]);puts("");TT++;
            // }while(next_permutation(a+1,a+n+1));
            return;
        }
        for(int i=0;i<=20;i++){
            b[x]=i;dfs2(x+1);
        }
    }
    void data(){
        n=12;
        for(int i=1;i<=2;i++){
            m=i;dfs2(1);
        }
        printf("TT = %d\n",TT);
        exit(0);
    }
}
bool mem2;
int main(){
    freopen("night.in","r",stdin);freopen("night.out","w",stdout);
    // OIMATT::data();
    double sta=clock();
    debug("%.2fMB\n",abs(&mem1-&mem2)/1024./1024);
    int T=1;scanf("%*d%d",&T);for(int i=1;i<=T;i++)OIMATT::matt(i);
    debug("%.0fms\n",(clock()-sta)/CLOCKS_PER_SEC*1000);
}