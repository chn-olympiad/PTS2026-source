#include<bits/stdc++.h>
inline void rd(){}
template<typename T,typename ...U>
inline void rd(T &x,U &...args){
	T f=1;x=0;int ch=getchar();
	while(ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=getchar();}
	while(ch>='0'&&ch<='9')x=x*10+(ch-48),ch=getchar();
	x*=f;rd(args...);
}
const int N=1e5+5;
int c,n,m,X[N],Y[N];
std::vector<int> e[N];
namespace Sub2{
    int dep[N],st[19][N],dfn[N],cnt;
    void DFS(int x,int fa){
        st[0][dfn[x]=++cnt]=fa;
        for(int y:e[x])if(y!=fa){
            dep[y]=dep[x]+1;
            DFS(y,x);
        }
    }
    inline int MIN(int x,int y){return dfn[x]<dfn[y]?x:y;}
    inline int LCA(int x,int y){
        if(x==y)return x;
        x=dfn[x],y=dfn[y];
        if(x>y)std::swap(x,y);
        int t=std::__lg(y-x);
        return MIN(st[t][x+1],st[t][y-(1<<t)+1]);
    }
    inline int Dis(int x,int y){
        return dep[x]+dep[y]-2*dep[LCA(x,y)];
    }
    inline void Solve(){
        for(int i=1;i<n;i++){
            int x,y;rd(x,y);
            e[x].push_back(y);
            e[y].push_back(x);
        }
        DFS(1,0);
        for(int t=1;t<19;t++){
            for(int i=1;i+(1<<t)-1<=n;i++){
                st[t][i]=MIN(st[t-1][i],st[t-1][i+(1<<(t-1))]);
            }
        }
        rd(m);
        for(int i=1;i<=m;i++){
            int s,t,ox,oy,r;
            rd(s,t,ox,oy,r);
            if(!ox&&!oy)printf("%d\n",(s==t));
            else if(!ox||!oy)printf("1\n");
            else printf("%d\n",Dis(s,t)+1);
        }
    }
}
namespace Sub1{
    int fa[N];
    inline int cmp(int x,int y){
        if(e[x].size()==1&&e[y].size()==1)return 0;
        if(e[x].size()==1)return -1;
        if(e[y].size()==1)return 1;
        for(int lenx=0,leny=0;lenx<e[x].size()&&leny<e[y].size();){
            if(e[x][lenx]==fa[x]){
                ++lenx;
                continue;
            }
            if(e[y][leny]==fa[y]){
                ++leny;
                continue;
            }
            int k=cmp(e[x][lenx],e[y][leny]);
            if(k)return k;
            ++lenx,++leny;
        }
        if(e[x].size()<e[y].size())return -1;
        if(e[x].size()>e[y].size())return 1;
        return 0;
    }
    void DFS(int x){
        for(int y:e[x])if(y!=fa[x]){
            fa[y]=x;
            DFS(y);
        }
        std::sort(e[x].begin(),e[x].end(),[&](int a,int b)-> bool {
            if(a==fa[x])return 0;
            if(b==fa[x])return 1;
            return (cmp(a,b)>0);
        });
    }
    inline void Solve(){
        for(int i=1;i<n;i++){
            rd(X[i],Y[i]);
            e[X[i]].push_back(Y[i]);
            e[Y[i]].push_back(X[i]);
        }
        rd(m);
        for(int i=1;i<=m;i++){
            int s,t,ox,oy,r;
            rd(s,t,ox,oy,r);
            fa[s]=0;
            DFS(s);
            int cnt=1;
            for(int j=1;j<=n;j++)if(j!=t){
                if(j==s||cmp(j,t)>0)++cnt;
            }
            if(cnt<=r)puts("1");
            else puts("0");
        }
    }
}
namespace Sub0{
    int pt;
	inline void Solve(){
		for(int i=1;i<n;i++){
			int x,y;rd(x,y);
			e[x].push_back(y);
			e[y].push_back(x);
		}
		for(int i=1;i<=n;i++)if(e[i].size()!=1)pt=i;
		if(n==2)pt=1;
		rd(m);
		for(int i=1;i<=m;i++){
			int s,t,ox,oy,r;rd(s,t,ox,oy,r);
			std::vector<int> v1(1,s),v2(1,t);
			if(ox){
				if(t!=s)v1.push_back(t);
				if(t!=pt&&s!=pt)v1.push_back(pt);
			}
			if(oy){
				if(t!=s)v2.push_back(s);
				if(t!=pt&&s!=pt)v2.push_back(pt);
			}
			int ans=0;
			for(int x:v1){
				for(int y:v2){
					if(y==x)ans+=(1<=r);
					else if(x==pt){
						ans+=(2<=r);
					}else if(y==pt){
						ans+=(2<=r);
					}else{
						ans+=(3<=r);
					}
				}
			}
			printf("%d\n",ans);
		}
	}
}
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
	rd(c,n);
    if(c==2)Sub2::Solve();
    else if(c==1)Sub0::Solve();
    else Sub1::Solve();
	return 0;
}
