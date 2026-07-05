#include<bits/stdc++.h>
#define mod 998244353
#define int unsigned long long
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
int c,t,A,n;
vector<int>g[5005];
int gcd(int x,int y){
    if(y==0)return x;
    return gcd(y,x%y);
}
int qpow(int x){
    int k=mod-2,base=x%mod,ans=1;
    while(k){
        if(k&1){
            ans*=base;
            ans%=mod;
        }
        k>>=1;
        base=base*base;
        base%=mod;
    }
    return ans;
}
struct ly_ml_int{
    int U,D;
    ly_ml_int operator+(ly_ml_int that){
        ly_ml_int tmp;
        tmp.D=that.D*D;
        tmp.U=that.D*U+D*that.U;
        int G=gcd(tmp.D,tmp.U);
        if(tmp.U==0)return tmp;
        tmp.D/=G;
        tmp.U/=G;
        return tmp;
    }
    ly_ml_int operator*(ly_ml_int that){
        ly_ml_int tmp;
        tmp.D=that.D*D;
        tmp.U=that.U*U;
        int G=gcd(tmp.D,tmp.U);
        tmp.D/=G;
        tmp.U/=G;
        return tmp;
    }
    ly_ml_int operator*(int that){
        ly_ml_int tmp;
        tmp.D=D;
        tmp.U=that*U;
        int G=gcd(tmp.D,tmp.U);
        tmp.D/=G;
        tmp.U/=G;
        return tmp;
    }
    int operator~(){
        return U%mod*qpow(D)%mod;
    }
}ans;
vector<pair<ly_ml_int,int> >f[5005];
int fa[5005],siz[5005],dep[5005];
void dfs1(int now,int lst){
    //if(now==10)cout<<lst<<"!!!"<<'\n';
    dep[now]=dep[lst]+1;
    siz[now]=1;
    fa[now]=lst;
    for(int i=0;i<g[now].size();i++)
        if(g[now][i]!=lst){
            //if(now==10)cout<<g[now][i]<<"!!!"<<siz[10]<<"@@@";
            dfs1(g[now][i],now);
            siz[now]+=siz[g[now][i]];
        }
   // cout<<now<<' '<<siz[now]<<'\n';
}
stack<pair<ly_ml_int,int> >chosen,tmp;
void dfs2(int buf,int now,int sum,ly_ml_int pos){
    if(now!=g[buf].size()&&g[buf][now]==fa[buf])now++;
    if(now==g[buf].size()){
        //cout<<"!";
        int np=now-1;
        while(!chosen.empty()){
            if(g[buf][np]==fa[buf])np--;
            tmp.push(chosen.top());
            chosen.pop();
            ly_ml_int res,ret;
            res.D=sum;
            res.U=tmp.top().se;
            ret.D=sum;
            ret.U=sum-tmp.top().se;
            ans=ans+ret*pos*siz[g[buf][np--]];
            f[buf].pb(mp(pos*res,tmp.top().se+1));
        }
        while(!tmp.empty()){
            chosen.push(tmp.top());
            tmp.pop();
        }
        return;
    }
    for(int i=0;i<f[g[buf][now]].size();i++){
        chosen.push(f[g[buf][now]][i]);
        dfs2(buf,now+1,sum+f[g[buf][now]][i].se,pos*f[g[buf][now]][i].fi);
        chosen.pop();
    }
}
void dfs3(int now,int lst){
    for(int i=0;i<g[now].size();i++)
        if(g[now][i]!=lst)dfs3(g[now][i],now);
    ly_ml_int tp;
    tp.D=1;
    tp.U=1;
    if(g[now].size()!=1||now==1){
        dfs2(now,0,0,tp);
        return;
    }
    f[now].pb(mp(tp,1));
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    cin>>c>>t;
    for(int i=0;i<t;i++){
        A=1;
        ans.U=0;
        ans.D=1;
        cin>>n;
        for(int j=1;j<=n;j++){
            g[j].clear();
            f[j].clear();
        }
        for(int j=0;j<n-1;j++){
            int u,v;
            cin>>u>>v;
            if(u+1!=v)A=0;
            g[u].pb(v);
            g[v].pb(u);
        }
        if(A){
            cout<<0<<'\n';
            /*for(int j=1;j<=n;j++)
                g[j].clear();*/
            continue;
        }
        dfs1(1,1);
        dfs3(1,1);
        /*for(int j=1;j<=n;j++)
            cout<<fa[j]<<' ';
        cout<<'\n';*/
        /*for(int j=1;j<=n;j++){
            for(int k=0;k<f[j].size();k++)
                cout<<f[j][k].fi.U<<' '<<f[j][k].fi.D<<' '<<f[j][k].se<<'!';
            cout<<'\n';
        }*/
        //cout<<ans.U<<' '<<ans.D<<'\n';
        cout<<~ans<<'\n';
    }
    return 0;
}
/*
Will it be the next RECALL?
I do not know,so...RP+++++++++++++++++++++++++++++++++++++++++++++++++
If this is the end of OI,let me remember it forever,or forget it immediately.
But...I will never be regreted
excepted score:28pts(I am too weak)
--------------------------------------by ly
*/