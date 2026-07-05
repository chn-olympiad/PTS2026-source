#include <bits/stdc++.h>

using namespace std;

const int N = 255;
int n,m;
vector<int> a;
deque<int> dq;
vector<int> b;
vector<int> p;

bool dfs(int last){
    if(last == 0){
        for(int i=0;i<m;i++){
            if(dq[i] != b[i]){
                return false;
            }
        }
        return true;
    }
    int x = dq.front(); dq.pop_front();
    int y = dq.front(); dq.pop_front();
    dq.push_back(x ^ y);
    p.push_back(1);
    bool check = false;
    check = dfs(last-1);
    if(check==true) return true;
    dq.pop_back();
    dq.push_front(y);
    dq.push_front(x);
    p.pop_back();

    x = dq.back(); dq.pop_back();
    y = dq.back(); dq.pop_back();
    dq.push_front(x ^ y);
    p.push_back(2);
    check = dfs(last-1);
    if(check==true) return true;
    dq.pop_front();
    dq.push_back(y);
    dq.push_back(x);
    p.pop_back();

    return false;
}

int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);

    int c,t;
    scanf("%d%d",&c,&t);
    while(t--){
        a.clear();
        b.clear();
        dq.clear();
        p.clear();

        scanf("%d%d",&n,&m);
        for(int i=0;i<n;i++){
            int inp;
            scanf("%d",&inp);
            a.push_back(inp);
        }
        for(int i=0;i<m;i++){
            int inp;
            scanf("%d",&inp);
            b.push_back(inp);
        }
        deque<int> dqn(a.begin(), a.end());
        dq = dqn;
        if(n-(n-m)*4>0){
            int notM = n-(n-m)*4;
            int notS = (n-m)*4;
            bool allH = false;
            for(int i=0;i<=n-m;i++){
                bool h = true;
                for(int j=0;j<notM;j++){
                    if(b[i*2+j]!=a[notS+j]){
                        h = false;
                        break;
                    }
                }
                if(h){
                    allH = true;
                    break;
                }
            }
            if(allH == false){
                printf("No\n");
                continue;
            }
        }
        if(dfs(n-m)){
            printf("Yes\n");
            for(int i=0;i<p.size();i++){
                printf("%d ",p[i]);
            }
            printf("\n");
        }else{
            printf("No\n");
        }
    }

    return 0;
}
