#include<bits/stdc++.h>
#define re register
#define ll long long
using namespace std;
inline ll read(){
    ll sum=0,f=1; char c=getchar();
    for(;c<'0'||'9'<c;c=getchar()) if(c=='-') f=-f;
    for(;'0'<=c&&c<='9';c=getchar()) sum=(sum<<1)+(sum<<3)+c-'0';
    return sum*f;
}
/*-----------------*/
const int N=260;
int T,n,m,a[N],b[N];
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    read();T=read();
    while(T--){
        n=read();m=read();
        for(re int i=1;i<=n;i++) a[i]=read();
        for(re int i=1;i<=m;i++) b[i]=read();
        if(m==1){
            for(re int i=2;i<=n;i++) a[1]^=a[i];
            if(a[1]==b[1]){
                printf("Yes\n");
                for(re int i=1;i<=n-m;i++) printf("1 ");
                putchar('\n');
            }
            else printf("No\n");
        }
        else{
            bool F=0;
            for(re int L=1;L<=n;L++)
            for(re int R=L;R<=n;R++){
                int x=L-1,y=n-R,k=0;
                for(re int i=1;i<=x;i++) k^=a[i];
                for(re int i=n;i>=y;i--) k^=a[i];
                if(k!=b[1]&&k!=b[2]) continue;
                while(x>1||y>1){
                    y+=x/2; x&=1;
                    x+=y/2; y&=1;
                }
                if(x==1&&y==1) continue;
                int e=0,z=R-L+1,o=0;
                for(re int i=L;i<=R;i++) e^=a[i];
                if(e+k!=b[1]+b[2]) continue;
                if(z%3==1) o=0;
                else if(z%3==2) o=1;
                else continue;
                if(x&&o&&b[2]==e&&b[1]==k){F=1;break;}
                if(x&&!o&&b[1]==e&&b[2]==k){F=1;break;}
                if(y&&o&&b[1]==e&&b[2]==k){F=1;break;}
                if(y&&!o&&b[2]==e&&b[1]==k){F=1;break;}
            }
            if(F){
                printf("Yes\n");
                for(re int i=1;i<=n-m;i++) printf("1 ");
                putchar('\n');
            }
            else printf("No\n");
        }
    }
    return 0;
}