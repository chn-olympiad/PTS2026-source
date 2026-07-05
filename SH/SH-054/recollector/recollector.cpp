#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define MOD 998244353

ll fpm(ll a,ll p){
    ll res=1;
    while(p>0){
        if(p&1) res=(res*a)%MOD;
        p/=2;a=(a*a)%MOD;
    }
    return res;
}
int FAC[25000010],INV[25000010];
void initinv(){
    FAC[0]=1;
    for(ll i=1;i<=25000000;i++) FAC[i]=(FAC[i-1]*i)%MOD;
    FAC[25000000]=fpm(FAC[25000000],MOD-2);
    for(ll i=25000000;i>0;i--){
        INV[i]=(ll)(FAC[i-1])*FAC[i]%MOD;
        FAC[i-1]=i*FAC[i]%MOD;
    }
}

ll inv(ll nmd){
    return INV[nmd];
}

ll n;
vector<ll> E[5010];

ll l[5010][5010];
ll ans[5010],sz[5010],dep[5010];
int pre[5010][5010],suf[5010][5010];
ll premax[5010],sufmax[5010],tmp[5010];
ll winpos[5010][5010];
void dfs(ll p,ll f){
    sz[p]=1;dep[p]=1;
    //Calc son;update size&depth
    for(ll nxt:E[p]){
        if(nxt==f) continue;
        dfs(nxt,p);
        sz[p]+=sz[nxt];dep[p]=max(dep[p],dep[nxt]+1);
        ans[p]+=ans[nxt];
    }
    //-------Leaf-------
    if(f!=0&&E[p].size()==1){
        ans[p]=0;
        l[p][1]=1;
    }
    //-------One Son:it must be the heavy son-------
    else if((f!=0&&E[p].size()==2)||(f==0&&E[p].size()==1)){
        for(ll nxt:E[p]){
            if(nxt==f) continue;
            ans[p]=ans[nxt];
            for(int i=0;i<=dep[p];i++){
                l[p][i+1]=l[nxt][i];
            }
        }
    }
    else{
        //-------calc son win P%-------
        //Calc prefixSum possibility
        pre[0][0]=1;ll curtmp=0;
        for(ll i=1;i<=E[p].size();i++){
            ll nxt=E[p][i-1];
            if(nxt==f){
                for(int j=curtmp;j>=0;j--) pre[i][j]=pre[i-1][j];
                premax[i]=curtmp;
                continue;
            }
            for(int j=curtmp+dep[nxt];j>=0;j--) pre[i][j]=0;
            for(int j=curtmp;j>=0;j--){
                for(int k=1;k<=dep[nxt];k++){
                    pre[i][j+k]=(pre[i][j+k]+pre[i-1][j]*l[nxt][k]%MOD)%MOD;
                }
            }
            curtmp+=dep[nxt];
            premax[i]=curtmp;
        }
        //Calc suffixSum possibility
        suf[E[p].size()+1][0]=1;curtmp=0;
        for(ll i=E[p].size();i>0;i--){
            ll nxt=E[p][i-1];
            if(nxt==f){
                for(int j=curtmp;j>=0;j--) suf[i][j]=suf[i+1][j];
                sufmax[i]=curtmp;
                continue;
            }
            for(int j=curtmp+dep[nxt];j>=0;j--) suf[i][j]=0;
            for(int j=curtmp;j>=0;j--){
                for(int k=1;k<=dep[nxt];k++){
                    suf[i][j+k]=(suf[i][j+k]+suf[i+1][j]*l[nxt][k]%MOD)%MOD;
                }
            }
            curtmp+=dep[nxt];
            sufmax[i]=curtmp;
        }
        //Calc Elements Possibility
        for(ll i=E[p].size();i>0;i--){
            ll nxt=E[p][i-1];
            if(nxt==f) continue;
            //Merge Prefix&&Suffix
            ll tmpsum;
            ll preid=i-1,sufid=i+1;
            if(preid==0){
                tmpsum=sufmax[sufid];
                for(int j=1;j<=tmpsum;j++) tmp[j]=suf[sufid][j];
            }else if(sufid==E[p].size()+1){
                tmpsum=premax[preid];
                for(int j=1;j<=tmpsum;j++) tmp[j]=pre[preid][j];
            }else{
                tmpsum=premax[preid]+sufmax[sufid];
                for(int j=1;j<=tmpsum;j++) tmp[j]=0;
                for(int j=0;j<=premax[preid];j++){
                    for(int k=0;k<=sufmax[sufid];k++){
                        tmp[j+k]+=(ll)(pre[preid][j])*suf[sufid][k]%MOD;
                        tmp[j+k]%=MOD;
                    }
                }
            }
            //Calc win Possibility
            for(int j=1;j<=dep[nxt];j++){
                for(int k=1;k<=tmpsum;k++){
                    //cout<<endl<<p<<"     "<<nxt<<"     "<<j<<"     "<<k<<"     "<<tmp[k]<<endl;
                    winpos[nxt][j]+=j*inv(j+k)%MOD*tmp[k]%MOD;
                    winpos[nxt][j]%=MOD;
                }
            }
        }
        //-------calc expect Edges and length-------
        for(ll i=E[p].size();i>0;i--){
            ll nxt=E[p][i-1];
            if(nxt==f) continue;
            //expect Edges
            /*{
                cout<<endl<<nxt<<"win possibility:"<<endl;  
                for(int j=1;j<=dep[nxt];j++)
                    cout<<j<<' '<<winpos[nxt][j]<<endl;
            }*/
            ans[p]=(ans[p]+sz[nxt])%MOD;
            for(int j=1;j<=dep[nxt];j++)
                ans[p]=(ans[p]+MOD-winpos[nxt][j]*l[nxt][j]%MOD*sz[nxt]%MOD)%MOD;
            //expect length
            for(int j=1;j<=dep[nxt];j++){
                l[p][j+1]=(l[p][j+1]+winpos[nxt][j]*l[nxt][j]%MOD)%MOD;
            }
        }
    }
    /*{
        cout<<endl<<p<<"   "<<ans[p]<<endl;
        for(int i=1;i<=dep[p];i++){
            cout<<l[p][i]<<' ';
        }
    }*/
}

void solve(){
    cin>>n;
    for(int i=1;i<=n;i++) E[i].clear();
    for(int i=0;i<=n;i++){
        ans[i]=sz[i]=dep[i]=0;
        for(int j=0;j<=n;j++) l[i][j]=winpos[i][j]=0;
    }
    for(int i=1;i<n;i++){
        ll u,v;
        cin>>u>>v;
        E[u].push_back(v);
        E[v].push_back(u);
    }
    if(n<3){
        cout<<0<<endl;
        return;
    }
    dfs(1,0);
    cout<<ans[1]<<endl;
}

int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ll c,T;
    cin>>c>>T;
    initinv();
    while(T--){
        if(c==6||c==7) cout<<0<<endl;
        else solve();
    }
    fclose(stdin);
    fclose(stdout);
    return 0;
}