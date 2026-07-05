#include <bits/stdc++.h>
// weiyifeijiaohuti.
// xianranwohaishibuhui.
// freopen("industry.in","r",stdin);
// freopen("industry.out","w",stdout);
// ^ xiyinduzheyueduxingqu.

/*yuni,ruchunshuiyinglihua*/
using namespace std;
int c,n,m;
vector<int> g[100005];
inline void chn(int u,int x,int y,vector<int>&o){
    o.push_back(x);
    if(x == y) return;
    o.push_back(y);
    if(x != u && y != u) o.push_back(u);
}
inline void jh(int u){
    scanf("%d",&m);
    while(m--){
        int s,t,ox,oy,r;
        vector<int> X,Y;
        scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
        if(ox) chn(u,s,t,X);
        else X.push_back(s);
        if(oy) chn(u,s,t,Y);
        else Y.push_back(t);
        int cnt = 0;
        for(int x : X){
            for(int y : Y){
                    //printf("%d %d %d\n",x,y,u);
                if(x ^ u){
                    if(x == y) cnt += (1 <= r);
                    else if(y ^ u) cnt += (3 <= r);
                    else cnt += (2 <= r);
                }
                else{
                    if(x == y) cnt += (1 <= r);
                    else cnt += (2 <= r);
                }
            }
        }
        printf("%d\n",cnt);
    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    scanf("%d%d",&c,&n);
    for(int i = 1;i < n;i++){
        int x,y;
        scanf("%d%d",&x,&y);
        g[x].push_back(y);
        g[y].push_back(x);
    }
    int p = 0;
    for(int i = 1;i <= n;i++){
        if(g[i].size() > g[p].size()) p = i;
    }
    if(g[p].size() == n - 1){
        jh(p);
    }
    else{
        jh(p);
    }
    return 0;
}
