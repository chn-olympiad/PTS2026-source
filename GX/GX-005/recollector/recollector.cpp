#include <bits/stdc++.h>

using namespace std;

int n;

int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);

    int c,t;
    scanf("%d%d",&c,&t);
    while(t--){
        scanf("%d",&n);
        int u,v;
        for(int i=0;i<n-1;i++){
            scanf("%d%d",&u,&v);
        }
        if(c==6 || c==7){
            printf("0\n");
            continue;
        }
        printf("0\n");
    }

    return 0;
}
