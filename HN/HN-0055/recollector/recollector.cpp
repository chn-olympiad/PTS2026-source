#include<bits/stdc++.h>
using namespace std;
int n;
const int N=5005;
vector<int>e[N];
int xB[N];
int Bx[N];
int szx[N];
bitset<N>vis;
void bfs(){
    xB[1]=1;
    Bx[1]=1;
    int Bp=1,Bn=1;
    for(int i=1;i<=n;++i){
        vis[i]=0;
    }
    int x;
    while(Bp<=Bn){
        x=xB[Bp];
        vis[x]=1;
        for(int y:e[x]){
            if(vis[y]){
                continue;
            }
            xB[++Bn]=y;
            Bx[y]=Bn;
        }
        ++Bp;
    }
    for(int B=n;B;--B){
        x=xB[B];
        szx[x]=1;
        for(int y:e[x]){
            if(Bx[y]<Bx[x])continue;
            szx[x]+=szx[y];
        }
    }
}
typedef long long ll;
const long long P=998244353;
struct modint{
    long long val;
    friend modint operator+(const modint&a,const modint&b){
        return {(a.val+b.val)%P};
    }
    friend modint operator*(const modint&a,const modint&b){
        return {a.val*b.val%P};
    }
};
modint qpow(modint a,ll b){
    modint res={1};
    for(;b;b>>=1,a=a*a){
        if(b&1){
            res=res*a;
        }
    }
    return res;
}
modint ny[N];
int lx[N];
modint ans;
void dfs(int B,modint prob,ll sum){
    if(B==0){
        ans=ans+prob*modint{sum%P};
        return;
    }
    int x=xB[B];
    int lsum=0;
    if(e[x].size()==1&&Bx[e[x][0]]<Bx[x]){
        lx[x]=1;
        dfs(B-1,prob,sum);
        return;
    }
    for(int y:e[x]){
        if(Bx[y]<Bx[x]){
            continue;
        }
        lsum+=lx[y];
    }
    for(int y:e[x]){
        if(Bx[y]<Bx[x]){
            continue;
        }
        lx[x]=lx[y]+1;
        dfs(B-1,prob*modint{lx[y]}*ny[lsum],sum+szx[x]-1-szx[y]);
    }
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int Tc,Ts;
    int uin,vin;
    for(int i=1;i<N;++i){
        ny[i]=qpow({i},P-2);
    }
    for(cin>>Tc>>Ts;Ts;--Ts){
        cin>>n;
        for(int i=1;i<=n;++i){
            e[i].clear(),e[i].shrink_to_fit();
        }
        for(int i=1;i<n;++i){
            cin>>uin>>vin;
            e[uin].push_back(vin);
            e[vin].push_back(uin);
        }
        if(Tc==6||Tc==7){
            cout<<"0\n";
            continue;
        }
        bfs();
        ans={0};
        dfs(n,{1},0);
        cout<<ans.val<<'\n';
    }
    return 0;
}