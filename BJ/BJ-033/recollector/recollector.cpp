#include<bits/stdc++.h>
using namespace std;
//const bool tiaoshi=0;
const long long mod=998244353;
long long powk;
long long pow(const long long &x,const long long &a){
    if(a==0)return 1;
    powk=pow(x,a>>1);
    powk=powk*powk%mod;
    if(a&1)powk=powk*x%mod;
    return powk;
}
long long ny(const long long x){
    return pow(x,mod-2);
}
long long ny1[5005];
int n;
vector<int> g[5005];
int deep[5005];
int deep2[5005];
int sz[5005];
long long chance[5005][5005];
long long hp[5005];
long long ans=0;
long long sch[5005];
long long schcopy[5005];
int tar[5005];
void dfs(const int &x,const int &fa){
    sz[x]=1;
    deep2[x]=1;
    int v;
    for(int i=0;i<g[x].size();i++){
        v=g[x][i];
        if(v==fa)continue;
        deep[v]=deep[x]+1;
        dfs(v,x);
        sz[x]+=sz[v];
        deep2[x]=max(deep2[x],deep2[v]+1);
    }
    if(sz[x]==1){
        chance[x][1]=1;
        tar[x]=1;
        return;
    }
    /*
//    if(tiaoshi)if(son>1)cout<<x<<endl;
    if(tiaoshi)cout<<x<<" : "<<endl;
    if(tiaoshi)cout<<"deep : "<<deep[x]<<"  size : "<<sz[x]<<"  deep2 : "<<deep2[x]<<endl;
        */
    memset(sch,0,sizeof(sch));
    sch[0]=1;
    int preds=0;
    for(int i=0;i<g[x].size();i++){
        v=g[x][i];
        if(v==fa)continue;
        for(int i=preds;i>=0;i--){
            for(int k=1;k<=deep2[v];k++){
                sch[i+k]=(sch[i+k]+sch[i]*chance[v][k])%mod;
            }
            sch[i]=0;
        }
        preds+=deep2[v];
    }
    /*
    if(tiaoshi)cout<<"sch :    ";
    if(tiaoshi)for(int i=0;i<=n;i++)cout<<sch[i]<<" ";
    if(tiaoshi)cout<<endl;
        */
    int tox;
    long long ny3;
    for(int i=0;i<g[x].size();i++){
        v=g[x][i];
        if(v==fa)continue;
 //       if(tiaoshi)cout<<"cal : "<<v<<endl;
        memcpy(schcopy,sch,sizeof(sch));
        tox=preds-deep2[v];
        ny3=ny(chance[v][tar[v]]);
        for(int i=0;i<=tox;i++){
            long long cs=schcopy[i+tar[v]]*ny3%mod;
  //          if(tiaoshi)cout<<" -- stideb : "<<schcopy[i+tar[v]]<<"  ***  "<<ny3<<endl;
            for(int j=1;j<=deep2[v];j++){
                schcopy[i+j]=(schcopy[i+j]-cs*chance[v][j]%mod+mod)%mod;
                /*
                if(i==tox&&schcopy[i+j]!=0)exit(2);//Why?
                    */
            }
   //         if(tiaoshi)cout<<" -- sti : "<<i<<"  ---  "<<cs<<endl;
            for(int j=1;j<=deep2[v];j++){
                long long chp=(((cs*chance[v][j]%mod)*j%mod)*ny1[i+j])%mod;
                hp[v]=(hp[v]+chp)%mod;
                chance[x][j+1]=(chp+chance[x][j+1])%mod;
   //             if(tiaoshi)cout<<" ++ hpv "<<j<<" : "<<cs<<" * "<<chance[v][j]<<" * "<<j<<" / "<<i+j<<"  ---  "<<(((cs*chance[v][j]%mod)*j%mod)*ny1[i+j])%mod<<endl;
            }
        }
        ans=((ans+(1-hp[v])*sz[v])%mod+mod)%mod;
   //     if(tiaoshi)cout<<"#hp : "<<hp[v]<<" * "<<sz[v]<<" ---> "<<(((1-hp[v])*sz[v])%mod+mod)%mod<<endl;
    }
    /*FAKE
    else{
        for(int i=0;i<g[x].size();i++){
            v=g[x][i];
            if(v==fa)continue;
            for(int i=1;i<=deep2[v];i++){
                chance[x][i+1]=(chance[x][i+1]+(hp[v]*chance[v][i]))%mod;
            }
        }
    }*/
    for(int i=0;i<=deep2[x];i++){
        if(chance[x][i]!=0){
            tar[x]=i;
            break;
        }
    }
    /*
    if(tiaoshi)cout<<"chan :   ";
    if(tiaoshi)for(int i=0;i<=n;i++)cout<<chance[x][i]<<" ";
    if(tiaoshi)cout<<endl;
    if(tiaoshi)cout<<"tar : "<<tar[x]<<endl;
        */
    return;
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    for(int i=1;i<=5000;i++){
        ny1[i]=ny(i);
    }
    int C,T;
    cin>>C>>T;
    while(T--){
        memset(deep,0,sizeof(deep));
        memset(deep2,0,sizeof(deep2));
        memset(sz,0,sizeof(sz));
        memset(chance,0,sizeof(chance));
        memset(tar,0,sizeof(tar));
        memset(hp,0,sizeof(hp));
        ans=0;
        cin>>n;
        for(int i=1;i<=5000;i++)g[i].clear();
        for(int i=1;i<n;i++){
            int u,v;
            cin>>u>>v;
            g[u].push_back(v);
            g[v].push_back(u);
        }
        deep[1]=1;
        dfs(1,1);
 //       if(tiaoshi)cout<<endl<<endl<<endl;
        cout<<ans<<endl;
  //      if(tiaoshi)cout<<endl<<endl<<endl;
    }
    return 0;
}
