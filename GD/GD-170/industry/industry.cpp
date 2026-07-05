#include<algorithm>
#include<stdio.h>
#define ll long long
#define N 100005

using namespace std;

ll rd() {
	char c=getchar(); ll x=0, y=1;
	while(!(c >= '0' && c <= '9' || c == '-')) c=getchar();
	if(c == '-') y=-1, c=getchar();
	while(c >= '0' && c <= '9') x=x*10+c-'0', c=getchar();
	return x*y;
}

int C;
int n;
int head[N], to[N<<1], nex[N<<1], m1;
void add(int u, int v) {to[++m1]=v, nex[m1]=head[u], head[u]=m1;}
int m;
struct ques {
    int s, t, ox, oy, r;
} Q[N];

int dep[N];
int f[N][25];
void dfs(int now, int last) {
    dep[now]=dep[last]+1; f[now][0]=last;
    for(int i=1; i<=20; i++) f[now][i]=f[f[now][i-1]][i-1];
    for(int i=head[now]; i; i=nex[i]) {
        int st=to[i]; if(st == last) continue;
        dfs(st, now);
    }
}
int lca(int u, int v) {
    if(dep[u] < dep[v]) swap(u, v);
    for(int i=20; i>=0; i--) if(dep[f[u][i]] >= dep[v]) u=f[u][i];
    if(u == v) return u;
    for(int i=20; i>=0; i--) if(f[u][i] != f[v][i]) u=f[u][i], v=f[v][i];
    return f[u][0];
}
int dist(int u, int v) {
    int d=lca(u, v);
    // printf("%d %d %d %d\n", u, v, d, dep[u]+dep[v]-2*dep[d]);
    return dep[u]+dep[v]-2*dep[d];
}

void case1(int s, int t, int ox, int oy, int r) {
    // printf("%d %d %d %d %d: ", s, t, ox, oy, r);
    if(ox == 0 && oy == 0) {printf("%d\n", (s == t) ? 1 : 0);}
    if(ox == 0 && oy == 1) {printf("%d\n", 1);}
    if(ox == 1 && oy == 0) {printf("%d\n", 1);}
    if(ox == 1 && oy == 1) {printf("%d\n", dist(s, t)+1);}
}

int case2(int s, int t, int r) {
    if(dist(s, t) > 1) return 0;
    if(s == t) return 1;
    return 1;
}

void dfs1(int now, int last) {
    for(int i=head[now]; i; i=nex[i]) {
        int st=to[i]; if(st == last) continue;
        dfs1(st, now);
    }
}

void solve1(int s, int t, int r) {

}

int in[N];

int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
    C=rd();
    n=rd();
    for(int i=1; i<n; i++) {
        int u=rd(), v=rd();
        add(u, v), add(v, u);
        in[u]++, in[v]++;
    }
    int root=0;
    if(C == 1) {
        for(int i=1; i<=n; i++) if(in[i] != 0) root=i;
    }
    dfs(1, 0);
    m=rd();
    for(int i=1; i<=m; i++) {
        Q[i].s=rd(), Q[i].t=rd(), Q[i].ox=rd(), Q[i].oy=rd(), Q[i].r=rd();
        if(C == 2) case1(Q[i].s, Q[i].t, Q[i].ox, Q[i].oy, Q[i].r); 
        else if(C >= 3 && C <= 4) {
            printf("%d\n", case2(Q[i].s, Q[i].t, Q[i].r));
        }
        else if(Q[i].ox == 0 && Q[i].oy == 0) {
            solve1(Q[i].s, Q[i].t, Q[i].r);
        }
    }
	return 0;
}
