#include<bits/stdc++.h>
using namespace std;
inline int read(){
    int w=0;char ch=getchar();
    while(!isdigit(ch)) ch=getchar();
    while(isdigit(ch)) w=w*10+ch-'0',ch=getchar();
    return w;
}
const int N=100005;
int n;
vector<int> tr[N];
map<int,int> mp[N];
namespace solve1{
    int rt,ans;
    int getval(int x,int y){
        if(x==y) return 1;
        if(x==rt) return 2;
        if(y==rt) return 2;
        return 3;
    }
    void getx(int x,int ut,int et,int sr){
        while(ut!=et){
            if(ut!=rt){
                ans+=(getval(x,ut)<=sr);
                ut=rt;
            }
            if(et!=rt){
                ans+=(getval(x,et)<=sr);
                et=rt;
            }
        }
        ans+=(getval(x,ut)<=sr);
    }
    void solve(){
        for(int i=1;i<=n;i++) if(tr[i].size()==n-1) rt=i;
        int q=read();
        while(q--){
            int s=read(),t=read(),ox=read(),oy=read(),sr=read();
            int us=s,es,ut=t,et;
            ans=0;
            if(ox) es=t;
            else es=s;
            if(oy) et=s;
            else et=t;
            while(us!=es){
                if(us!=rt){
                    getx(us,ut,et,sr);
                    us=rt;
                }
                if(es!=rt){
                    getx(es,ut,et,sr);
                    es=rt;
                }
            }
            getx(us,ut,et,sr);
            printf("%d\n",ans);
        }
    }
}
namespace solve2{
    int fa[N],dep[N];
    void dfs1(int x,int pa){
        fa[x]=pa;
        dep[x]=dep[pa]+1;
        for(int y:tr[x]){
            if(y==pa) continue;
            dfs1(y,x);
        }
    }
    int ton[N];
    void addval(int u,int v,int val){
        assert(u&&v);
        while(u!=v){
        assert(u&&v);
            if(dep[u]<dep[v]) swap(u,v);
            ton[u]+=val;
            u=fa[u];
        }
        ton[u]+=val;
    }
    int sumval(int u,int v){
        assert(u&&v);
        int sum=0;
        while(u!=v){
        assert(u&&v);
            if(dep[u]<dep[v]) swap(u,v);
            sum+=ton[u];
            u=fa[u];
        }
        sum+=ton[u];
        return sum;
    }
    void solve(){
        dfs1(1,0);
        int q=read();
        while(q--){
            int s=read(),t=read(),ox=read(),oy=read(),sr=read();
            int us=s,es,ut=t,et;
            if(ox) es=t;
            else es=s;
            if(oy) et=s;
            else et=t;
            addval(us,es,1);
            printf("%d\n",sumval(ut,et));
            addval(us,es,-1);
        }
    }
}
namespace solve3{
    vector<pair<int,int> > sv[N];
    vector<int> mxlen[N],pos[N];
    vector<vector<pair<int,int> > > st[N];
    pair<int,int> rk[N*2];
    int lst[N*2];//find lst which diff for i
    void dfs(int x,int fa){
        for(int i=0;i<tr[x].size();i++) mxlen[x].push_back(0),pos[x].push_back(0);
        int faid=mp[x][fa];
        for(int y:tr[x]){
            if(y==fa) continue;
            dfs(y,x);
            mxlen[x][faid]=max(mxlen[x][faid],mxlen[y][mp[y][x]]+1);
        }
    }
    void dfs1(int x,int fa,int frm){
        int mx0=frm,mx1=0;
        for(int y:tr[x]){
            if(y==fa) continue;
            int val=mxlen[y][mp[y][x]]+1;
            if(val>mx0) mx1=mx0,mx0=val;
            else if(val>mx1) mx1=val;
        }
        // printf("DFS1 %d %d %d\n",x,mx0,mx1);
        for(int i=0;i<tr[x].size();i++){
            int y=tr[x][i];
            if(y==fa) continue;
            int val=mxlen[y][mp[y][x]]+1;
            if(val==mx0) mxlen[x][i]=mx1;
            else mxlen[x][i]=mx0;
            dfs1(y,x,mxlen[x][i]+1);
        }
    }
    bool cmprk(pair<int,int> v1,pair<int,int> v2){
        return pos[v1.first][v1.second]<pos[v2.first][v2.second];
    }
    vector<pair<int,int> > buildst(pair<int,int> v1){
        vector<pair<int,int> > p1;
        for(int y:tr[v1.first]){
            if(y!=tr[v1.first][v1.second]) p1.push_back({y,mp[y][v1.first]});
        }
        sort(p1.begin(),p1.end(),cmprk);
        return p1;
    }
    bool cmp(pair<int,int> v1,pair<int,int> v2){
        vector<pair<int,int> > p1=st[v1.first][v1.second],p2=st[v2.first][v2.second];
        for(int i=0;i<p1.size()&&i<p2.size();i++){
            int p1val=lst[pos[p1[i].first][p1[i].second]];
            int p2val=lst[pos[p2[i].first][p2[i].second]];
            if(p1val!=p2val){
                return p1val<p2val;
            }
        }
        return p1.size()>p2.size();
    }
    bool same(pair<int,int> v1,pair<int,int> v2){
        vector<pair<int,int> > p1=st[v1.first][v1.second],p2=st[v2.first][v2.second];
        for(int i=0;i<p1.size()&&i<p2.size();i++){
            int p1val=lst[pos[p1[i].first][p1[i].second]];
            int p2val=lst[pos[p2[i].first][p2[i].second]];
            if(p1val!=p2val){
                return 0;
            }
        }
        return p1.size()==p2.size();
    }
    struct segmentbit{
        #define lowbit(x) ((x)&-(x))
        int lim;
        int c[N*2];
        void add(int x,int val){
            while(x<=lim) c[x]+=val,x+=lowbit(x);
        }
        int query(int x){
            int sum=0;
            while(x) sum+=c[x],x-=lowbit(x);
            return sum;
        }
    }bt;
    vector<int> vec[N];
    int usfa[N],faid[N];
    int st[25][N];
    void dfs2(int x,int fa){
        usfa[x]=fa;
        faid[x]=mp[x][fa];
        // printf("ADDE %d %d\n",x,fa);
        if(fa)bt.add(pos[x][mp[x][fa]],1);
        for(int y:tr[x]){
            if(y==fa) continue;
            dfs2(y,x);
        }
    }
    int sx[N],sy[N],sr[N],sans[N],oy[N];
    int getval(int x,int y){
        int qrval=(sy[qid]==x?1:bt.query(lst[pos[y][faid[y]]])+2);
        return qrval;
    }
    void dfs3(int x,int fa){
        // printf("ALCNT %d %d\n",x)
        for(int qid:vec[x]){
            int y=sy[qid];
            if(!oy[qid]) sans[qid]=(getval(x,y)<=sr[qid]);
            else{
                while(getval(x,y)>sr[qid]) y=usfa[y];
                sans[qid]=getdis(x,y);
            }
        }
        for(int i=0;i<tr[x].size();i++){
            int y=tr[x][i];
            if(y==fa) continue;
            bt.add(pos[x][i],1);
            bt.add(pos[y][mp[y][x]],-1);
            // printf("ADDE %d %d\n",x,y);
            // printf("DELE %d %d\n",y,x);
            usfa[x]=y;
            usfa[y]=0;
            dfs3(y,x);
            usfa[x]=0;
            usfa[y]=x;
            bt.add(pos[x][i],-1);
            bt.add(pos[y][mp[y][x]],1);
            // printf("DELE %d %d\n",x,y);
            // printf("ADDE %d %d\n",y,x);
        }
    }
    void solve(){
        dfs(1,0);
        dfs1(1,0,0);
        int al=0;
        for(int x=1;x<=n;x++){
            vector<pair<int,int> > tmp;
            for(int i=0;i<tr[x].size();i++){
                sv[mxlen[x][i]].push_back({x,i});
                // printf("getlen %d %d %d\n",x,tr[x][i],mxlen[x][i]);
                st[x].push_back(tmp);
            }
            al+=tr[x].size();
        }
        bt.lim=al;
        for(int dep=0;dep<n;dep++){
            // printf("nwis %d\n",dep);
            for(pair<int,int> nw:sv[dep]) st[nw.first][nw.second]=buildst(nw);
            sort(sv[dep].begin(),sv[dep].end(),cmp);
            al-=sv[dep].size();
            // printf("al is %d szis %d\n",al,sv[dep].size());
            for(int i=0;i<sv[dep].size();i++){
                rk[al+i+1]=sv[dep][i];
                if(!i) lst[al+i+1]=al+i;
                else if(same(sv[dep][i],sv[dep][i-1])){
                    lst[al+1+i]=lst[al+i];
                }else{
                    lst[al+1+i]=al+i;
                }
                pos[sv[dep][i].first][sv[dep][i].second]=al+i+1;
            }
            // for(int i=al+1;i<=al+sv[dep].size();i++){
            //     printf("%d %d %d\n",rk[i].first,rk[i].second,lst[i]);
            // }
        }
        // for(int i=1;i<=(n-1)*2;i++){
        //     printf("%d %d %d\n",rk[i].first,tr[rk[i].first][rk[i].second],lst[i]);
        // }
        int q=read();
        for(int i=1;i<=q;i++){
            sx[i]=read(),sy[i]=read();read();oy[i]=read();sr[i]=read();
            vec[sx[i]].push_back(i);
        }
        dfs2(1,0);
        dfs3(1,0);
        for(int i=1;i<=q;i++){
            printf("%d\n",sans[i]);
            // if(sans[i]<=sr[i]) puts("1");
            // else puts("0");
        }
    }
}
main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int cid=read();
    n=read();
    for(int i=1;i<n;i++){
        int u=read(),v=read();
        mp[u][v]=tr[u].size();
        mp[v][u]=tr[v].size();
        tr[u].push_back(v);
        tr[v].push_back(u);
    }
    if(cid==1){
        solve1::solve();
        return 0;
    }
    if(cid==2){
        solve2::solve();
        return 0;
    }
    solve3::solve();
}