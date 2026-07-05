#include<bits/stdc++.h>
#define fr(i,l,r) for(int i=l;i<=r;i++)
#define gr(i,r,l) for(int i=r;i>=l;i--)
using namespace std;
const int N=210,K=1e5+10;
inline int read(){
    int x=0;char ch=getchar();bool fg=0;
    while(!isdigit(ch)) fg|=(ch=='-'),ch=getchar();
    while(isdigit(ch)) x=(x<<3)+(x<<1)+ch-'0',ch=getchar();
    return fg?(~(x-1)):x;
}
inline int chr(){
    char ch=getchar();
    while(ch!='0'&&ch!='1') ch=getchar();
    return ch-'0';
}
int C,T,n,k,a[N],len;
int c[N],d[N],f[K],pre[K];
vector<int>as;
bool ck(){
    int flg=0,ans=0;
    fr(i,1,len) fr(j,i,len){
        int fq=0;
        fr(p,1,min(j-i+1,n)){
            if(c[i+p-1]<a[p])
                {ans++,fq=1;break;}
            if(c[i+p-1]>a[p])
                {fq=1;break;}
        }
        if(!fq&&j-i+1<n) ans++;
        if(j-i+1==n){
            int fp=1;
            fr(p,1,n)
                fp&=(c[i+p-1]==a[p]);
            flg|=fp;
        }
    }
    if(flg&&ans==k)
        fr(i,1,len) d[i]=c[i];
    return flg&&ans==k;
}
bool dfs(int x){
    if(!x) return ck();int flg=0;
    c[x]=1,flg|=dfs(x-1);if(flg) return 1; 
    c[x]=0,flg|=dfs(x-1);return flg;
}
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    C=read(),T=read();
    while(T--){
        n=read(),k=read();
        fr(i,1,n) a[i]=chr();
        if(C>=4&&C<=6){
            fr(i,1,n-1)
                c[i]=i*(i+1)/2,d[i]=i+1;
            c[n]=n-1,d[n]=1;int bs=n*(n+1)/2-1;
            f[bs]=0;
            if(k<bs){printf("Impossible\n");continue;}
            fr(i,bs+1,k) f[i]=1e9; 
            fr(i,bs,k) fr(j,1,n){
                if(f[i+c[j]]>f[i]+d[j])
                    f[i+c[j]]=f[i]+d[j],pre[i+c[j]]=j;
            }
            if(f[k]==1e9){printf("Impossible\n");continue;}
            fr(i,1,n) printf("%d",a[i]);
            int ip=k,cnt=0;
            while(ip>bs){
                int len=c[pre[ip]];
                if(pre[ip]==n) cnt++;
                else as.push_back(pre[ip]);
                ip-=len;
            }
            fr(i,1,cnt) printf("0");
            for(int v:as){
                printf("1");
                fr(i,1,v) printf("0");
            }
            as.clear(),puts("");
        }
        else if(C<4){
            int flg=0;
            len=4;c[1]=0,c[2]=1,c[3]=0,c[4]=1;
            fr(i,n,15) if(!flg)
                len=i,flg|=dfs(i);
            if(!flg){printf("Impossible\n");continue;}
            fr(i,1,len) printf("%d",d[i]);puts("");
        }
    }
    return 0;
}