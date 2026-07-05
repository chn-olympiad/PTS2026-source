#include <bits/stdc++.h>
using namespace std;
const int MAXN = 255;
int C,T;
int n,m;
int a[MAXN],b[MAXN];
int op[MAXN];

deque<int> dq;

void dfs(int idx){
    if ((int)dq.size() == m){
        for (int i = 0;i < m;i ++)
            if (dq[i] != b[i + 1])return;
        printf("Yes\n");
        for (int i = 1;i <= n - m;i ++)printf("%d ",op[i]);
        printf("\n");
        throw "XC";
    }
    op[idx] = 1;
    int x = dq[0],y = dq[1];
    dq.pop_front(),dq.pop_front();
    dq.push_back(x ^ y);
    dfs(idx + 1);
    dq.pop_back();
    dq.push_front(y);
    dq.push_front(x);

    op[idx] = 2;
    x = dq[dq.size() - 1],y = dq[dq.size() - 2];
    dq.pop_back(),dq.pop_back();
    dq.push_front(x ^ y);
    dfs(idx + 1);
    dq.pop_front();
    dq.push_back(y);
    dq.push_back(x);
}

int main(){
    #ifndef kevin
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    #endif
    scanf("%d%d",&C,&T);
    while (T --){
        scanf("%d%d",&n,&m);
        for (int i = 1;i <= n;i ++)scanf("%d",a + i);
        for (int i = 1;i <= m;i ++)scanf("%d",b + i);

        if (C <= 2){
            dq.clear();
            for (int i = 1;i <= n;i ++)dq.push_back(a[i]);
            try{
                dfs(1);
                printf("No\n");
            }catch (...){}
            
            continue;
        }
        if (C == 3){
            int sum = 0;
            for (int i = 1;i <= n;i ++)sum ^= a[i];
            for (int i = 1;i <= m;i ++)sum ^= b[i];
            if (sum){
                printf("No\n");
            }else{
                printf("Yes\n");
                for (int i = 1;i <= n - m;i ++)printf("1 ");
                printf("\n");
            }
            continue;
        }
    }
    return 0;
}