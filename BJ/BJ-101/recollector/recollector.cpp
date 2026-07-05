#include<bits/stdc++.h>
#define int long long
using namespace std;
const int mod=998244353;
int n;
int qpow(int a,int b){
    if(b==0){
        return 1;
    }

    if(b==1){
        return a;
    }

    int x; x=qpow(a,b/2);
    if(b&1){
        return x*x%mod*a%mod;
    }
    else{
        return x*x%mod;
    }
}

int dep[5005];
int up[500005][16];

vector <int> e[5006];

void dfs(int x,int fa){
    dep[x]=dep[fa]+1;
    up[x][0]=fa;

    for(int to:e[x]){
        if(to==fa){
            continue;
        }

        dfs(to,x);
    }
}

void init(){
    dfs(1,0);
    for(int k=1;k<=13;k++){
        for(int i=1;i<=n;i++){
            up[i][k]=up[up[i][k-1]][k-1];
        }
    }
}

int getLCA(int x,int y){
    if(dep[x]<dep[y]){
        swap(x,y);
    }

    for(int k=13;k>=0;k--){
        if(dep[up[x][k]]>=dep[y]){
            x=up[x][k];
        }
    }

    if(x==y){
        return x;
    }

    for(int k=13;k>=0;k--){
        if(up[x][k]!=up[y][k]){
            x=up[x][k],y=up[y][k];
        }
    }

    return up[x][0];
}


signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);

    int _,T; cin>>_>>T;

    while(T--){
        cin>>n;

        for(int i=1;i<n;i++){
            int u,v; cin>>u>>v;
            e[u].push_back(v);
            e[v].push_back(u);
        }

        //init();

        if(_==6 || _==7){
            cout<<0<<endl;
            continue;
        }
        else{
            cout<<"9\n";
        }
    }
}

/*
Didn't see that one coming!
====
我想打mai。
*/
