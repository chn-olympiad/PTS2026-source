#include<bits/stdc++.h>
#define rep(i,n) for(int i=0;i<n;i++)
#define forn(i,a,n) for(int i=a;i<n;i++)
#define ford(i,n) for(int i=n-1;i>=0;i--)
#define vi vector<int>
#define fr first
#define se second
#define pii pair<int,int>
#define pb push_back
#define sz(s) (int)(s.size())
#define all(s) s.begin(),s.end()
#define int long long
#define re return
using namespace std;
int c,n;
vi v[200010];
vector<pii> qry[100010];
int res[100010],qr[100010];
vi id[100010];
int rk[200010],mxdep[200010];
vi son[200010];
vi dot[200010];
int nid[200010];
bool ff=0;
void pre(int x,int fx){
    // if(ff){
    //     cout<<x<<" "<<fx<<"\n";
    // }
    son[x].clear();
    mxdep[x]=1;
    for(int u:v[x]){
        if(u==fx)continue;
        son[x].pb(u);
        pre(u,x);
        mxdep[x]=max(mxdep[x],mxdep[u]+1);
    }
}
void pre1(int x,int fx){
    mxdep[x*2]=1;
    son[x*2].clear();
    for(int u:v[x]){
        if(u==fx)continue;
        son[x*2].pb(u*2);
        pre1(u,x);
        mxdep[x*2]=max(mxdep[x*2],mxdep[u*2]+1);
    }
}
void pre2(int x,int fx){
    
    for(int u:v[x]){
        if(u==fx)continue;
        if(fx!=-1)son[u*2+1].pb(x*2+1);
        int nm=mxdep[x*2+1]+1;
        for(int uu:v[x]){
            if(uu==u||uu==fx)continue;
            // if(u==8){
            //     cout<<x<<" "<<uu<<" "<<fx<<"\n";
            // }
            // if(u==8)cout<<fx<<"\n";
            son[u*2+1].pb(uu*2);
            nm=max(nm,mxdep[uu*2]+1);
        }
        mxdep[u*2+1]=max(mxdep[u*2+1],nm);
        pre2(u,x);
    }

}
bool cmp2(int x,int y){
    re rk[x]<rk[y];
}
bool cmp(int x,int y){
    rep(i,min(sz(son[x]),sz(son[y]))){
        int a=son[x][i],b=son[y][i];
        if(rk[a]!=rk[b])re rk[a]<rk[b];
    }
    re sz(son[x])>sz(son[y]);
}
int nxt[200010];
void srt(int rt){
    ff=(rt==12);
    pre(rt,-1);
    rep(i,n+1)dot[i].clear();
    rep(i,n)dot[mxdep[i]].pb(i);
    int cnt=n;
    forn(i,1,n+1){
        for(int x:dot[i]){
            sort(all(son[x]),cmp2);
        }
        sort(all(dot[i]),cmp);
        if(!sz(dot[i]))continue;
        rk[dot[i][sz(dot[i])-1]]=cnt;
        int cc=1;
        for(int j=sz(dot[i])-2;j>=0;j--){
            if(cmp(dot[i][j],dot[i][j+1]))
            cnt-=cc,cc=1;
            else cc++;
            rk[dot[i][j]]=cnt;
        }
        cnt-=cc;
    }
    int nd=rk[rt]-1;
    rep(i,n){
        rk[i]-=nd;
    }
    rep(i,n+1)nxt[i]=-1;
    nxt[1]=1;
    rep(i,n)nxt[rk[i]+1]=rk[i]+1;
    rep(i,n)if(nxt[i]!=-1&&nxt[i+1]==-1)
    nxt[i+1]=nxt[i];
    rep(i,n)rk[i]=nxt[rk[i]];
    rep(i,sz(qry[rt])){
        int y=qry[rt][i].fr,ii=qry[rt][i].se;
        // if(ii==23){
        //     int lst=-1;
        //     rep(i,n){
        //         if(rk[i]==632){
        //             cout<<mxdep[i]<<" ";
        //         }
        //     }
        // }
        // cout<<ii<<" "<<y<<" "<<rk[y]<<"\n";
        res[ii]=rk[y];
    }
    // cout<<rt<<"\n";
    // rep(i,n){
    //     cout<<rk[i]<<" ";
    // }
    // cout<<"\n";
}
int nfa[100010][21],dep[100010];
void dfs5(int x,int fx){
    nfa[x][0]=fx;
    for(int u:v[x]){
        if(u!=fx){
            dep[u]=dep[x]+1;
            dfs5(u,x);
        }
    }
}
void pr0(){
    dfs5(0,0);
    rep(i,17){
        rep(j,n)nfa[j][i+1]=nfa[nfa[j][i]][i];
    }
}
int getdis(int x,int y){
    int res=dep[x]+dep[y];
    if(dep[x]<dep[y])swap(x,y);
    int nd=dep[x]-dep[y];
    ford(i,18){
        if(nd&(1<<i))
        x=nfa[x][i];
    }
    ford(i,18){
        if(nfa[x][i]!=nfa[y][i])x=nfa[x][i],y=nfa[y][i];
    }
    if(x!=y)x=nfa[x][0];
    res-=2*dep[x];
    re res+1;
}
int lowbit(int x){
    re x&(-x);
}
int bit[200010];
void add(int x,int v){
    while(x<=2*n)bit[x]+=v,x+=lowbit(x);
}
int qrys(int x){
    int res=0;
    while(x)res+=bit[x],x-=lowbit(x);
    re res;
}
void dfs(int x,int fx){
    rep(i,sz(qry[x])){
        int y=qry[x][i].fr,ii=qry[x][i].se;
        if(y!=x)
        res[ii]=qrys(rk[nid[y]]-1)+2;
        else res[ii]=1;
        // cout<<rk[nid[8]]<<"\n";
        // cout<<rk[nid[3]]<<" "<<rk[nid[11]]<<" "<<rk[nid[2]]<<" "<<rk[nid[3]]<<" "<<rk[nid[1]]<<" "<<rk[nid[8]]<<" "<<rk[nid[20]]<<" "<<rk[nid[9]]<<"\n";
    }
    for(int u:v[x]){
        if(u==fx)continue;
        nid[x]=u*2+1;
        add(rk[nid[u]],-1);
        add(rk[nid[x]],1);
        dfs(u,x);
        add(rk[nid[x]],-1);
        add(rk[nid[u]],1);
    }
    nid[x]=x*2;
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>c>>n;
    rep(i,n-1){
        int a,b;
        cin>>a>>b;
        a--,b--;
        v[a].pb(b);
        v[b].pb(a);
    }
    int q;
    cin>>q;
    if(c==1){
        int rt;
        rep(i,n)if(sz(v[i])>1)rt=i;
        while(q--){
            int s,t,ox,oy,nr;
            cin>>s>>t>>ox>>oy>>nr;s--,t--;
            vi va,vb;
            if(!ox||s==t)va.pb(s);
            else{
                va.pb(s);
                va.pb(t);
                if(s!=rt&&t!=rt)va.pb(rt);
            }
            if(!oy||s==t)vb.pb(t);
            else{
                vb.pb(s);
                vb.pb(t);
                if(s!=rt&&t!=rt)vb.pb(rt);
            }
            int ans=0;
            for(int a:va)for(int b:vb){
                int nrk;
                if(a==b)nrk=1;
                else{
                    if(a==rt)nrk=2;
                    else{
                        if(b==rt)nrk=2;
                        else nrk=3;
                    }
                }
                ans+=(nrk<=nr);
            }
            cout<<ans<<'\n';
        }
        re 0;
    }
    if(c==2){
        pr0();
        while(q--){
            int s,t,ox,oy,nr;
            cin>>s>>t>>ox>>oy>>nr;
            if(!ox&&!oy){
                cout<<(s==t)<<"\n";
            }else{
                if(ox&&oy)
                cout<<getdis(s-1,t-1)<<"\n";
                else
                cout<<1<<"\n";
            }
        }re 0;
    }
    rep(i,q){
        int s,t,ox,oy;
        cin>>s>>t>>ox>>oy>>qr[i];
        // if(i==9945){
        //     cout<<s<<" "<<t<<" "<<qr[i]<<"\n";
        // }
        s--,t--;
        qry[s].pb({t,i});
    }
    if(n<=2000){
        rep(i,n)srt(i);
        rep(i,q){
            // cout<<res[i]<<" "<<qr[i]<<" ";
            cout<<(res[i]<=qr[i])<<"\n";
        }    
        re 0;
    }
    pre1(0,-1);
    pre2(0,-1);
    rep(i,n+1)dot[i].clear();
    rep(i,2*n)if(i!=1)dot[mxdep[i]].pb(i);
    int cnt=n*2;
    forn(i,1,n+1){
        for(int x:dot[i]){
            sort(all(son[x]),cmp2);
        }
        sort(all(dot[i]),cmp);
        if(!sz(dot[i]))continue;
        rk[dot[i][sz(dot[i])-1]]=cnt;
        int cc=1;
        for(int j=sz(dot[i])-2;j>=0;j--){
            if(cmp(dot[i][j],dot[i][j+1]))
            cnt-=cc,cc=1;
            else cc++;
            rk[dot[i][j]]=cnt;
        }
        cnt-=cc;
    }
    int nd=1e9;
    rep(i,n*2)
    if(i!=1)nd=min(nd,rk[i]);
    nd--;
    rep(i,n*2){
        rk[i]-=nd;
    }
    forn(i,1,n)
    add(rk[i*2],1);
    rep(i,n)nid[i]=i*2;
    // cout<<sz(son[15])<<" "<<sz(son[17])<<"\n";
    // rep(i,n*2){
    //     cout<<i<<" "<<rk[i]<<"  ";
    // }
    // cout<<"\n";
    // for(int u:son[16])cout<<u<<" ";
    // for(int u:son[6])cout<<u<<" ";
    dfs(0,-1);
    rep(i,q){
        cout<<(res[i]<=qr[i])<<"\n";
    }
    re 0;
}