#include<bits/stdc++.h>
using namespace std;
int n,c;
vector<int> b[100005];
vector<int> tmp[100005];
int ans[100005],flag[100005];
vector<pair<int,int> > gx[100005];
int r[100005];
int ans2[100005];
inline void solve(int x,int y,int i){
    if(x == y){
        ans2[i]++;
        return;
    }
    if(c == 1){
        if(b[x].size() == 1 && b[y].size() == 1){
            if(r[i] >= 3){
                ans2[i]++;
                return;
            }
            return;
        }
        if(r[i] >= 2){
            ans2[i]++;
        }
        return;
    }
    gx[x].push_back({y,i});
}
int tmp2[100005];
inline int cmp(int x,int y){
    //return 0;
    //assert(x > 0);
    //assert(y > 0);
    //cout << x << " " << y << "   ";
    if(y == 0){
        //cout << x << ".....\n";
        return 0;
    }
    //assert(x <= n);
    //assert(y <= n);
    for(int i = 2;i < min(tmp[x].size(),tmp[y].size());i++){
        assert(i < tmp[x].size());
        assert(i < tmp[y].size());
        int tmpp = cmp(tmp[x][i],tmp[y][i]);
        //return 0;
        if(tmpp){
            return tmpp;
        }
    }
    //return 0;
    return 0 - (tmp[x].size() < tmp[y].size()) + (tmp[x].size() > tmp[y].size());
}
inline void dfs(int x,int fa){
    //cout << x << " ";
    if(b[x].size() == 1 && b[x][0] == fa){
        tmp[x].push_back(x);
        return;
    }
    tmp[x].push_back(x);
    for(int i = 0;i < b[x].size();i++){
        if(b[x][i] != fa){
            dfs(b[x][i],x);
            int cnt = tmp[b[x][i]].size() + tmp[x].size() - 2;
            int i2 = 2,i3 = 1,i4 = 2;
            while(i2 <= cnt){
                if(i3 >= tmp[b[x][i]].size()){
                    tmp2[i2++] = tmp[x][i4++];
                }else if(i4 >= tmp[x].size()){
                    //i2++;
                    tmp2[i2++] = tmp[b[x][i]][i3++];
                }else{
                    if(b[x][i] == 3){
                        cmp(tmp[b[x][i]][i3],tmp[x][i4]);
                        //break;
                    }
                    if(cmp(tmp[b[x][i]][i3],tmp[x][i4]) <= 0){
                        //i2++;
                        tmp2[i2++] = tmp[x][i4++];
                    }else{
                        tmp2[i2++] = tmp[b[x][i]][i3++];
                    }
                }
            }
            tmp[x].clear();
            tmp[x].push_back(0);
            for(int j = 1;j <= cnt;j++){
                tmp[x].push_back(tmp2[j]);
            }
        }
    }
    tmp[x][1] = x;
}
int f[100005][25],d[100005];
inline void solvey(int x,int s,int t,int oy,int i,int l){
    if(r[i] == 1){
        ans2[i] += (x == t || oy);
        return;
    }
    //cout << '\n';
    if(oy){
        int y = s;
        while(y != l){
            solve(x,y,i);
            y = f[y][0];
        }
        y = t;
        while(y != l){
            solve(x,y,i);
            y = f[y][0];
        }
        solve(x,l,i);
    }else{
        solve(x,t,i);
    }
}
inline void solvex(int s,int t,int ox,int oy,int i,int l){
    if(ox){
        int x = s;
        while(x != l){
            solvey(x,s,t,oy,i,l);
            x = f[x][0];
        }
        x = t;
        while(x != l){
            solvey(x,s,t,oy,i,l);
            x = f[x][0];
        }
        solvey(l,s,t,oy,i,l);
    }else{
        return solvey(s,s,t,oy,i,l);
    }
}
void dfs2(int x,int fa){
    f[x][0] = fa;
    for(int i = 0;i < b[x].size();i++){
        if(b[x][i] == fa){
            continue;
        }
        d[b[x][i]] = d[x] + 1;
        dfs2(b[x][i],x);
    }
}
inline int lca(int x,int y){
    if(d[x] < d[y]){
        swap(x,y);
    }
    for(int i = 20;i >= 0;i--){
        if(d[x] - (1 << i) >= d[y]){
            x = f[x][i];
        }
    }
    if(x == y){
        return x;
    }
    for(int i = 20;i >= 0;i--){
        if(f[x][i] != f[y][i]){
            x = f[x][i];
            y = f[y][i];
        }
    }
    return f[x][0];
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    cin >> c;
    cin >> n;
    for(int i = 1;i < n;i++){
        int u,v;
        cin >> u >> v;
        b[u].push_back(v);
        b[v].push_back(u);
    }
    dfs2(1,0);
    for(int i = 1;i <= 20;i++){
        for(int j = 1;j <= n;j++){
            f[j][i] = f[f[j][i - 1]][i - 1];
        }
    }
    int m;
    cin >> m;
    for(int i = 1;i <= m;i++){
        int s,t,ox,oy;
        cin >> s >> t >> ox >> oy >> r[i];
        int l = lca(s,t);
        solvex(s,t,ox,oy,i,l);
    }
    for(int i = 1;i <= n;i++){
        if(gx[i].size()){
            for(int j = 1;j <= n;j++){
                tmp[j].clear();
                tmp[j].push_back(0);
            }
            //return 0;
            dfs(i,0);
            //return 0;
            int lst = 0;
            for(int j = 1;j <= n;j++){
                if(cmp(tmp[i][j],tmp[i][j - 1])){
                    lst = j - 1;
                }
                ans[tmp[i][j]] = lst + 1;
            }
            for(int j = 0;j < gx[i].size();j++){
                ans2[gx[i][j].second] += (ans[gx[i][j].first] <= r[gx[i][j].second]);
            }
        }
    }
    for(int i = 1;i <= m;i++){
        cout << ans2[i] << '\n';
    }
    return 0;
}
