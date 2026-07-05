#include <bits/stdc++.h>
using namespace std;
int C,n,m,u,vv,ss[100005],tt[100005],ox[100005],oy[100005],rr[100005];
vector<int> v[100005];
inline int rk1(int g,int x,int y){
    if(x == g) return (y == g ? 1 : 2);
    if(y != g && y != x) return 3;
    return ((y == g && x == 1 || y == x && x != 1) ? 1 : 2);
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin >> C >> n;
    for(int i = 1;i < n;i++){
        cin >> u >> vv;
        v[u].push_back(vv);
        v[vv].push_back(u);
    }
    cin >> m;
    for(int i = 1;i <= m;i++) cin >> ss[i] >> tt[i] >> ox[i] >> oy[i] >> rr[i];
    if(C <= 1){
        int g;
        for(int i = 1;i <= n;i++) if(v[i].size() == n - 1) g = i;
        for(int i = 1;i <= m;i++){
            int ans = 0;
            vector<int> a,b,c;
            if(ss[i] != tt[i]){
                if(ss[i] == g) c = {g,tt[i]};
                else if(tt[i] == g) c = {ss[i],g};
                else c = {ss[i],g,tt[i]};
            }else c = {ss[i]};
            if(ox[i]) a = c;
            else a = {ss[i]};
            if(oy[i]) b = c;
            else b = {tt[i]};
            for(int j:a) for(int k:b) ans += (rk1(g,j,k) <= rr[i]);
            cout << ans << '\n';
        }
        return 0;
    }
    return 0;
}
