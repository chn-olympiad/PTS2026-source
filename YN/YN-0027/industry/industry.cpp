#include<bits/stdc++.h>
using namespace std;
#define For(x,y,z) for(int x=y;x <= z;x++)
using ll = long long;

inline int read(){
    int x=0,f = 1;char ch;
    while((ch=getchar()) < '0' || ch > '9') if(ch == '-') f = -1;
    while(ch <= '9' && ch >= '0') x = (x << 3)+(x << 1)+(ch^48),ch=getchar();
    return x*f;
}

vector<int> g[100010];
int d[100010],dep[100010],fa[100010][32];

void dfs(int x,int f){
    fa[x][0] = f,dep[x] = dep[f]+1;
    for(auto i : g[x]){
        if(i != f){
            dfs(i,x);
        }
    }
}

int LCA(int x,int y){
    if(x == y) return x;
    if(dep[x] < dep[y]) swap(x,y);
    int depxy = dep[x]-dep[y];
    for(int i = 30;i >= 0;i--){
        if((1 << i)&depxy){
            x = fa[x][i];
        }
    } 
    if(x == y) return x;
    for(int i = 30;i >= 0;i--){
        if(fa[x][i] != fa[y][i]) x = fa[x][i],y = fa[y][i];
    }
    return fa[x][0];
}

int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int c = read();
    if(c == 1){
        int n=read();
        For(i,1,n-1){
            int u=read(),v=read();
            d[u]++,d[v]++;
        }
        int ds = 0;
        For(i,1,n){
            if(d[i] > 1){
                ds = i;
                break;
            } 
        }
        int m=read();
        For(i,1,m){
            int s=read(),t=read(),ox=read(),oy=read(),r=read();
            if(s == t){
                cout << "1\n";
            }else if(ox == 0 && oy == 0){
                if(s != ds && t != ds){
                    if(r >= 3) cout << "1\n";
                    else cout << "0\n";
                }else{
                    if(s == t){
                        cout << "1\n";
                    }else{
                        if(r >= 2) cout << "1\n";
                        else cout << "0\n";
                    }
                }
            }else if(ox == 0 || oy == 0){
                if(s == ds){
                    if(r == 1) cout << "1\n";
                    else cout << "2\n";
                }else if(t == ds){
                    if(r == 1) cout << "1\n";
                    else cout << "2\n";
                }else{
                    if(r == 1) cout << "1\n";
                    else if(r == 2) cout << "2\n";
                    else cout << "3\n";
                }
            }else{
                if(s == ds || t == ds){
                    if(r == 1) cout << "2\n";
                    else cout << "4\n";
                }else{
                    if(r == 1) cout << "3\n";
                    else if(r == 2) cout << "7\n";
                    else cout << "9\n";
                }
            }
        }
    }else if(c <= 4){
        int n=read();
        For(i,1,n-1){
            int u=read(),v=read();
            g[u].push_back(v),g[v].push_back(u);
        }
        int m=read();
        dfs(1,0);
        For(j,1,21){
            For(i,1,n){
                fa[i][j] = fa[fa[i][j-1]][j-1];
            }
        }
        while(m--){
            int s=read(),t=read(),ox=read(),oy=read(),r=read();
            if(r == 1){
                if(ox == 0 && oy == 0){
                    if(s != t) cout << "0\n";
                    else cout << "1\n";
                }else if(ox == 0 || oy == 0){
                    cout << "1\n";
                }else{
                    if(dep[s] < dep[t]) swap(s,t);
                    int lc = LCA(s,t);
                    if(s == t){
                        cout << "1\n";
                    }else if(lc == s || lc == t){
                        cout << dep[s]-dep[t]+1 << "\n";
                    }else{
                        cout << dep[s]-dep[lc]+dep[t]-dep[lc]+1 << "\n";
                    }
                }
            }else{
                if(ox == 0 && oy == 0){
                    if(s == t) cout << "1\n";
                    else if(fa[s][0] == t || fa[t][0] == s) cout << "1\n";
                    else cout << "0\n";
                }else if(ox == 0 || oy == 0){
                    if(s == t){
                        cout << "1\n";
                    }else{
                        cout << "2\n";
                    }
                }else{
                    if(dep[s] < dep[t]) swap(s,t);
                    int lc = LCA(s,t);
                    if(s == t){
                        cout << "1\n";
                    }else if(lc == s || lc == t){
                        cout << (dep[s]-dep[t]+1)*3-2 << "\n";
                    }else{
                        cout << (dep[s]-dep[lc]+dep[t]-dep[lc]+1)*3-2 << "\n";
                    }
                }
            }
        }
    }
    return 0;
}