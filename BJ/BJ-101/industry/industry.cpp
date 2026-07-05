#include<bits/stdc++.h>
#define int long long
using namespace std;

vector <int> e[100005];
int dep[100005];
int up[300005][19];
void dfs(int x,int fa){
    dep[x]=dep[fa]+1;
    up[x][0]=fa;

    for(auto to:e[x]){
        if(to==fa){
            continue;
        }

        dfs(to,x);
    }
}

int c,n;
void init(int x){
    //memset(dep,0,sizeof dep);
    //memset(up,0,sizeof up);
    dfs(x,0);
    for(int k=1;k<19;k++){
        for(int i=1;i<=n;i++){
            up[i][k]=up[up[i][k-1]][k-1];
        }
    }
}

bool operator > (vector <int> x,vector <int> y){
    int len; len=min(x.size(),y.size());
    for(int i=0;i<len;i++){
        if(x[i]>y[i]){
            return 1;
        }

        if(x[i]<y[i]){
            return 0;
        }
    }

    if(x.size()>y.size()){
        return 1;
    }
    else{
        return 0;
    }
}

vector <int> subTree[100005];

vector <int> getSubTree(int x,int id){
    if(subTree[x].size()){
        return subTree[x];
    }

    set <int> ret;

    for(int to:e[x]){
        if(to==up[x][0]){
            continue;
        }

        ret.insert(to);
        vector <int> son=getSubTree(to,0);
        for(int st:son){
            ret.insert(st);
        }
    }

    vector <int> ans;
    for(auto st:ret){
        ans.push_back(st);
    }
    subTree[x]=ans;

    if(id){
        ret.erase(x);

        for(auto st:ret){
            ans.push_back(st);
        }
    }

    return ans;
}

int getLCA(int x,int y){
    if(dep[x]<dep[y]){
        swap(x,y);
    }

    for(int k=18;k>=0;k--){
        if(dep[up[x][k]]<=dep[y]){
            x=up[x][k];
        }
    }

    if(x==y){
        return x;
    }

    for(int k=18;k>=0;k--){
        if(up[x][k]!=up[y][k]){
            x=up[x][k];
            y=up[y][k];
        }
    }

    return up[x][0];
}

int f(int y){
    int ret; ret=1;
    for(int i=1;i<=n;i++){
        ret+=(int)(getSubTree(i,1)>getSubTree(y,1));
    }
    return ret;
}

signed main(){
    freopen("industry2.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>c>>n;

    for(int i=1;i<n;i++){
        int u,v; cin>>u>>v;
        e[u].push_back(v);
        e[v].push_back(u);
    }

    int _; cin>>_;

    init(1);
    while(_--){
        for(int i=1;i<=n;i++){
            subTree[i].clear();
        }
        int s,t,ox,oy,r; cin>>s>>t>>ox>>oy>>r;
        vector <int> X,Y;

        if(ox==0){
            X.push_back(s);
        }
        else{
            int lca; lca=getLCA(s,t);
            int tmp; tmp=s;
            while(tmp!=lca){
                X.push_back(tmp);
                tmp=up[tmp][0];
            }

            tmp=t;
            while(tmp!=lca){
                X.push_back(tmp);
                tmp=up[tmp][0];
            }

            X.push_back(lca);
        }

        if(oy==0){
            Y.push_back(t);
        }
        else{
            if(ox==1){
                Y=X;
            }
            else{
                int lca; lca=getLCA(s,t);
                int tmp; tmp=s;
                while(tmp!=lca){
                    Y.push_back(tmp);
                    tmp=up[tmp][0];
                }

                tmp=t;
                while(tmp!=lca){
                    Y.push_back(tmp);
                    tmp=up[tmp][0];
                }

                Y.push_back(lca);
            }
        }

        int ans; ans=0;
        for(int x:X){
            init(x);
            for(int y:Y){
                if(f(y)<=r){
                    ans++;
                    //cout<<x<<" "<<y<<" "<<f(y)<<endl;
                }
            }
        }

        cout<<ans<<endl;
    }
}

/*
When a shadow falls across your world,
and your enemy wants nothing but your annihilation...
Where will you find allies, in a desperate struggle for survival?
=====
明天arc周年庆力 终于上良怒了
希望有一个byd追加是底力11.2+ 让我爽爽吃到13.01

*/
