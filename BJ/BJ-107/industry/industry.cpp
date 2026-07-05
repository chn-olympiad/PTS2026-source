#include <bits/stdc++.h>
using namespace std;
#define MAXN 100005
int n;
vector<int> edge[MAXN];
int du[MAXN];
int zhu;
int judge(int x,int y){//x shi gen,y shi wen
    if(x == zhu){
        if(y == zhu) return 1;
        else return 2;
    }else{
        if(x == y) return 1;
        else if(y == zhu) return 2;
        else return 3;
    }
}
int fa[MAXN][20];
int dep[MAXN];
int xia[MAXN];
void dfs(int now,int f){
    fa[now][0] = f;
    dep[now] = dep[f] + 1;
    for(int v : edge[now]){
        if(v == f) continue;
        dfs(v,now);
    }
    xia[f] = max(xia[f],xia[now] + 1);
}
int lca(int u,int v){
    if(dep[u] < dep[v]) swap(u,v);
    for(int j = 18; j >= 0; j--){
        if(dep[u] >= (1 << j) && dep[fa[u][j]] > dep[v]) u = fa[u][j];
    }
    if(dep[u] != dep[v]) u = fa[u][0];
    for(int j = 18; j >= 0; j--){
        if(dep[u] >= (1 << j) && fa[u][j] != fa[v][j]) u = fa[u][j],v = fa[v][j];
    }
    if(u != v) u = fa[u][0],v = fa[v][0];
    return u;
}
int length(int s,int t){
    int lcalca = lca(s,t);
    return dep[s] + dep[t] - 2 * dep[lcalca] + 1;
}
int ranking[MAXN];
int hou[MAXN];
int battle(int x,int y){//0:win 1:draw 2:lose
    if(xia[x] != xia[y]) return (xia[x] > xia[y] ? 0 : 2);
    vector<int> A,B;
    for(int v : edge[x]) if(v != fa[x][0]) A.push_back(ranking[v]);
    for(int v : edge[y]) if(v != fa[y][0]) B.push_back(ranking[v]);
    sort(A.begin(),A.end()); sort(B.begin(),B.end());
    for(int i = 0; i < min(A.size(),B.size()); i++){if(A[i] < B[i]) return 0; else if(A[i] > B[i]) return 2;}
    if(A.size() > B.size()) return 0;
    else if(A.size() < B.size()) return 2;
    else return 1;
}
void cal_ranking(int now){
    int cnt = 0;
    for(int v : edge[now]){
        if(v == fa[now][0]) continue;
        cal_ranking(v); cnt++;
    }
    if(!cnt){ ranking[now] = 0; return ;}
    int zuo = -10000000,you = 1;//zuo - you
    for(int i = 1; i <= n; i++){
        if(zuo >= ranking[i] || ranking[i] >= you) continue; 
        int tmp = battle(now,i);
        if(tmp == 0) you = ranking[i];
        else if(tmp == 1) {ranking[now] = ranking[i]; return ;}
        else zuo = ranking[i];
    }
    if(zuo == -10000000) ranking[now] = you - 1;
    else{
        for(int i = 1; i <= n; i++){
            if(ranking[i] <= zuo) ranking[i]--;
        }
        ranking[now] = you-1;
    }
}
int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int c; scanf("%d",&c);
    scanf("%d",&n);
    for(int i = 1; i < n; i++){
        int u,v; scanf("%d%d",&u,&v);
        edge[u].push_back(v);
        edge[v].push_back(u);
        du[u]++,du[v]++;
    }
    if(c == 1){
        for(int i = 1; i <= n; i++){    
            if(du[i] == n-1){zhu = i; break;}
        }
        int m; scanf("%d",&m);
        while(m--){
            int s,t,ox,oy,r; scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
            vector<int> A,B; 
            int aaaaa = A.size(); for(int i = 0; i < aaaaa; i++) A.pop_back();
            int bbbbb = B.size(); for(int i = 0; i < bbbbb; i++) B.pop_back();
            if(ox == 0) A.push_back(s);
            else{
                A.push_back(s);
                if(s != zhu) A.push_back(zhu);
                if(t != s && t != zhu) A.push_back(t);
            }
            if(oy == 0) B.push_back(t);
            else{
                B.push_back(t);
                if(t != zhu) B.push_back(zhu);
                if(t != s && s != zhu) B.push_back(s);
            }
            int ans = 0;
            for(int u : A) for(int v : B) ans = ans + (judge(u,v) <= r);
            printf("%d\n",ans);
        }   
    }
    if(c == 2){
        dfs(1,0);
        for(int j = 1; j <= 18; j++){
            for(int i = 1; i <= n; i++) fa[i][j] = fa[fa[i][j-1]][j-1];
        }
        int m; scanf("%d",&m);
        while(m--){
            int s,t,ox,oy,r; scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
            if(ox == 0 && oy == 0) {if(s == t) printf("1\n"); else printf("0\n");}
            if(ox == 0 && oy == 1) printf("1\n");
            if(ox == 1 && oy == 0) printf("1\n");
            if(ox == 1 && oy == 1) printf("%d\n",length(s,t));
            
        }
    }
    if(c == 3 || c == 4 || c == 5 || c == 6 || c == 7 || c == 8 || c == 9 || c == 10 || c == 11){//ox = 0,oy = 0
        int m; scanf("%d",&m);
        while(m--){
            int s,t,ox,oy,r; scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
            for(int i = 1; i <= n; i++) xia[i] = 0;
            dfs(s,0);
            int cnt = 1;
            for(int i = 1; i <= n; i++) ranking[i] = 1;
            cal_ranking(t);
            for(int i = 1; i <= n; i++){
                if(xia[i] > xia[t]) cnt++;
                else if(xia[i] == xia[t]){
                     cal_ranking(i);
                     if(ranking[i] < ranking[t]) cnt++;
                }
                if(cnt > r) break;
            }
            printf("%d\n",(cnt <= r ? 1 : 0));
        }
    }
    return 0;
}