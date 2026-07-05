#include <bits/stdc++.h>
using namespace std;
#define MAXN 250
int a[MAXN],b[MAXN];
int now[MAXN];
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c,t; scanf("%d%d",&c,&t);
    if(c <= 2){
        while(t--){
            int n,m; scanf("%d%d",&n,&m);
            bool found = 0;
            for(int i = 1; i <= n; i++) scanf("%d",&a[i]);
            for(int i = 1; i <= m; i++) scanf("%d",&b[i]);
            for(int i = 0; i < (1 << (n-m)); i++){
                int opt[MAXN];
                for(int j = 0; j < n-m; j++){
                    if(i & (1 << j)) opt[j] = 1;
                    else opt[j] = 0;
                }
                for(int j = 1; j <= n; j++) now[j+2*n] = a[j];
                int l = 2*n+1,r = 3*n;
                for(int j = 0; j < n-m; j++){
                    if(opt[j] == 1) r++,now[r] = (now[l] ^ now[l+1]),now[l] = now[l+1] = 0,l = l + 2;
                    else l--,now[l] = (now[r] ^ now[r-1]),now[r] = now[r-1] = 0,r = r - 2;
                }
                bool ok = 1;
                for(int j = 1; j <= m; j++) if(now[l-1+j] != b[j]) {ok = 0; break;}
                if(ok){
                    printf("Yes\n");
                    for(int j = 0; j < n-m; j++) printf("%d ",(opt[j] == 1 ? 1 : 2));
                    printf("\n");
                    found = 1;
                    break;
                }
            }
            if(!found) printf("No\n");
        }
    }else if(c == 3){
        while(t--){
            int n,m; scanf("%d%d",&n,&m);
            for(int i = 1; i <= n; i++) scanf("%d",&a[i]);
            for(int i = 1; i <= m; i++) scanf("%d",&b[i]);
            int cnt = 0;
            for(int i = 1; i <= n; i++) cnt = (cnt ^ a[i]);
            if(cnt == b[1]){
                printf("Yes\n");
                for(int j = 0; j < n-m; j++) printf("1 ");
                printf("\n");
            }else printf("No\n");
        }
    }
    return 0;
}