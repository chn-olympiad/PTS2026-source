#include<bits/stdc++.h> 

#define mkp std::make_pair

const int N=200005;

struct Arr{
    int n;
    std::vector<int> li[N];
    std::map<int,int> ch[N];
    std::vector<int> ed[N];
    std::vector<int> ord;
    std::vector<int> dif;
    
    void dfs(int u){
        for(int x:ed[u]) ord.push_back(x);
        if(!ed[u].empty()){
            dif.push_back(1);
            for(int i=1;i<ed[u].size();i++){
                dif.push_back(0);
            }
        }
        for(std::pair<int,int> ne:ch[u]) dfs(ne.second);
        return;
    }

    void main(){
        int sm=0;
        for(int i=1;i<=n;i++){
            sm+=li[i].size();
            std::sort(li[i].begin(),li[i].end());
            std::reverse(li[i].begin(),li[i].end());
        }
        for(int i=1;i<=sm+1;i++) ch[i].clear(),ed[i].clear();
        int cnt=1;
        for(int i=1;i<=n;i++){
            int p=1;
            for(int x:li[i]){
                if(!ch[p].count(x)){
                    ++cnt; ch[p][x]=cnt;
                }
                p=ch[p][x];
            }
            ed[p].push_back(i);
        }
        ord.clear();
        dif.clear();
        dfs(1);
        return;
    }
}arrer;

struct Tree{
    int n;
    std::vector<int> g[N];
    int sz[N],tp[N];
    int hs[N],dep[N],fa[N];
    int mxd[N];
    int dl[N],nfd[N],idx;
    void dfs(int u){
        sz[u]=1; mxd[u]=dep[u];
        for(int v:g[u]){
            if(v==fa[u]) continue;
            dep[v]=dep[u]+1;
            fa[v]=u; dfs(v);
            sz[u]+=sz[v];
            if(sz[v]>sz[hs[u]]) hs[u]=v;
            mxd[u]=std::max(mxd[u],mxd[v]);
        }
        return;
    }
    void divi(int u,int utp){
        dl[u]=++idx; nfd[idx]=u;
        tp[u]=utp;
        if(hs[u]){
            divi(hs[u],utp);
            for(int v:g[u]) if(v!=fa[u]&&v!=hs[u]) divi(v,v);
        }
        return;
    }
    int lca(int x,int y){
        while(tp[x]!=tp[y]){
            if(dep[tp[x]]<dep[tp[y]]) std::swap(x,y);
            x=fa[tp[x]];
        }
        return (dep[x]<dep[y])?x:y;
    }
    int dis(int x,int y){
        int r=lca(x,y);
        return dep[x]+dep[y]-2*dep[r];
    }
    void read(){
        std::cin>>n; for(int i=1;i<n;i++){ int u,v;
            std::cin>>u>>v;
            g[u].push_back(v),g[v].push_back(u);
        }
        return;
    }
    void _dfs(int u){
        idx=0;
        dep[u]=1,fa[u]=0;
        for(int i=1;i<=n;i++) hs[i]=0;
        dfs(u);
    }
    void tdiv(int rt){
        for(int i=1;i<=n;i++) hs[i]=0;
        _dfs(rt),divi(rt,rt);
    }
    int getdm(){
        _dfs(1);
        int u=0;
        for(int i=1;i<=n;i++){
            if(dep[i]>dep[u]) u=i;
        }
        int v=0; _dfs(u);
        for(int i=1;i<=n;i++){
            if(dep[i]>dep[v]) v=i;
        }
        if((dep[v]-dep[u])&1) return 0;
        int tmp=v;
        for(int i=1;i<=(dep[v]-dep[u])/2;i++){
            tmp=fa[tmp];
        }
        return tmp;
    }
}T;

struct SubFlower{
    int n,m;
    int cnt[N];
    int main(){
        std::ios::sync_with_stdio(false);
        std::cin.tie(0),std::cout.tie(0);
        
        std::cin>>n; int x,y;
        for(int i=1;i<n;i++){ std::cin>>x>>y;
            cnt[x]++,cnt[y]++;
        }
        int rt=0;
        for(int i=1;i<=n;i++) if(cnt[i]>cnt[rt]) rt=i;
        int m; std::cin>>m;
        for(int i=1;i<=m;i++){
            int s,t,ox,oy,r;
            std::cin>>s>>t>>ox>>oy>>r;
            std::vector<int> X,Y;
            X.push_back(s),Y.push_back(t);
            if(ox==1){
                if(t!=s){
                    if(s!=rt) X.push_back(rt);
                    if(t!=rt) X.push_back(t);
                }
            }
            if(oy==1){
                if(s!=t){
                    if(t!=rt) Y.push_back(rt);
                    if(s!=rt) Y.push_back(s);
                }
            }
            int ans=0;
            for(int u:X) for(int v:Y){
                if(u==rt){
                    ans+=((v!=rt)<=(r-1));
                }else{
                    ans+=(((v!=u)+(v!=rt&&v!=u))<=(r-1));
                }
            }
            std::cout<<ans<<'\n';
        }
        return 0;
    }
}sub_flower;

struct SubReq1{
    int n,m;
    int main(){
        T.read();
        n=T.n; T.tdiv(1);
        std::cin>>m;
        while(m--){
            int s,t,ox,oy,r;
            std::cin>>s>>t>>ox>>oy>>r;
            if(ox&&oy) std::cout<<T.dis(s,t)+1<<'\n';
            else if(ox||oy) std::cout<<1<<'\n';
            else std::cout<<(int)(s==t)<<'\n';
        }
        return 0;
    }
}sub_r_eq_1;

struct OneRootArr{
    std::vector<int> vec[N];
    int rk[N],rc;

    void arr(int rt){
        T._dfs(rt);
        for(int i=1;i<=T.n;i++){
            vec[i].clear();
        }
        for(int i=1;i<=T.n;i++){
            vec[T.mxd[i]-T.dep[i]+1].push_back(i);
        }
        rc=0;
        for(int i=1;i<=T.n;i++){
            if(vec[i].empty()) break;
            for(int j=0;j<vec[i].size();j++){
                arrer.li[j+1].clear();
                int u=vec[i][j];
                for(int v:T.g[u]){
                    if(v==T.fa[u]){
                        continue;
                    }
                    arrer.li[j+1].push_back(rk[v]);
                }
            }
            arrer.n=vec[i].size();
            arrer.main();
            for(int j=0;j<vec[i].size();j++){
                rc+=arrer.dif[j];
                rk[vec[i][arrer.ord[j]-1]]=rc;
            }
        }
        return;
    }
}rtarrer;

struct SubNMSmall{
    int n,m;
    int main(){
        T.read();
        n=T.n;
        std::cin>>m;
        for(int i=1;i<=m;i++){
            int s,t,ox,oy,r;
            std::cin>>s>>t>>ox>>oy>>r;
            rtarrer.arr(s);
            int cnt=1;
            for(int j=1;j<=n;j++){
                cnt+=rtarrer.rk[j]>rtarrer.rk[t];
            }
            if(cnt<=r) std::cout<<1<<'\n';
            else std::cout<<0<<'\n';
        }
        return 0;
    }
}sub_n_m_small;

struct SubReq2{
    int n,m;
    int dm;
    int main(){
        T.read();
        n=T.n;
        dm=T.getdm();
        int mxrk=0;
        if(dm){
            rtarrer.arr(dm);
            for(int i=1;i<=n;i++){
                if(i==dm) continue;
                mxrk=std::max(mxrk,rtarrer.rk[i]);
            }
        }
        std::cin>>m;
        for(int i=1;i<=m;i++){
            int s,t,ox,oy,r;
            std::cin>>s>>t>>ox>>oy>>r;
            if(s==t){
                std::cout<<1<<'\n';
            }else if(s==dm){
                std::cout<<(int)(rtarrer.rk[t]==mxrk)<<'\n';
            }else{
                std::cout<<(int)(t==T.fa[s])<<'\n';
            }
        }
        return 0;
    }
}sub_r_eq_2;

namespace sgt{
#define ls(x) t[x].ch[0]
#define rs(x) t[x].ch[1]
    const long long mod=1234567891011121343;
    const long long bas=188978078878978874;
    struct Dat{
        long long val;
        long long lb;
        Dat(){
            val=0; lb=1;
        }
        Dat(int x){
            val=x; lb=bas;
        }
        friend Dat operator+(Dat u,Dat v){
            Dat r;
            r.val=((__int128)u.val*v.lb+v.val)%mod;
            r.lb=((__int128)u.lb*v.lb)%mod;
            return r;
        }
    };
    struct Node{
        Dat d;
        int ch[2];
    }; Node t[32000005]; int tc;
    int nnode(int x){
        ++tc; t[tc]=t[x];
        return tc;
    }
    int change(int id,int l,int r,int p,int v){
        id=nnode(id);
        if(l==r){
            t[id].d=Dat(v);
            return id;
        }
        int mid=(l+r)>>1;
        if(p<=mid) ls(id)=change(ls(id),l,mid,p,v);
        else rs(id)=change(rs(id),mid+1,r,p,v);
        t[id].d=t[ls(id)].d+t[rs(id)].d;
        return id;
    }
    bool cmp(int x,int y,int l,int r){ // x<y
        if(l==r) return t[x].d.val<t[y].d.val;
        int mid=(l+r)>>1;
        if(t[ls(x)].d.val==t[ls(y)].d.val){
            return cmp(rs(x),rs(y),mid+1,r);
        }else{
            return cmp(ls(x),ls(y),l,mid);
        }
    }
#undef ls
#undef rs
}

struct calc_dep{
    int n;
    std::multiset<int> ms[N];
    std::vector<std::pair<std::pair<int,int>,int> > vec;
    std::map<std::pair<int,int>,int> mp;
    void add(int r,int x){
        ms[r].insert((*ms[x].rbegin())+1);
        return;
    }
    void del(int r,int x){
        ms[r].erase(ms[r].lower_bound((*ms[x].rbegin())+1));
        return;
    }
    void dfs(int u,int fa){
        for(int v:T.g[u]){
            if(v==fa) continue;
            dfs(v,u);
            add(u,v);
        }
    }
    void claim(int u,int fa){
        vec.push_back(mkp(mkp(u,fa),*ms[u].rbegin()));
        mp[mkp(u,fa)]=*ms[u].rbegin();
        return;
    }
    void sol(int u,int fa){
        claim(u,u);
        for(int v:T.g[u]){
            if(v==fa) continue;
            claim(v,u);
            del(u,v),add(v,u);
            claim(u,v);
            sol(v,u);
            del(v,u),add(u,v);
        }
        return;
    }
    void main(){
        n=T.n;
        for(int i=1;i<=n;i++){
            ms[i].clear();
            ms[i].insert(1);
        }
        dfs(1,0),sol(1,0);
        return;
    }
}cdep;

using ll=long long;

namespace allarr{
    int n;
    std::vector<std::pair<int,int> > vec[N];
    std::unordered_map<ll,int> rk;
    std::vector<std::pair<int,std::pair<int,int> > > all;
    std::vector<int> li;
    std::vector<int> fr[N];
    int hav[N];
    std::set<int> nm;
    int rc;
    bool cmp(std::pair<int,std::pair<int,int>> x,std::pair<int,std::pair<int,int>> y){
        return sgt::cmp(x.first,y.first,0,n);
    }
    void main(){
        n=T.n;
        cdep.main();
        for(std::pair<std::pair<int,int>,int> u:cdep.vec){
            vec[u.second].push_back(u.first);
        }
        for(int i=1;i<=n;i++){
            if(vec[i].empty()) break;
            li.clear();
            for(std::pair<int,int> u:vec[i]){
                li.push_back(u.first);
            }
            std::sort(li.begin(),li.end());
            li.erase(std::unique(li.begin(),li.end()),li.end());
            for(int x:li) fr[x].clear(),hav[x]=0;
            for(std::pair<int,int> u:vec[i]){
                fr[u.first].push_back(u.second);
            }
            all.clear();
            for(int x:li){
                hav[x]=0;
                for(int y:fr[x]){
                    if(y==x) hav[x]=1;
                }
                if(hav[x]){
                    int rt=0;
                    std::vector<int> tmp;
                    for(int v:T.g[x]){
                        tmp.push_back(rk[(ll)v*n+x]);
                    }
                    std::sort(tmp.begin(),tmp.end());
                    std::reverse(tmp.begin(),tmp.end());
                    for(int j=0;j<tmp.size();j++){
                        rt=sgt::change(rt,0,n,j,tmp[j]);
                    }
                    all.push_back(mkp(rt,mkp(x,x)));
                }
                nm.clear();
                for(int y:fr[x]){
                    if(y!=x) nm.insert(y);
                }

                std::vector<std::pair<int,int> > tmp;
                for(int v:T.g[x]){
                    tmp.push_back(mkp(rk[(ll)v*n+x],v));
                }
                std::sort(tmp.begin(),tmp.end());
                std::reverse(tmp.begin(),tmp.end());
                int rt=0;
                for(int j=1;j<tmp.size();j++){
                    rt=sgt::change(rt,0,n,j-1,tmp[j].first);
                }
                for(int j=0;j<tmp.size();j++){
                    if(nm.count(tmp[j].second))
                        all.push_back(mkp(rt,mkp(x,tmp[j].second)));
                    if(j+1<tmp.size())
                        rt=sgt::change(rt,0,n,j,tmp[j].first);
                }
            }
            std::stable_sort(all.begin(),all.end(),cmp);
            ++rc;
            for(int i=0;i<all.size();i++){
                if(i){
                    if(cmp(all[i-1],all[i])){
                        ++rc;
                    }
                }
                rk[(ll)all[i].second.first*n+all[i].second.second]=rc;
            }
        }
        return;
    }
}

struct BI{
    static const int U=300000;
    int s[U+5];
    int lowbit(int x){
        return x&(-x);
    }
    void clear(){
        memset(s,0,sizeof(s));
        return;
    }
    void add(int p,int v){
        while(p<=U) s[p]+=v,p+=lowbit(p);
        return;
    }
    int qry(int p){
        int r=0;
        while(p) r+=s[p],p-=lowbit(p);
        return r;
    }
}bi;
struct Solver{
    std::vector<std::pair<int,int> > ask;
    std::vector<int> ans;
    std::vector<std::pair<int,int> > qu[N];
    int n;
    int ign[N];
    int up[N];
    
    void change(int u,int v){
        bi.add(allarr::rk[(ll)u*n+u],-1);
        bi.add(allarr::rk[(ll)v*n+u],-1);
        bi.add(allarr::rk[(ll)u*n+v],1); up[u]=v;
        bi.add(allarr::rk[(ll)v*n+v],1); up[v]=v;
    }
    void dfs(int u,int fa){
        up[u]=fa;
        bi.add(allarr::rk[(ll)u*n+fa],1);
        for(int v:T.g[u]){
            if(v==fa) continue;
            dfs(v,u);
        }
        return;
    }
    void sv(int u,int fa){
        for(std::pair<int,int> nq:qu[u]){
            ans[nq.second]=T.n-bi.qry(allarr::rk[(ll)nq.first*n+up[nq.first]]);
        }
        for(int v:T.g[u]){
            if(v==fa) continue;
            change(u,v);
            sv(v,u);
            change(v,u);
        }
        return;
    }
    void main(){
        n=T.n;
        for(int i=1;i<=T.n;i++) qu[i].clear();
        for(int i=0;i<ask.size();i++){
            if(ign[i]) continue;
            qu[ask[i].first].push_back(mkp(ask[i].second,i));
        }
        ans.resize(ask.size());
        bi.clear();
        dfs(1,1);
        sv(1,0);
        return;
    }
}solver;

namespace sub_n_m_big_0{
    int n,m;
    int vq[N];
    int main(){
        T.read();
        n=T.n;
        allarr::main();
        std::cin>>m;
        for(int i=0;i<m;i++){ int s,t,ox,oy;
            std::cin>>s>>t>>ox>>oy; std::cin>>vq[i];
            solver.ask.push_back(std::make_pair(s,t));
        }
        memset(solver.ign,0,sizeof(solver.ign));
        solver.main();
        for(int i=0;i<m;i++){
            std::cout<<(int)(solver.ans[i]+1<=vq[i])<<'\n';
        }
        return 0;
    }
}

namespace sub_n_m_big_01{
    int n,m;
    int qr[N];
    int qu[N],qv[N],qk[N];
    int main(){
        T.read();
        T.tdiv(1);
        allarr::main();
        std::cin>>m;
        for(int i=0;i<m;i++){ int x,y; 
            std::cin>>qr[i]>>qv[i]>>x>>y>>qk[i]; --qk[i];
            qu[i]=qr[i];
        }
        memset(solver.ign,0,sizeof(solver.ign));
        while(true){
            int cnt=0; for(int i=0;i<m;i++) cnt+=qu[i]!=qv[i];
            if(!cnt) break;
            solver.ask.clear();
            for(int i=0;i<m;i++){
                if(qu[i]==qv[i]){
                    solver.ask.push_back(std::make_pair(qr[i],qu[i]));
                    solver.ign[i]=1;
                }else if(T.tp[qu[i]]!=T.tp[qv[i]]){
                    if(T.dep[T.tp[qu[i]]]>T.dep[T.tp[qv[i]]]){
                        solver.ask.push_back(std::make_pair(qr[i],T.fa[T.tp[qu[i]]]));
                    }else{
                        solver.ask.push_back(std::make_pair(qr[i],T.tp[qv[i]]));
                    }
                }else{
                    if(T.dep[qu[i]]<T.dep[qv[i]]){
                        int mid=(T.dl[qu[i]]+T.dl[qv[i]]+1)>>1;
                        solver.ask.push_back(std::make_pair(qr[i],T.nfd[mid]));
                    }else{
                        int mid=(T.dl[qu[i]]+T.dl[qv[i]])>>1;
                        solver.ask.push_back(std::make_pair(qr[i],T.nfd[mid]));
                    }
                }
            }
            solver.main();
            for(int i=0;i<m;i++){
                if(qu[i]==qv[i]){
                    continue;
                }else if(T.tp[qu[i]]!=T.tp[qv[i]]){
                    if(T.dep[T.tp[qu[i]]]>T.dep[T.tp[qv[i]]]){
                        if(solver.ans[i]<=qk[i])
                            qu[i]=T.fa[T.tp[qu[i]]];
                        else
                            qv[i]=T.tp[qu[i]];
                    }else{
                        if(solver.ans[i]<=qk[i])
                            qu[i]=T.tp[qv[i]];
                        else
                            qv[i]=T.fa[T.tp[qv[i]]];
                    }
                }else{
                    if(T.dep[qu[i]]<T.dep[qv[i]]){
                        int mid=(T.dl[qu[i]]+T.dl[qv[i]]+1)>>1;
                        if(solver.ans[i]<=qk[i])
                            qu[i]=T.nfd[mid];
                        else
                            qv[i]=T.nfd[mid-1];
                    }else{
                        int mid=(T.dl[qu[i]]+T.dl[qv[i]])>>1;
                        if(solver.ans[i]<=qk[i])
                            qu[i]=T.nfd[mid];
                        else
                            qv[i]=T.nfd[mid+1];
                    }
                }
            }
        }
        for(int i=0;i<m;i++) std::cout<<T.dis(qr[i],qu[i])+1<<'\n';
        return 0;
    }
}

int c;
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);

    std::ios::sync_with_stdio(false);
    std::cin.tie(0),std::cout.tie(0);

    std::cin>>c;
    if(c==1) return sub_flower.main();
    else if(c==2) return sub_r_eq_1.main();
    else if(c>=3&&c<=4) return sub_r_eq_2.main();
    else if(c>=5&&c<=8) return sub_n_m_small.main();
    else if(c>=9&&c<=11) return sub_n_m_big_0::main();
    else if(c>=12&&c<=14) return sub_n_m_big_01::main();
    return 0;
}
