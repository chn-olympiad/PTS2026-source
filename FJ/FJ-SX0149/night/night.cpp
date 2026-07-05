#include<bits/stdc++.h>
#define int long long
using namespace std;
inline int read(){
    char c=getchar();
    int ans=0,f=1;
    while(c<48||c>57) (c==45?f=-1:1),c=getchar();
    while(c>=48&&c<=57) ans=(ans<<1)+(ans<<3)+(c^48),c=getchar();
    return ans*f;
}
const int N=260;
int a[N],b[N],n,m;
deque<int>q;
inline void solve(){
    n=read(),m=read();
    int sum1=0,sum2=0;
    for (int i=1;i<=n;i++) a[i]=read(),sum1^=a[i];
    for (int i=1;i<=m;i++) b[i]=read(),sum2^=b[i];
    if (sum1^sum2){puts("No");return ;}
    if (m==1){
        puts("Yes");
        for (int i=1;i<n;i++) printf("1 ");puts("");
        return ;
    }
    if (n<=16){
        for (int i=0;i<(1<<n-m);i++){
            q.clear();
            for (int i=1;i<=n;i++) q.push_back(a[i]);
            for (int j=0;j<n-m;j++)
                if ((i>>j)&1){
                    int x=q.front();q.pop_front();
                    int y=q.front();q.pop_front();
                    q.push_back(x^y);
                }
                else{
                    int x=q.back();q.pop_back();
                    int y=q.back();q.pop_back();
                    q.push_front(x^y);
                }
            bool flag=1;
            int cnt=0;
            for (int i=1;i<=m;i++){
                int x=q.front();q.pop_front();
                if (x!=b[++cnt]){flag=0;break;}
            }
            if (flag){
                puts("Yes");
                for (int j=0;j<n-m;j++) if ((i>>j)&1) printf("1 ");else printf("2 ");puts("");
                return ;
            }
        }
        puts("No");
        return ;
    }
    puts("No");
}
signed main(){
 // freopen("night1.in","r",stdin);
  freopen("night.in","r",stdin);
   freopen("night.out","w",stdout);
    int c=read(),T=read();
    while(T--) solve();
    return 0;
}
