#include<bits/stdc++.h>
#define int long long
using namespace std;
bool Mbe;
const int N=2e5+10;
int c;

//Border of Life

struct node{
    int to,nxt;
}edge[N*2]; int head[N],cnt;

void add(int u,int v){
    edge[++cnt].to=v;
    edge[cnt].nxt=head[u];
    head[u]=cnt;
}
void adde(int u,int v){
    add(u,v); add(v,u);
}

struct ds{
    string s;
    friend bool operator <(ds a,ds b){
        return a.s>b.s;
    }
}a[N];
vector<ds>st;

struct query{
    int s,t,x,y,r;
    int ans;
}q[N];

vector<int>op[N];

bool cmp(ds a,ds b){
    return a<b;
}

int dfn[N],res,siz[N],dep[N],f[N];
int top[N],son[N];
void dfs1(int u,int fa){
    dfn[u]=++res; siz[u]=1;
    f[u]=fa;
    vector<ds>tmp;
    for(int i=head[u];i;i=edge[i].nxt){
        int v=edge[i].to; if(v==fa) continue;
        dep[v]=dep[u]+1; dfs1(v,u);
        siz[u]+=siz[v]; tmp.push_back(a[v]);
        if(siz[v]>siz[son[u]]) son[u]=v;
    }

    sort(tmp.begin(),tmp.end(),cmp);
    for(auto i:tmp){
        for(auto j:i.s){
            a[u].s.push_back(j+1);
        }
    }
    if(siz[u]==1) a[u].s.push_back(0);
    //cout<<u<<" "; for(auto i:a[u].s) cout<<(int)(i); cout<<"\n";
}

void dfs2(int u,int fa){

    /*cout<<"change to "<<u<<"\n";
    for(auto j:st){
        for(auto _:j.s) cout<<(int)(_); cout<<"\n";
    }*/


    for(auto i:op[u]){

        int rnk=(lower_bound(st.begin(),st.end(),a[q[i].t])-st.begin()+1);

        if(rnk<=q[i].r) q[i].ans=1; else q[i].ans=0;
    }

    for(int i=head[u];i;i=edge[i].nxt){

        int v=edge[i].to; if(v==fa) continue;
        vector<ds>tmp;

        ds tu=a[u];
        ds tv=a[v];

        for(int j=head[u];j;j=edge[j].nxt){
            int w=edge[j].to; if(w==v) continue;
            tmp.push_back(a[w]);
        }
        a[u].s.clear();
        sort(tmp.begin(),tmp.end(),cmp);
        for(auto j:tmp){
            for(auto k:j.s){
                a[u].s.push_back(k+1);
            }
        }
        if(a[u].s.length()==0) a[u].s.push_back(0);

        tmp.clear();

        for(int j=head[v];j;j=edge[j].nxt){
            int w=edge[j].to; tmp.push_back(a[w]);
        }
        a[v].s.clear();
        sort(tmp.begin(),tmp.end(),cmp);
        for(auto j:tmp){
            for(auto k:j.s){
                a[v].s.push_back(k+1);
            }
        }



        st.erase(lower_bound(st.begin(),st.end(),tu));
        st.erase(lower_bound(st.begin(),st.end(),tv));

        st.insert(lower_bound(st.begin(),st.end(),a[u]),a[u]);
        st.insert(lower_bound(st.begin(),st.end(),a[v]),a[v]);

        dfs2(v,u);

        /*cout<<"Back, Hello?\n";
        for(auto _:a[u].s) cout<<(int)(_)<<" "; cout<<"\n";
        for(auto _:a[v].s) cout<<(int)(_)<<" "; cout<<"\n";
        for(auto _:tu.s) cout<<(int)(_)<<" "; cout<<"\n";
        for(auto _:tv.s) cout<<(int)(_)<<" "; cout<<"\n";*/

        st.erase(lower_bound(st.begin(),st.end(),a[u]));
        st.erase(lower_bound(st.begin(),st.end(),a[v]));

        st.insert(lower_bound(st.begin(),st.end(),tu),tu);
        st.insert(lower_bound(st.begin(),st.end(),tv),tv);

        a[u]=tu; a[v]=tv;

        /*cout<<"back to "<<u<<"\n";
        for(auto j:st){
            for(auto _:j.s) cout<<(int)(_); cout<<"\n";
        }*/
    }
}

void fake_main(){
    int n; cin>>n;
    for(int i=1;i<n;i++){
        int u,v; cin>>u>>v;
        adde(u,v);
    }
    dfs1(1,0);
    for(int i=1;i<=n;i++){
        st.push_back(a[i]);
        //cout<<i<<" "<<a[i].s<<"\n";
    }

    sort(st.begin(),st.end());

    int m; cin>>m;
    for(int i=1;i<=m;i++){
        cin>>q[i].s>>q[i].t>>q[i].x>>q[i].y>>q[i].r;
        op[q[i].s].push_back(i);

        //if(i==454) cerr<<q[i].s<<" "<<q[i].t<<" "<<q[i].x<<" "<<q[i].y<<" "<<q[i].r<<"\n";
    }

    dfs2(1,0);

    /*
    vector<int>s;
    for(int i=1;i<=10;i++){
        s.push_back(i);
        s.push_back(i);
    }

    cout<<(lower_bound(s.begin(),s.end(),3)-s.begin()+1)<<"\n";

    s.erase(lower_bound(s.begin(),s.end(),2));

    cout<<(lower_bound(s.begin(),s.end(),3)-s.begin()+1)<<"\n";
    cout<<(lower_bound(s.begin(),s.end(),7)-s.begin()+1)<<"\n";

    s.insert(lower_bound(s.begin(),s.end(),6),6);
    cout<<(lower_bound(s.begin(),s.end(),7)-s.begin()+1)<<"\n";

    for(auto i:s) cout<<i<<" "; cout<<"\n";
    */


    for(int i=1;i<=m;i++) cout<<q[i].ans<<"\n";
}

//454 ans:0 my:1
//747 1228 0 0 588

//y0, you had made a fatal mistake.
//you could not compare the same(in old problem) products.
//but in the newest problem, they can.

//see you next phantasm.

int deg[N];
int rt=1;

int youmu(int Sl,int Sr,int Tl,int Tr,int r){
    //Till when?

    //cout<<"youmu "<<Sl<<" "<<Sr<<" "<<Tl<<" "<<Tr<<" "<<r<<"\n";

    vector<int>s,t;
    if(Sl==Sr) s.push_back(Sl);
    else if(Sl==rt||Sr==rt){
        s.push_back(Sl);
        s.push_back(Sr);
    }else{
        s.push_back(Sl);
        s.push_back(Sr);
        s.push_back(rt);
    }

    if(Tl==Tr) t.push_back(Tl);
    else if(Tl==rt||Tr==rt){
        t.push_back(Tl);
        t.push_back(Tr);
    }else{
        t.push_back(Tl);
        t.push_back(Tr);
        t.push_back(rt);
    }

    int ans=0;
    for(auto i:s){
        for(auto j:t){
            int rnk=1e9;
            if(i==j) rnk=1;
            else if(i==rt||j==rt) rnk=2;
            else rnk=3;

            //cout<<i<<" "<<j<<" "<<rnk<<"\n";

            if(rnk<=r) ans++;
        }
    }
    return ans;
}

void A(){
    int n; cin>>n;
    for(int i=1;i<n;i++){
        int u,v; cin>>u>>v;
        adde(u,v); deg[u]++; deg[v]++;
        if(deg[u]!=1) rt=u;
        if(deg[v]!=1) rt=v;
    }

    int m; cin>>m;
    for(int i=1;i<=m;i++){
        int s,t,x,y,r; cin>>s>>t>>x>>y>>r;
        if(x==0&&y==0){
            cout<<youmu(s,s,t,t,r)<<"\n";
        }else if(x==0&&y==1) cout<<youmu(s,s,s,t,r)<<"\n";
        else if(x==1&&y==0) cout<<youmu(s,t,t,t,r)<<"\n";
        else if(x==1&&y==1) cout<<youmu(s,t,s,t,r)<<"\n";
    }
}

void dfsreisen(int u,int tp){
    top[u]=tp; if(!son[u]) return;
    dfsreisen(son[u],tp);
    for(int i=head[u];i;i=edge[i].nxt){
        int v=edge[i].to; if(v==f[u]||v==son[u]) continue;
        dfsreisen(v,v);
    }
}

int LCA(int u,int v){
    while(top[u]!=top[v]){
        if(dep[u]<dep[v]) swap(u,v);
        u=f[top[u]];
    }

    if(dep[u]>dep[v]) swap(u,v);
    return u;
}

void Reisen(){
    int n; cin>>n;
    for(int i=1;i<n;i++){
        int u,v; cin>>u>>v;
        adde(u,v);
    }

    dfs1(1,0); dfsreisen(1,1);
    int m; cin>>m;
    for(int i=1;i<=m;i++){
        int s,t,x,y,r; cin>>s>>t>>x>>y>>r;
        cout<<LCA(s,t)<<"\n";
        int dis=dep[s]+dep[t]-dep[LCA(s,t)]+1;
        if(x==1&&y==1) cout<<dis<<"\n";
        else if(x==1&&y==0) cout<<"1\n";
        else if(x==0&&y==1) cout<<"1\n";
        else if(s==t) cout<<"1\n";
        else cout<<"0\n";
    }
}

bool Med;
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(false);
    int t; cin>>c; t=1;
    cerr<<(&Med-&Mbe)/1048576.0<<" MB\n";
    if(c==1){
        A();
    }else if(c==2){
        Reisen();
    }
    else while(t--) fake_main();
    cerr<<clock()*1.0/CLOCKS_PER_SEC*1000.0<<" ms\n";
}
