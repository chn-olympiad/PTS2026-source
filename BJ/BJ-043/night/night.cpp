#include <bits/stdc++.h>
#define ll long long
#define fin(str) freopen(str,"r",stdin)
#define fout(str) freopen(str,"w",stdout)
using namespace std;

const int maxn=255;
int Tc,T,n,m,a[maxn],b[maxn],p[maxn];
deque<int> dq;

inline void solve(){
    scanf("%d%d",&n,&m);
    for (int i=1;i<=n;i++) scanf("%d",&a[i]);
    for (int i=1;i<=m;i++) scanf("%d",&b[i]);

    int sa=0,sb=0;
    for (int i=1;i<=n;i++) sa^=a[i];
    for (int i=1;i<=m;i++) sb^=b[i];
    if (sa^=sb){
        printf("No\n");
        return ;
    }

    if (n-m<=16){
        for (int S=0;S<(1<<(n-m));S++){
            dq.clear();
            for (int i=1;i<=n;i++) dq.push_back(a[i]);
            for (int i=0;i<n-m;i++){
                if ((S>>i)&1){
                    int x=dq.front(); dq.pop_front();
                    int y=dq.front(); dq.pop_front();
                    dq.push_back(x^y);
                }else{
                    int x=dq.back(); dq.pop_back();
                    int y=dq.back(); dq.pop_back();
                    dq.push_front(x^y);
                }
            }
            int flag=true;
            for (int i=1;i<=m;i++){
                int cur=dq.front(); dq.pop_front();
                if (cur!=b[i]) flag=false;
            }
            if (flag){
                printf("Yes\n");
                for (int i=1;i<=n-m;i++){
                    if ((S>>(i-1))&1) printf("1 ");
                    else printf("2 ");
                }
                putchar('\n');
                return ;
            }
        }
        printf("No\n");
        return ;
    }
    for (int q=1;q<=n;q++){
        int fir=a[1];
        for (int i=1;i<n;i++) a[i]=a[i+1];
        a[n]=fir;

        int p=1;
        int cur=0;
        for (int i=1;i<=n && p<=m;i++){
            cur^=a[i];
            if (cur==b[p]){
                p++;
                cur=0;
            }
        }
        if (p==m+1){
            printf("Yes\n");
            for (int i=1;i<=n-m;i++) printf("1 ");
            putchar('\n');
            return ;
        }
    }
    printf("No\n");
}

int main(){
    fin("night.in");
    fout("night.out");

    scanf("%d%d",&Tc,&T);
    while (T--) solve();

    return 0;
}
