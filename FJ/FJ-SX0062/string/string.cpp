#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
void rd(int &p){
    p=0;char z=getchar();int f(0);
    while(z>'9'||z<'0'){if(z=='-')f^=1;z=getchar();}
    while(z>='0'&&z<='9')p=(p<<1)+(p<<3)+z-'0',z=getchar();
    if(f)p=-p;
}
void rdl(ll &p){
    p=0;char z=getchar();int f(0);
    while(z>'9'||z<'0'){if(z=='-')f^=1;z=getchar();}
    while(z>='0'&&z<='9')p=(p<<1)+(p<<3)+z-'0',z=getchar();
    if(f)p=-p;
}
const ll mod=998244353;
const int N=5e3+5;
int id,t,n,m,k,a[N],b[N],Tag;
char c[N];
void dfs(int p,int tag){
    if(p>m){
        if(tag<=n)return;
        int res(0);
        for(int i(1);i<=m;++i){
            for(int j(i);j<=m;++j){
                if(a[j]<c[j-i+1]-'0'){
                    res+=m-j+1;break;
                }
                if(a[j]>c[j-i+1]-'0')break;
                if(j-i+1==n)break;++res;
            }
        }if(res==k){
            Tag=1;
        }return;
    }
    a[p]=0;
    int T(tag);
    if(T>n)dfs(p+1,T+1);
    else{
        while(c[T]!='0'&&T>1)T=b[T-1]+1;
        if(c[T]=='0')dfs(p+1,T+1);
        else dfs(p+1,T);
    }
    if(Tag)return;
    a[p]=1;T=tag;
    if(T>n)dfs(p+1,T+1);
    else{
        while(c[T]!='1'&&T>1)T=b[T-1]+1;
        if(c[T]=='1')dfs(p+1,T+1);
        else dfs(p+1,T);
    }
}
void D(int p,int tag){
    if(p>m){
        int res(0);
        for(int i(1);i<=m;++i){
            for(int j(i);j<=m;++j){
                if(a[j]<c[j-i+1]-'0'){
                    res+=m-j+1;break;
                }
                if(a[j]>c[j-i+1]-'0')break;
                if(j-i+1==n)break;++res;
            }
        }if(res==k){
            Tag=1;
        }return;
    }
    a[p]=0;
    D(p+1,n+1);
    if(Tag)return;
    a[p]=1;
    D(p+1,n+1);
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    rd(id);rd(t);
    while(t--){
        rd(n);rd(k);
        scanf("%s",c+1);c[n+1]='0'-1;
        for(int i(2),j(1);i<=n;++i){
            while(c[i]!=c[j]&&j>1)j=b[j-1]+1;
            if(c[i]==c[j])b[i]=j++;
            else b[i]=0;
        }
        // for(int i(1);i<=n;++i)printf("%d ",b[i]);puts("");
        if(id<=3){Tag=0;
            for(int i(n);i<=15;++i){
                m=i;dfs(1,1);
                if(Tag){
                    for(int j(1);j<=i;++j)printf("%d",a[j]);puts("");
                    break;
                }
            }if(!Tag)printf("Impossible\n");
        }
        if(id>3&&id<=6){
            if(k<=n*(n+1)/2-1)printf("Impossible\n");
            else{
                k-=(n*(n+1)/2-1);k-=(n-1);
                for(int i(1);i<=n;++i)printf("0");
                while(k>=n-1)printf("0"),k-=(n-1);
                if(k==0){
                    printf("0\n");continue;
                }
                Tag=0;int x;
                for(int i(1);i<=150;++i){
                    m=i;D(1,1);
                    if(Tag){x=i;
                        for(int j(1);j<=i;++j)b[j]=a[j];
                        break;
                    }
                }Tag=0;k+=n-1;
                for(int i(1);i<=150;++i){
                    m=i;D(1,1);
                    if(Tag){
                        if(i<=x){
                            printf("1");
                            for(int j(1);j<=i;++j)printf("%d",a[j]);
                        }
                        else{
                            printf("01");
                            for(int j(1);j<=x;++j)printf("%d",b[j]);
                        }break;
                    }
                }printf("\n");
            }
        }
    }
    return 0;
}