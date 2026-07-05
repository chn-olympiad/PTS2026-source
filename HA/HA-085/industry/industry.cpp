#include<bits/stdc++.h>
using namespace std;
int c,n,m,T,xx,yy,rt,s,t,ox,oy,r,dep[100005],ff[20][100005];
vector<int>v[100005],ss[100005];
void ddff(int x){
	dep[x]=dep[ff[0][x]]+1;
	for(int i=0;i<v[x].size();i++){
		if(v[x][i]==ff[0][x]) continue;
		ff[0][v[x][i]]=x;
		ddff(v[x][i]);
	}
	return;
}
inline int lca(int x,int y){
	if(dep[x]<dep[y]) swap(x,y);
	for(int i=17;i>=0;i--){
		if(dep[ff[i][x]]>=dep[y]) x=ff[i][x];
	}
	if(x==y) return x;
	for(int i=17;i>=0;i--){
		if(ff[i][x]!=ff[i][y]) x=ff[i][x],y=ff[i][y];
	}
	return ff[0][x];
}
void df(int x,int fa,int y){
	for(int i=0;i<ss[x].size();i++) ss[y].push_back(ss[x][i]+1);
	for(int i=0;i<v[x].size();i++){
		if(v[x][i]==fa) continue;
		df(v[x][i],x,y);
	}
	return;
}
void dfs(int x,int fa){
	ss[x].clear();
	if(v[x].size()==1&&fa) ss[x].push_back(0);
	for(int i=0;i<v[x].size();i++){
		if(v[x][i]==fa) continue;
		dfs(v[x][i],x);
	}
	for(int i=0;i<v[x].size();i++){
		if(v[x][i]==fa) continue;
		df(v[x][i],x,x);
	} 
	return;
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false);
	cin>>c>>n;
	if(c==1){
		for(int i=1;i<n;i++){
			cin>>xx>>yy;
			v[xx].push_back(yy);
			v[yy].push_back(xx);
			if(v[xx].size()>1) rt=xx;
		}
		cin>>T;
		while(T--){
			cin>>s>>t>>ox>>oy>>r;
			if(ox){
				if(oy){
					if(s==rt&&t==rt){
						cout<<1<<"\n";
					}else if(s==rt||t==rt){
						cout<<(1+(1<r))*2<<"\n";
					}else{
						cout<<(1+(1<r)+(2<r))*2+(1+(1<r)*2)<<"\n";
					}
				}else{
					if(s==rt&&t==rt){
						cout<<1<<"\n";
					}else if(s==rt||t==rt){
						cout<<(1<r)+1<<"\n";
					}else{
						cout<<(1+(1<r)+(2<r))<<"\n";
					}
				}
			}else{
				if(oy){
					if(s==rt&&t==rt){
						cout<<1<<"\n";
					}else if(s==rt||t==rt){
						cout<<1+(1<r)<<"\n";
					}else{
						cout<<1+(1<r)+(2<r)<<"\n";
					}
				}else{
					if(s==rt&&t==rt){
						cout<<1<<"\n";
					}else if(s==rt||t==rt){
						cout<<(1<r)<<"\n";
					}else{
						cout<<(2<r)<<"\n";
					}
				}
			}
		}
		return 0;
	}
	if(c==2){
		for(int i=1;i<n;i++){
			cin>>xx>>yy;
			v[xx].push_back(yy);
			v[yy].push_back(xx);
		}
		ddff(1);
		for(int i=1;i<=17;i++){
			for(int j=1;j<=n;j++) ff[i][j]=ff[i-1][ff[i-1][j]];
		}
		cin>>T;
		while(T--){
			cin>>s>>t>>ox>>oy>>r;
			if(s==t) cout<<1<<"\n";
			else if(ox){
				if(oy) cout<<dep[s]+dep[t]-dep[lca(s,t)]-dep[lca(s,t)]+1<<"\n";
				else cout<<"1\n";
			}else cout<<oy<<"\n";
		}
		return 0;
	}
	for(int i=1;i<n;i++){
		cin>>xx>>yy;
		v[xx].push_back(yy);
		v[yy].push_back(xx);
	}
	cin>>m;
	for(int i=1;i<=m;i++){
		cin>>s>>t>>ox>>oy>>r; 
		dfs(s,0);
		vector<int>pv=ss[t];
		int sss=1;
		for(int i=1;i<=n;i++){
			if(i==t) continue;
			sort(ss[i].begin(),ss[i].end());
			reverse(ss[i].begin(),ss[i].end());
			int p=2;
			for(int j=0;j<min(ss[i].size(),pv.size());j++){
				if(ss[i][j]>pv[j]){
					p=1;
					break;
				}else if(ss[i][j]<pv[j]){
					p=0;
					break;
				}
			}
			if(p==2) p=(ss[i].size()>pv.size());
			sss+=p;
		}
		cout<<(sss<=r)<<"\n";
	}
	return 0;
}
