#include "perm.h"
using namespace std;
int C,T;
void init(int c,int t){
    C = c,T = t;
}
std::vector<int> perm(int n){
    std::vector<int> ans,nxt;
    int vis[30005];
    for(int i = 0;i < n;i++) ans.push_back(-1),vis[i] = 0;
    int r,mex = n;
    for(int i = 1;i < n;i++){
        int t = query(i,n - 1);
        if(i && t != mex){
            ans[i - 1] = t,vis[t] = 1;
            if(!t){
                r = i - 1;
                break;
            }
        }
        mex = t;
    }
    mex = query(0,r);
    for(int i = r + 1;i < n - 1;i++){
        int t = query(0,i);
        if(t > mex){
            ans[i] = mex,vis[mex] = 1;
            mex = t;
        }
    }
    if(mex < n) ans[n - 1] = mex,vis[mex] = 1;
    nxt = ans;
    for(int i = 1;i < r;i++) nxt[i] = (ans[i] >= 0 ? ans[i] : nxt[i - 1]);
    for(int i = n - 2;i >= r;i--) nxt[i] = (ans[i] >= 0 ? ans[i] : nxt[i + 1]);
    int tl = r,tr = r;
    for(int i = 0;i < n;i++){
        if(vis[i]) continue;
        while(tr < n && ans[tr] > -1 && nxt[tr] < i) tr++;
        if(tr < n && ans[tr] == -1 && nxt[tr] < i){
            ans[tr] = i,vis[i] = 1;
            tr++;
        }
        while(tl >= 0 && ans[tl] > -1 && nxt[tl] < i) tl--;
        if(!vis[i]){
            ans[tl] = i,vis[i] = 1;
            tl--;
        }
    }
    return ans;
}
