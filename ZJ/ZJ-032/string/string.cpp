#include <bits/stdc++.h>
using namespace std;
const int maxn=205;
int read(){
    int ret=0,f=1;char ch=getchar();
    while(!isdigit(ch)){if(ch=='-')f=-f;ch=getchar();}
    while( isdigit(ch)){ret=(ret<<3)+(ret<<1)+(ch&15);ch=getchar();}
    return ret*f;
}
int c,T,n,k;
char s[maxn];
namespace Sub1{
    int ans[maxn],S[maxn],len;
    bool flg=0;
    void DFS(int m){
        if(flg) return ;
        if(m==len){
            bool o1=0;
            for(int i=1;i<=m-n+1;i++){
                bool res=1;
                for(int t=1;t<=n;++t){
                    if(S[t]!=ans[i+t-1]){
                        res=0;
                        break;
                    }
                }
                if(res){
                    o1=1;
                    break;
                }
            }
            int num=0;
            for(int i=1;i<=m;++i){
                for(int t=1;i+t-1<=m&&t<=n;++t){
                    if(S[t]<ans[i+t-1]){
                        break;
                    }else if(S[t]>ans[i+t-1]){
                        num+=m-(i+t-1)+1;
                        break;
                    }else{
                        num++;
                        if(t==n) num--;
                    }
                }

            }
            if(o1&&(num==k)){
                flg=1;
                for(int i=1;i<=m;++i){
                    printf("%d",ans[i]);
                }
                printf("\n");
            }
            return ;
        }
        ans[m+1]=0;DFS(m+1);
        ans[m+1]=1;DFS(m+1);
        return ;
    }
    void main(){
        while(T--){
            n=read(),k=read();
            scanf("%s",s+1);
            for(int i=1;i<=n;++i) S[i]=s[i]-'0';
            flg=0;
            for(len=n;len<=15;++len) DFS(0);
            if(!flg) printf("Impossible\n");
        }
    }
}
namespace Sub2{
    int f[3005],g[3005];
    void main(){
        while(T--){
            n=read(),k=read();
            scanf("%s",s+1);
            for(int i=1;i< n;++i) f[i]=i*(i+1)/2;
            for(int i=n;i<=k;++i) f[i]=(i-n+1)*(n-1)+f[n-1];
            memset(g,0x3f,sizeof g);
            g[0]=0;
            for(int i=n;i<=k;++i){
                for(int v=f[i];v<=k;++v){
                    g[v]=min(g[v],g[v-f[i]]+i+1);
                }
            }
            g[0]=g[3004];
            for(int i=1;i<=k;++i){
                for(int v=f[i];v<=k;++v){
                    g[v]=min(g[v],g[v-f[i]]+i+1);
                }
            }
            if(g[k]==g[3004]){
                printf("Impossible\n");
            }else{
                g[0]=0;
                int now=k;
                while(now){
                    for(int i=k;i>=1;--i){
                        if(now>=f[i]&&g[now]==g[now-f[i]]+i+1){
                            for(int t=1;t<=i;++t) printf("0");
                            now-=f[i];
                            if(now) printf("1");
                            break;
                        }
                    }
                }
                printf("\n");
            }
        }        
    }
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    c=read(),T=read();
    if(c<=3) Sub1::main();else
    if(c<=6) Sub2::main();

    return 0;
}