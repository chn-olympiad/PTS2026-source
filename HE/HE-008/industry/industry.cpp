#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int cid;
int n,m;
vector<int> e[N];
class SOL1{
public:
    int rt;
    int grk(int x,int y){
        if(x==y)return 1;
        if(x==rt)return 2;
        if(y==rt)return 2;
        return 3;
    }
    void sol(){
        rt=0;
        for(int i=1;i<=n;++i){
            if(e[i].size()==n-1){
                rt=i;
                break;
            }
        }
        while(m--){
            int s,t,opx,opy,rk;
            cin>>s>>t>>opx>>opy>>rk;
            vector<int> S,T;
            if(s==t)opx=opy=0;
            if(opx){
                S.push_back(s);S.push_back(t);
                if(s!=rt&&t!=rt)S.push_back(rt);
            }
            else S.push_back(s);
            if(opy){
                T.push_back(s);T.push_back(t);
                if(s!=rt&&t!=rt)T.push_back(rt);
            }
            else T.push_back(t);
            int cn=0;
            for(int ns:S){
                for(int nt:T){
                    cn+=grk(ns,nt)<=rk;
                }
            }
            cout<<cn<<'\n';
        }
    }
}sol1;
class SOL2{
public:
    int d[N];
    int fa[N];
    void dfs(int no,int ff){
        fa[no]=ff;
        d[no]=d[ff]+1;
        for(int to:e[no]){
            if(to==ff)continue;
            dfs(to,no);
        }
    }
    void sol(){
        dfs(1,0);
        while(m--){
            int s,t,opx,opy,rk;
            cin>>s>>t>>opx>>opy>>rk;
            if(s==t){
                cout<<"1\n";
                continue;
            }
            if(!opx&&!opy){
                cout<<"0\n";
                continue;
            }
            if(!opx||!opy){
                cout<<"1\n";
                continue;
            }
            int len=0;
            while(s!=t){
                ++len;
                if(d[s]>d[t])s=fa[s];
                else t=fa[t];
            }
            cout<<len+1<<'\n';
        }
    }
}sol2;
mt19937 mt(time(0));
int cmp(int x,int y);
vector<int> son[N];
class Treap{
public:
    struct node{
        int key;
        int fa;
        int cn;
        int si;
        int s[2];
    }t[N];
    int rt;
    set<int> st[N];
    int id[N];
    vector<int> lj;
    void init(){
        rt=0;
        lj.resize(n);
        iota(lj.begin(),lj.end(),1);
    }
    void pushup(int x){t[x].si=t[t[x].s[0]].si+t[t[x].s[1]].si+t[x].cn;}
    void split_by_val(int k,int x,int& idx,int& idy){
        if(!k){
            idx=idy=0;
            return;
        }
        if(cmp(x,*st[k].begin())){
            idy=k;t[k].fa=0;
            split_by_val(t[k].s[0],x,idx,t[idy].s[0]);
            t[t[idy].s[0]].fa=idy;
            pushup(idy);
        }
        else{
            idx=k;t[k].fa=0;
            split_by_val(t[k].s[1],x,t[idx].s[1],idy);
            t[t[idx].s[1]].fa=idx;
            pushup(idx);
        }
    }
    int merge(int x,int y){
        if(!x||!y)return x|y;
        if(t[x].key>t[y].key){
            t[x].s[1]=merge(t[x].s[1],y);
            t[t[x].s[1]].fa=x;
            pushup(x);
            return x;
        }
        t[y].s[0]=merge(x,t[y].s[0]);
        t[t[y].s[0]].fa=y;
        pushup(y);
        return y;
    }
    int nw_node(){
        int no=lj.back();lj.pop_back();
        st[no].clear();
        t[no].fa=t[no].cn=t[no].si=t[no].s[0]=t[no].s[1]=0;
        t[no].key=mt();
        return no;
    }
    void push_front(int x){
        id[x]=nw_node();
        int nd=id[x];
        st[nd].insert(x);
        t[nd].si=t[nd].cn=1;
        rt=merge(nd,rt);
    }
    bool fd(int k,int x){
        if(!k)return 0;
        int op=cmp(x,*st[k].begin());
        if(op==2){
            t[k].cn++;t[k].si++;
            id[x]=k;
            st[k].insert(x);
            return 1;
        }
        bool fl=0;
        if(op)fl=fd(t[k].s[0],x);
        else fl=fd(t[k].s[1],x);
        if(fl)t[k].si++;
        return fl;
    }
    void ins(int x){
        if(fd(rt,x))return;
        int rtx,rty;
        split_by_val(rt,x,rtx,rty);
        int ls=nw_node();
        id[x]=ls;t[ls].si=t[ls].cn=1;
        st[ls].insert(x);
        rt=merge(rtx,merge(ls,rty));
    }
    void era(int x){
        if(t[id[x]].cn>1){
            t[id[x]].cn--;
            st[id[x]].erase(x);
            int no=id[x];
            while(no){
                t[no].si--;
                no=t[no].fa;
            }
            return;
        }
        int no=id[x];lj.push_back(no);
        int nf=t[no].fa;
        t[t[no].s[0]].fa=t[t[no].s[1]].fa=0;
        int ns=merge(t[no].s[0],t[no].s[1]);
        if(!nf){
            rt=ns;
            return;
        }
        t[ns].fa=nf;
        t[nf].s[t[nf].s[1]==no]=ns;
        while(nf){
            pushup(nf);
            nf=t[nf].fa;
        }
    }
    int query_rk(int x){
        int s=t[t[x].s[0]].si;
        while(x){
            int y=t[x].fa;
            if(t[y].s[0]==x)x=y;
            else{
                s+=t[t[y].s[0]].si+t[y].cn;
                x=y;
            }
        }
        return s+1;
    }
    int query_nd_rk(int x){
        return query_rk(id[x]);
    }
    int cmp_nd(int x,int y){
        if(id[x]==id[y])return 2;
        return query_rk(id[x])<query_rk(id[y]);
    }
    void dfs(int k){
        if(!k)return;
        dfs(t[k].s[0]);
        cout<<*st[k].begin()<<' ';
        dfs(t[k].s[1]);
    }
    void ch(){dfs(rt);cout<<'\n';}
}treap;
int cmp(int x,int y){
    const int mi=min(son[x].size(),son[y].size());
    for(int i=0;i<mi;++i){
        int idx=son[x][i],idy=son[y][i];
        int op=treap.cmp_nd(idx,idy);
        if(op==2)continue;
        return op;
    }
    if(son[x].size()==son[y].size())return 2;
    return son[x].size()>son[y].size();
}
void cg_son(int x){
    vector<pair<int,int>> ve;
    for(int to:son[x]){
        ve.emplace_back(treap.query_nd_rk(to),to);
    }
    sort(ve.begin(),ve.end());
    for(int i=0;i<ve.size();++i){
        son[x][i]=ve[i].second;
    }
}
void trans(int x,int y){
    treap.era(x);treap.era(y);
    {
        vector<int> ns;
        for(int no:son[x]){
            if(no==y)continue;
            ns.push_back(no);
        }
        swap(ns,son[x]);
    }
    son[y].push_back(x);
    treap.ins(x);
    cg_son(y);
    treap.push_front(y);
}
int ans[N];
struct ques{
    int t,rk;
    int id;
    ques(int t,int rk,int id):t(t),rk(rk),id(id){}
};
vector<ques> qus[N];
void dfs_init(int no,int fa){
    son[no].clear();
    for(int to:e[no]){
        if(to==fa)continue;
        dfs_init(to,no);
        son[no].push_back(to);
    }
    cg_son(no);
    treap.ins(no);
}
void dfs(int no,int fa){
    for(auto [t,rk,id]:qus[no]){
        int nrk=treap.query_nd_rk(t);
        ans[id]=(treap.query_nd_rk(t)<=rk);
    }
    for(int to:e[no]){
        if(to==fa)continue;
        trans(no,to);
        dfs(to,no);
        trans(to,no);
    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin>>cid;
    cin>>n;
    for(int i=1;i<n;++i){
        int u,v;
        cin>>u>>v;
        e[u].push_back(v);
        e[v].push_back(u);
    }
    cin>>m;
    if(cid==1){
        sol1.sol();
        return 0;
    }
    if(cid==2){
        sol2.sol();
        return 0;
    }
    for(int i=1;i<=m;++i){
        int s,t,opx,opy,rk;
        cin>>s>>t>>opx>>opy>>rk;
        qus[s].emplace_back(t,rk,i);
    }
    treap.init();
    dfs_init(1,0);
    dfs(1,0);
    for(int i=1;i<=m;++i){
        cout<<ans[i]<<'\n';
    }
    return 0;
}
/*
g++ -o industry industry.cpp -O2 -std=gnu++14 && time ./industry
*/