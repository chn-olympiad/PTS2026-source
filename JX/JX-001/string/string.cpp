#include<bits/stdc++.h>
using namespace std;
struct FSI{
    template<typename T>
    FSI& operator >> (T&res){
        res=0;T f=1;char ch=getchar();
        while(!isdigit(ch)){if(ch=='-') f=-1;ch=getchar();}
        while(isdigit(ch)){res=(res*10)+(ch-48);ch=getchar();}
        res*=f;
        return *this;
    }
} scan;
namespace subB{
    const int N=205,M=2005;
    const int inf=0x3f3f3f3f;
    char s[N];
    int dp[M],from[M],type[M];
    void work(){
        int n,k;
        scan>>n>>k;
        scanf("%s",s+1);
        int p=(n-1)*(n+2)/2;
        if(k<p) puts("Impossible");
        else {
            k-=p;
            memset(dp,0x3f,sizeof(dp));
            for(int j=0;j<=k;j+=n-1){
                from[j]=type[j]=0,dp[j]=j/(n-1);
            }
            for(int i=1;i<=k;i++){
                for(int j=1;j<n;j++){
                    int t=j*(j+1)/2;
                    if(t>i) break;
                    if(dp[i-t]+j+1<dp[i]){
                        dp[i]=dp[i-t]+j+1,from[i]=j,type[i]=1;
                    }
                }
            }
            if(dp[k]==inf) puts("Impossible");
            else {
                vector<int> vec;
                int t=k;
                while(t>0){
                    if(type[t]==1){
                        vec.emplace_back(from[t]);
                        t-=from[t]*(from[t]+1)/2;
                    } else {
                        vec.emplace_back(n+t/(n-1));
                        t=-1;
                    }
                }
                reverse(vec.begin(),vec.end());
                for(int i=0;i<vec.size();i++){
                    for(int j=1;j<=vec[i];j++) putchar('0');
                    if(i!=vec.size()-1) putchar('1');
                }
                putchar('\n');
            }
        }
    }
}
namespace baoli{
    const int N=22;
    char s[N],t[N];
    int n;
    int getcnt(int m){
        int res=0;
        for(int i=1;i<=m;i++){
            int tt=1;
            for(int j=i;j<=m;j++,tt++){
                if(s[tt]!=t[j]){
                    res+=(t[j]<s[tt])*(m-j+1);
                    break;
                } else if(tt<n){
                    res++;
                } else break;
            }
        }
        return res;
    }
    void work(){
        int K;
        scan>>n>>K;
        scanf("%s",s+1);
        for(int i=1;i<=n;i++) t[i]=s[i];
        if(getcnt(n)==K){
            for(int i=1;i<=n;i++) putchar(t[i]);
            putchar('\n');
            return;
        }
        for(int len=1;len<=15-n;len++){
            for(int j=0,lim=(1<<len);j<lim;j++){
                for(int k=0;k<=len;k++){
                    int tt=0;
                    for(int l=0;l<=k-1;l++){
                        t[++tt]=(j>>l&1)+'0';
                    }
                    for(int l=1;l<=n;l++) t[++tt]=s[l];
                    for(int l=k;l<len;l++){
                        t[++tt]=(j>>l&1)+'0';
                    }
                    if(getcnt(n+len)==K){
                        for(int i=1;i<=n+len;i++) putchar(t[i]);
                        putchar('\n');
                        return;
                    }
                }
            }
        }
        puts("Impossible");
    }
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c,T;
    scan>>c>>T;
    if(4<=c&&c<=6){
        while(T--){
            subB::work();
        }
        return 0;
    } else {
        while(T--) baoli::work();
        return 0;
    }
    return 0;
}