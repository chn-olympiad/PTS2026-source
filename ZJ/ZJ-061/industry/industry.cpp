//Believe Yourself.Believe It.
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using ull=unsigned long long;
using pii=pair<int,int>;
#define fi first
#define se second
#define mp make_pair
#define debug1(x) cerr<<(#x)<<"="<<(x)<<" "
#define debug2(x) cerr<<(#x)<<"="<<(x)<<"\n"
#define double long double
template<class T>
inline void operator += (vector<T>&pa,const T &pb){pa.emplace_back(pb);}
constexpr int maxn=1e6+10;
constexpr double eps=1e-6,inf=1e85;
namespace exstd{
    struct BST{
        int ls[maxn],rs[maxn],tot,size[maxn],rt;
        double val[maxn],vall[maxn],valr[maxn];
        BST(){
            tot=1;rt=1;
            vall[1]=-1,valr[1]=-1;
            size[1]=1;
        }
        int newnode(){
            tot++;
            size[tot]=1;
            return tot;
        }
        void pushup(int id){size[id]=size[ls[id]]+size[rs[id]]+1;}
        int insert(int &id,double l,double r,double cl,double cr){
            double mid=(cl+cr)/2;
            if(!id){
                id=newnode();
                val[id]=mid;
                vall[id]=l;valr[id]=r;
                return id;
            }
            if(abs(vall[id]-l)<eps and abs(valr[id]-r)<eps)return id;
            int ans;
            if(l-vall[id]>eps or (abs(l-vall[id])<eps and r-valr[id]>eps))ans=insert(rs[id],l,r,mid,cr);
            else ans=insert(ls[id],l,r,cl,mid);
            pushup(id);
            return ans;
        }  
        double getval(double l,double r){
            return val[insert(rt,l,r,-inf,inf)];
        }
    };
    mt19937 rnd(chrono::system_clock::now().time_since_epoch().count());
    struct FHQTreap{
        int ls[maxn],rs[maxn],tot,size[maxn],rt,cnt[maxn];
        double val[maxn];
        int newnode(){
            tot++;
            size[tot]=1;
            cnt[tot]=1;
            return tot;
        }
        void pushup(int id){size[id]=size[ls[id]]+size[rs[id]]+cnt[id];}
        void insert(int &id,double pos){
            if(!id){
                id=newnode();
                val[id]=pos;
                return;
            }
            if(pos-val[id]>eps)insert(rs[id],pos);
            else insert(ls[id],pos);
            pushup(id);
        }  
        void erase(int &id,double pos){
            if(abs(pos-val[id])<eps){
                cnt[id]--;
                pushup(id);
                return;
            }
            if(pos-val[id]>eps)erase(rs[id],pos);
            else erase(ls[id],pos);
            pushup(id);
        }
        int getbigger(int id,double pos){
            if(!id)return 0;
            if(abs(pos-val[id])<eps)return size[rs[id]];
            if(pos-val[id]>eps)return getbigger(rs[id],pos);
            return getbigger(ls[id],pos)+cnt[id]+size[rs[id]];
        }
    };
}
namespace ARIS2_0{
    exstd::BST t1;
    exstd::FHQTreap t;
    vector<int>v[maxn];
    struct query{int id,x,y,ox,oy,r;}q[maxn];
    struct node{int y,id,r;};
    vector<node>p[maxn];
    double val[maxn];
    double d[maxn];
    int dtot=0;
    inline void calc(double &x){
        sort(d+1,d+dtot+1,[](double a,double b){return a>b;});
        for(int i=dtot-1;i>=1;i--){
            d[i]=t1.getval(d[i],d[i+1]);
        }
        if(dtot)x=t1.getval(d[1],-inf);
        else x=0;
    }
    void dfs1(int x,int fa){
        for(int y:v[x]){
            if(y!=fa){
                dfs1(y,x);
            }
        }
        dtot=0;
        for(int y:v[x]){
            if(y!=fa){
                d[++dtot]=val[y];
            }
        }
        // debug2(x);
        calc(val[x]);
    }
    int ans[maxn];
    void dfs2(int x,int fa){
        for(node pos:p[x]){
            int y=pos.y,id=pos.id,r=pos.r;
            int rk=t.getbigger(t.rt,val[y])+1;
            if(rk<=r)ans[id]=1;
        }
        for(int y:v[x]){
            if(y!=fa){
                double nvalx=val[x],nvaly=val[y];
                t.erase(t.rt,val[x]);
                t.erase(t.rt,val[y]);
                dtot=0;
                for(int py:v[x]){
                    if(py!=y){
                        d[++dtot]=val[py];
                    }
                }
                calc(val[x]);
                dtot=0;
                for(int yy:v[y]){
                    d[++dtot]=val[yy];
                }
                calc(val[y]);
                t.insert(t.rt,val[x]);t.insert(t.rt,val[y]);
                dfs2(y,x);
                t.erase(t.rt,val[x]);t.erase(t.rt,val[y]);
                val[x]=nvalx;
                val[y]=nvaly;
                t.insert(t.rt,val[x]);t.insert(t.rt,val[y]);
            }
        }
    }
    constexpr int maxlog=17;
    int dep[maxn],f[maxlog][maxn],fa[maxn];
    void dfs(int x){
        for(int y:v[x]){
            if(y!=fa[x]){
                fa[y]=x;
                dep[y]=dep[x]+1;
                dfs(y);
            }
        }
    }
    int lca(int x,int y){
        if(dep[x]<dep[y])swap(x,y);
        for(int j=maxlog-1;j>=0;j--){
            if((1<<j)<=dep[x]-dep[y])x=f[j][x];
        }
        if(x==y)return x;
        for(int j=maxlog-1;j>=0;j--){
            if(f[j][x] and f[j][y] and f[j][x]!=f[j][y])x=f[j][x],y=f[j][y];
        }
        return f[0][x];
    }
    void solve(){
        int c,n;cin>>c>>n;
        for(int i=1,x,y;i<n;i++){
            cin>>x>>y;
            v[x]+=y;v[y]+=x;
        }
        int m;cin>>m;
        for(int i=1;i<=m;i++){
            cin>>q[i].x>>q[i].y>>q[i].ox>>q[i].oy>>q[i].r,q[i].id=i;
            p[q[i].x]+=node{q[i].y,q[i].id,q[i].r};
        }
        if(c==1){
            int xx=0;
            for(int i=1;i<=n;i++){
                if(n==2 or (int)(v[i].size())>2){
                    xx=i;break;
                }
            }
            assert(xx);
            // debug2(xx);
            for(int i=1;i<=m;i++){
                if(q[i].x==q[i].y){
                    int x=q[i].x,y=q[i].y;
                    if(x==xx){
                        int rks=(y==xx?1:2);
                        if(rks<=q[i].r)ans[q[i].id]++;
                    }
                    else{
                        int rks;
                        if(y==x)rks=1;
                        else if(y==xx)rks=2;
                        else rks=3;
                        if(rks<=q[i].r)ans[q[i].id]++;
                    }
                }
                else if(q[i].x==xx or q[i].y==xx){
                    for(int x:{q[i].x,q[i].y}){
                        for(int y:{q[i].x,q[i].y}){
                            if(!q[i].ox and x==q[i].y)continue;
                            if(!q[i].oy and y==q[i].x)continue;
                            if(x==xx){
                                int rks=(y==xx?1:2);
                                if(rks<=q[i].r)ans[q[i].id]++;
                            }
                            else{
                                int rks;
                                if(y==x)rks=1;
                                else if(y==xx)rks=2;
                                else rks=3;
                                if(rks<=q[i].r)ans[q[i].id]++;
                            }
                        }
                    }
                }
                else{
                    for(int x:{q[i].x,q[i].y,xx}){
                        for(int y:{q[i].x,q[i].y,xx}){
                            if(!q[i].ox and x!=q[i].x)continue;
                            if(!q[i].oy and y!=q[i].y)continue;
                            if(x==xx){
                                int rks=(y==xx?1:2);
                                if(rks<=q[i].r)ans[q[i].id]++;
                            }
                            else{
                                int rks;
                                if(y==x)rks=1;
                                else if(y==xx)rks=2;
                                else rks=3;
                                if(rks<=q[i].r)ans[q[i].id]++;
                            }
                        }
                    }
                }
            }
            for(int i=1;i<=m;i++)cout<<ans[i]<<"\n";
            return;
        }
        if(c==2){
            dfs(1);
            for(int i=1;i<=n;i++)f[0][i]=fa[i];
            for(int j=1;j<maxlog;j++){
                for(int i=1;i<=n;i++){
                    f[j][i]=f[j-1][f[j-1][i]];
                }
            }
            for(int i=1;i<=m;i++){
                if(q[i].ox and q[i].oy)ans[q[i].id]=dep[q[i].x]+dep[q[i].y]-2*dep[lca(q[i].x,q[i].y)]+1;
                else if(q[i].ox or q[i].oy)ans[q[i].id]=1;
                else ans[q[i].id]=0;
            }
            for(int i=1;i<=m;i++)cout<<ans[i]<<"\n";
            // cout<<"\n";
            return;
        }
        // if(c>=3){
            dfs1(1,0);
            for(int i=1;i<=n;i++){
                t.insert(t.rt,val[i]);
                // debug1(i);debug2(val[i]);
            }
            dfs2(1,0);
            for(int i=1;i<=m;i++)cout<<ans[i]<<"\n";
            return;
        // }
    }
}
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    int T=1;
    // cin>>T;
    while(T--)ARIS2_0::solve();
    return 0;
}
/*
g++ -std=gnu++14 -Wall -Wextra -Wshadow -Wconversion -fsanitize=address,undefined grader.cpp code.cpp -o code
*/