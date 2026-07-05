#include<bits/stdc++.h>
#define fi first
#define se second
using namespace std;
const int N=1e5+5;
int c,n,m;
vector<int> vec[N];
struct Test1{
    int k=0;
    int calc(int x,int y){
        if(x==y) return 1;
        if(x==k) return 2;
        if(y==k) return 2;
        return 3;
    }
    void solve(){
        for(int i=1;i<=n;i++) {
            if(vec[i].size()>vec[k].size()) k=i;
        }
        while(m--){
            int s,t,ox,oy,r;cin>>s>>t>>ox>>oy>>r;
            vector<int> x,y;
            if(ox==1) {
                if(s==t) x.push_back(s);
                else{
                    x.push_back(s);
                    x.push_back(t);
                    if(s!=k&&t!=k) x.push_back(k);
                }
            }else{
                x.push_back(s);
            }
            if(oy==1) {
                if(s==t) y.push_back(s);
                else{
                    y.push_back(s);
                    y.push_back(t);
                    if(s!=k&&t!=k) y.push_back(k);
                }
            }else{
                y.push_back(t);
            }
            int ans=0;
            for(int i:x){
                for(int j:y){
                    if(calc(i,j)<=r) ++ans;
                }
            }
            cout<<ans<<'\n';
        }
    }
}t1;
struct Test2{
    int dep[N],fa[N][20];
    void dfs(int x,int p){
        dep[x]=dep[p]+1;
        fa[x][0]=p;
        for(int i:vec[x]){
            if(i==p) continue;
            dfs(i,x);
        }
    }
    int lca(int x,int y){
        if(dep[x]<dep[y]) swap(x,y);
        for(int i=18;i>=0;i--){
            if(dep[fa[x][i]]>=dep[y]){
                x=fa[x][i];
            }
        }
        if(x==y) return x;
        for(int i=18;i>=0;i--){
            if(fa[x][i]!=fa[y][i]) {
                x=fa[x][i];
                y=fa[y][i];
            }
        }
        return fa[x][0];
    }
    void solve(){
        dfs(1,1);
        for(int j=1;j<=18;j++){
            for(int i=1;i<=n;i++) fa[i][j]=fa[fa[i][j-1]][j-1];
        }
        while(m--){
            int s,t,ox,oy,r;cin>>s>>t>>ox>>oy>>r;
            if(ox==0&&oy==0){
                cout<<(s==t)<<'\n';
            }else{
                if(ox==1&&oy==1) cout<<dep[s]+dep[t]-2*dep[lca(s,t)]+1<<'\n';
                else cout<<1<<'\n';
            }
            
        }
    }
}t2;
struct Test3{
    vector<pair<int,int> > q[N];
    int ans[N],deps[N][255],ma[N][255],madep,dep[N];
    void dfs(int x,int fa){
        dep[x]=dep[fa]+1;
        for(int i:vec[x]){
            if(i==fa) continue;
            dfs(i,x);
        }
    }
    void upd(int x,int fa){
        deps[x][1]=1;
        for(int i:vec[x]){
            if(i==fa) continue;
            upd(i,x);
            for(int j=1;j<=madep;j++) {
            	deps[x][j]+=deps[i][j-1];
            	ma[x][j]=max(deps[i][j-1],ma[x][j]); 
			}
        }
    }
    bool cmp(int x,int y){//check if x<y
        for(int i=madep;i>=1;i--){
            if(deps[x][i]<deps[y][i]) return 1;
            if(deps[x][i]>deps[y][i]) return 0;
            if(ma[x][i]<ma[y][i]) return 1;
            if(ma[x][i]>ma[y][i]) return 0;
        }
        return 0;
    }
    int r[N];
    void solve(){
        for(int i=1;i<=m;i++){
            int s,t,ox,oy; cin>>s>>t>>ox>>oy>>r[i];
            q[s].push_back({t,i});
        }
        for(int i=1;i<=n;i++){
            madep=0;dfs(i,0);
            for(int j=1;j<=n;j++) madep=max(madep,dep[j]);
            for(int j=1;j<=n;j++){
                for(int k=0;k<=madep;k++) deps[j][k]=ma[j][k]=0;
            }
            upd(i,i);
            for(auto j:q[i]){
                int u=j.fi,res=0;
                for(int k=1;k<=n;k++) {
                    res+=cmp(u,k);
                }
                if(res<r[j.se]) ans[j.se]=1;
                else ans[j.se]=0;
            }
        }
        for(int i=1;i<=m;i++) cout<<ans[i]<<'\n';
    }
}t3;
struct Test4{
    int dep[N],fa[N][20],sec[N],ma[N];
    void dfs(int x,int p){
        dep[x]=dep[p]+1;
        ma[x]=1;
        fa[x][0]=p;
        for(int i:vec[x]){
            if(i==p) continue;
            dfs(i,x);ma[x]=max(ma[x],ma[i]+1);
        }
    }
    void rdfs(int x,int fa,int ls){
    	if(ma[x]<ls) sec[x]=fa;
    	else{
    		for(int i:vec[x]){
    			if(ma[i]+1==ma[x]) sec[x]=i; 
			}
		}
		int ma1=0,ma2=0;
		for(int i:vec[x]){
			if(i==fa) continue;
			if(ma[i]>ma[ma1]) {
				ma2=ma1;
				ma1=i;
			}else{
				if(ma[i]>ma[ma2]) ma2=i;
			}
		}
		for(int i:vec[x]){
			if(i==fa) continue;
			if(i==ma1) rdfs(i,x,max(ls+1,ma2+1));
			else rdfs(i,x,max(ls+1,ma1+1));
		}
	}
    int lca(int x,int y){
        if(dep[x]<dep[y]) swap(x,y);
        for(int i=18;i>=0;i--){
            if(dep[fa[x][i]]>=dep[y]){
                x=fa[x][i];
            }
        }
        if(x==y) return x;
        for(int i=18;i>=0;i--){
            if(fa[x][i]!=fa[y][i]) {
                x=fa[x][i];
                y=fa[y][i];
            }
        }
        return fa[x][0];
    }
    void solve(){
        dfs(1,1);rdfs(1,1,0);
        for(int j=1;j<=18;j++){
            for(int i=1;i<=n;i++) fa[i][j]=fa[fa[i][j-1]][j-1];
        }
        while(m--){
            int s,t,ox,oy,r;cin>>s>>t>>ox>>oy>>r;
            cout<<(dep[s]+dep[t]-2*dep[lca(s,t)]==1&&sec[s]==t||s==t)<<'\n';           
        }
    }
}t4;
signed main(){
     freopen("industry.in","r",stdin);
     freopen("industry.out","w",stdout);
    cin>>c>>n;
    for(int i=1;i<n;i++){
        int u,v;cin>>u>>v;
        vec[u].push_back(v);vec[v].push_back(u);
	}
    cin>>m;
    if(c==1){
        t1.solve();
        return 0;
    }
    if(c==2){
        t2.solve();
        return 0;
    }
    if(c>=3&&c<=4){
        t4.solve();
        return 0;
    }
    if(c>=5&&c<=8){
        t3.solve();
        return 0;
    }
    return 0;
}
