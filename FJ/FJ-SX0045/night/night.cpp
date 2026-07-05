#include<bits/stdc++.h>
#define ll long long
using namespace std;const int N=260;
ll c,t,n,m,a[N],b[N],d[N+N+N],cl,cr;
ll R(){ll a=0;char c=getchar();for(;c<48||c>57;c=getchar());
    for(;c>47&&c<58;c=getchar())a=(a<<3)+(a<<1)+(c^48);return a;
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    for(c=R(),t=R();t--;){n=R(),m=R();
        for(int i=1;i<=n;i++)a[i]=R();for(int i=1;i<=m;i++)b[i]=R();
        if(c!=3){bool Z=0;
            for(int i=0;i<1<<n-m;i++){cl=N+1,cr=N+n;
                for(int j=1;j<=n;j++)d[N+j]=a[j];
                for(int j=1,k=i;j<=n-m;j++,k>>=1)if(k&1)
                    cl--,d[cl]=d[cr]^d[cr-1],cr-=2;
                else cr++,d[cr]=d[cl]^d[cl+1],cl+=2;bool z=1;
                for(int j=1;j<=m;j++)if(b[j]^d[cl+j-1]){z=0;break;}
                if(z){puts("Yes");Z=1;
                    for(int j=1,k=i;j<=n-m;j++,k>>=1)
                        printf("%d ",(k&1)+1);puts("");break;
                }
            }if(!Z)puts("No");
        }
        else{ll s=0;
            for(int i=1;i<=n;i++)s^=a[i];
            if(s!=b[1])puts("No");
            else{puts("Yes");
                for(int i=1;i<=n-1;i++)printf("1 ");puts("");
            }
        }
    }
    return 0;
}