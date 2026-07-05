#include<bits/stdc++.h>
using namespace std;
#define f(i , l , r) for(int i = l;i <= r;i ++)
#define d(i , l , r) for(int i = r;i >= l;i --)
#define pii pair<int , int>
#define fi first
#define sc second
#define lowbit(x) ((x) & -(x))
#define fre(x) freopen(x".in","r",stdin);freopen(x".out","w",stdout)
#define pb push_back
const int N = 1000 + 10;
int a[N][N] , now[N] , ed;
int n , m , k , p , d[N] , cnt1 , cnt2;
vector<int>vec1[N*N] , vec2[N*N] , vec[N*N] , c[N*N];
int id(int u,int v){
    return (u - 1) * n + v;
}
struct edge{
    int u , v , nxt;
}e[N*N<<1];
int head[N*N] , vis[N*N] , tot;
void add(int u,int v){
    e[++tot] = {u , v , head[u]} , head[u] = tot;
}
void fid(int u,int father,int st){
	vis[u] = 1;
    for(int i = head[u];i;i = e[i].nxt){
        int v = e[i].v;
        if(v == father)continue ;
        if(st != u)vec1[++cnt1].pb(u) , vec1[cnt1].pb(st) , vec1[cnt1].pb(v);
        fid(v , u , st);
    }
}
void report(int c){
	cout << c << " " << 1 << "\n";
}
int t[N];
void input(int A,int B,int C,vector<int>more){
	vec[++cnt] = more , vec[cnt].pb(A) , vec[cnt].pb(B);
    vec[++cnt] = more , vec[cnt].pb(B) , vec[cnt].pb(C);
	vec[++cnt] = more , vec[cnt].pb(C) , vec[cnt].pb(A);
}
void work(){
    ed = 0 , cnt1 = cnt2 = 0;
    f(i , 1,  N*N-1)vec[i].clear() , vec1[i].clear() , vec2[i].clear();
    cin >> n >> m >> k >> p;
    f(i , 1 , n)d[i] = 0 , head[i] = 0;tot = 0;
    f(i , 1 , m){
        int u , v;
        cin >> u >> v;
        a[u][v] = a[v][u] = 1;
        d[u] ++ , d[v] ++;
    }
    f(i , 1 , n * n)head[i] = 0;tot = 0;
    int cnt = 0;
    if(k == 2){
        f(u , 1 , n){
            f(v , 1 , n){
                if(!a[u][v]){
                    vec[++cnt].pb(u) , vec[cnt].pb(v);
                }
            }
        }
        report(n * (n - 1) / 2);
    }
    else if(k == 3){
        int flg = 0;
        f(i , 1 , n){
            if(n - d[i] - 1 & 1){
                if(flg)a[flg][i] ^= 1 , ed ++ , flg = 0;
                else flg = i;
            }
        }
        f(u , 1 , n){
            int lst = 0;
            f(v , 1 , n){
                if(a[u][v])continue ;
                if(lst)add(id(u , lst) , id(u , v)) , add(id(u , v) , id(u , lst));
                else lst = v;
            }
        }
        f(i , 1 , n * n)if(!vis[i])fid(i , i , i);
        f(i , 1 , cnt1)vec[i] = vec1[i];
        report(n * (n - 1) / 2 - ed);
    }
    else {
        int lim = p / 3;
        pii aedge = {0 , 0};
        f(i , 1 , lim - n / 2){
            // xia gao
        }
        int flg = 0;
        if(k & 1){
            f(i , 1 , n){
                if(n - d[i] - 1 & 1){
                    if(flg)a[flg][i] ^= 1 , ed ++ , flg = 0 , aedge = {flg , i};
                    else flg = i;
                }
            }
        }
        else {
            f(i , 1 , n){
                if(n - d[i] - 1 & 1){
                    if(flg){
                        a[flg][i] ^= 1;
                        vec2[++cnt2].pb(flg);
                        vec2[++cnt2].pb(i);
                        f(j , 1 , n){
                            if(j != i && j != flg)continue ;
                            vec2[cnt2].pb(j);
                            vec2[cnt2-1].pb(j);
                            if(vec2[cnt2].size() == k - 2)break ;
                            a[i][j] ^= 1 , a[flg][j] ^= 1;
                        }
                        flg = 0;
                    }
                    else flg = i;
                }
            }
        }
        f(u , 1 , n){
            int lst = 0;
            f(v , 1 , n){
                if(a[u][v])continue ;
                if(lst)add(id(u , lst) , id(u , v)) , add(id(u , v) , id(u , lst));
                else lst = v;
            }
        }
        f(i , 1 , n * n)if(!vis[i])fid(i , i , i);
        if(cnt1 + cnt2 & 1){
            int hyw = (aedge.fi == 1 || aedge.sc == 1) + (aedge.fi == 2 || edge.sc == 2) + 1;
            vec1[++cnt1].pb({aedge.fi , a.edge.sc , hyw});
        }
        if(cnt1 & 1){
			vec1[++cnt1].pb(n) , vec1[cnt1].pb(n-1) , vec1[cnt1].pb(n-2);
			f(i , 1 , k - 2)vec2[cnt2].pb(i);
		}
        for(int i = 1;i <= cnt1;i += 2){
            t[vec1[i][0]] = 1 , t[vec1[i][1]] = 1 , t[vec1[i][2]] = 1;
            t[vec1[i+1][0]] = 1 , t[vec1[i+1][1]] = 1 , t[vec1[i+1][2]] = 1;
            vector<int>more;
            f(j , 1 , n){
                if(!t[i])more.pb(j);
                if(more.size() == k - 2)continue ;
            }
            int A = vec1[i][0] , B = vec1[i][1] , C = vec1[i][2];
            input(A , B , C , more);
            A = vec1[i+1][0] , B = vec1[i+1][1] , C = vec1[i+1][2];
            input(A , B , C , more);
        }
        for(int i = 1;i <= cnt2;i += 2){
			for(int x : vec2[i])
            vector<int>more;
            f(j , 1 , n){
                if(!t[i])more.pb(j);
                if(more.size() == k - 2)continue ;
            }
            int A = vec1[i][0] , B = vec1[i][1] , C = vec1[i][2];
            input(A , B , C , more);
            A = vec1[i+1][0] , B = vec1[i+1][1] , C = vec1[i+1][2];
            input(A , B , C , more);
        }
    }
    f(i , 1 , cnt){
        for(int x : vec[i])cout << x << " ";cout << "\n";
    }
}
signed main(){
	// fre("starmap4");
	ios_base::sync_with_stdio(0);
	cin.tie(0) , cout.tie(0);
    int c , T;cin >> c >> T;
    while(T --)work();
}
