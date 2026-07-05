#include <bits/stdc++.h>
using namespace std;
const int N = 205;
int c,t,n,k,a[N],b[N];
bool ans;
void dfs(int h){
    if(ans) return;
    if(h > 15) return;
    a[h] = 0;
    if(h >= n){
        bool ok = 0;
        for(int i = 1;i <= h;i++){
            bool flag = 0;
            for(int j = i;j <= h;j++)
                if(a[j] != b[j]){flag = 1;break;}
            if(!flag){ok = 1;break;}
        }
        if(ok){
            int cnt = 0;
            for(int i = 1;i <= h;i++){
                for(int j = i;j <= h;j++)
                    if(a[j] > b[j])break;
                    else cnt++;
                if(cnt > k) break;
            }
            if(cnt == k){
                ans = 1;
                for(int i = 1;i <= h;i++) cout << a[i];
                return;
            }
        }
    }
    dfs(h + 1);
    a[h] = 1;
    if(h >= n){
        bool ok = 0;
        for(int i = 1;i <= h;i++){
            bool flag = 0;
            for(int j = i;j <= h;j++)
                if(a[j] != b[j]){flag = 1;break;}
            if(!flag){ok = 1;break;}
        }
        if(ok){
            int cnt = 0;
            for(int i = 1;i <= h;i++){
                for(int j = i;j <= h;j++)
                    if(a[j] > b[j])break;
                    else cnt++;
                if(cnt > k) break;
            }
            if(cnt == k){
                ans = 1;
                for(int i = 1;i <= h;i++) cout << a[i];
                return;
            }
        }
    }
    dfs(h + 1);
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    scanf("%d%d",&c,&t);
    while(t--){
        scanf("%d%d",&n,&k);
        for(int i = 1;i <= n;i++) scanf("%1d",&b[i]);
        ans = 0;
        dfs(1);
        if(!ans) cout << "Impossible";
        cout << "\n";
    }
}
