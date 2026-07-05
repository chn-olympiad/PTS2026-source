#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int maxN = 3e4+10;
void init(int c, int t) {
    return;
}
bool vis[maxN];
int pos[maxN];
std::vector<int> perm(int n) {
    for(int i = 0;i < n;i++) vis[i] = 0;
    for(int i = 0;i < n;i++) pos[i] = -1;
    int now = 0;
    vector<int> ans;

    if(n <= 100){
        int ans2[105];
        for(int i = 0;i <= 100;i++) ans2[i] = -1;
        int pos_0;
        for(int i = 0;i < n;i++){
            if(query(i,i)==1) pos_0 = i;
        }
        now = 1;ans2[pos_0] = 0;

        int lst1 = pos_0,lst2 = pos_0;
        for(int i = lst1;i >= 0;i--){
            int x = query(i,lst2);
            if(x != now){
                ans2[i] = now;
                for(int awa = now+1;awa < x;awa++){
                    for(int k = i+1;k < lst2;k++){
                        if(ans2[k] != -1) continue;
                        ans2[k] = awa;
                        break;
                    }
                }
                now = x;
                //continue;
            }
            for(int j = lst2+1;j < n;j++){
                x = query(i,j);
                if(x != now){
                    ans2[j] = now;
                    for(int awa = now+1;awa < x;awa++){
                        for(int k = j-1;k >= i;k--){
                            if(ans2[k] != -1) continue;
                            ans2[k] = awa;
                            break;
                        }
                    }
                    now = x;
                    lst2 = j;
                }
            }
        }

        for(int i = 0;i < n;i++) ans.push_back(ans2[i]);
        return ans;
    }

    int fir = query(0,0);
    if(fir == 1){
        now = 1;pos[0] = 0;vis[0] = 1;
        for(int i = 1;i < n;i++){
            int x = query(0,i);
            if(x != now){
                pos[i] = now;
                vis[now] = 1;
                now = x;
            }
        }
        int p = 0;
        for(int i = 0;i < n;i++){
            if(pos[i] != -1){
                ans.push_back(pos[i]);
                continue;
            }
            while(vis[p]) p++;
            ans.push_back(p++);
        }
        return ans;
    }
    return ans;
}
