#include<bits/stdc++.h>
using namespace std;
using llt=long long;
const llt N=310;
llt id,T,n,m,a[N],b[N],s,t;deque<llt> D;
void solve()
{
    for(int i=0;i<(1<<n-m);i++)
    {
        bool As=0;
        for(int j=1;j<=n;j++) D.push_back(a[j]);
        for(int j=1;j<=n-m;j++) 
            if(i&(1<<j-1)) {llt v=D.front();D.pop_front();v^=D.front(),D.pop_front();D.push_back(v);}
            else {llt v=D.back();D.pop_back();v^=D.back(),D.pop_back();D.push_front(v);}
        for(int i=0;i<m;i++) if(D[i]!=b[i+1]){As=1;break;}
        D.clear();
        if(!As)
        {
            puts("Yes");
            for(int j=1;j<=n-m;j++) 
                if(i&(1<<j-1)) printf("1 ");
                else printf("2 ");
            puts("");return;
        }
    }
    puts("No");
}
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    scanf("%lld%lld",&id,&T);
    while(T--)
    {
        scanf("%lld%lld",&n,&m);s=t=0;
        for(int i=1;i<=n;i++) scanf("%lld",&a[i]),s^=a[i];
        for(int i=1;i<=m;i++) scanf("%lld",&b[i]),t^=b[i];
        if(s!=t) {puts("No");continue;}
        if(m==1) {puts("Yes");for(int i=1;i<=n-m;i++) printf("1 ");puts("");continue;}
        else solve();
    }
    return 0;
}