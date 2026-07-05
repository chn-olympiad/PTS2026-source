#include <cstdio>
#include <cstring>
#include <algorithm>
#include <vector>
#include <bitset>
#define int long long 
using namespace std;

void read(int &x){
	x=0;
	int f=1;
	char c=getchar();
	while(!('0'<=c && c<='9')){
		if(c=='-'){
			f=-1;
		}
		c=getchar();
	}
	while('0'<=c && c<='9'){
		x=(x<<3)+(x<<1)+(c^48);
		c=getchar();
	}
	x*=f;
}
vector<int> e[100010],cov[100010];
int fa[100010],dpt[100010],dfn[100010],ed[100010],dc=0;
int _,n,q,deg[100010],_pos;
int _vis[100010],corris[2010][2010];
bool _chk(int x,int y,int r){
	if(x==_pos){
		return (x==y?1:2)<=r;
	}else{
		return (x==y?1:(y==_pos?2:3))<=r;
	}
}
void _dfs(int k,int f){
	dpt[k]=dpt[f]+1;
	fa[k]=f;
	for(int i:e[k]){
		if(i!=f){
			_dfs(i,k);
		}
	}
}
void dfs(int k,int f){
	dpt[k]=dpt[f]+1;
	fa[k]=f;
	dfn[k]=++dc;
	for(int i:e[k]){
		if(i!=f){
			dfs(i,k);
			for(int j:cov[i]){
				cov[k].push_back(j);
			}
			cov[k].push_back(i);
		}
	}
	ed[k]=dc;
}
void dfs2(int k,int f){
	for(int i:e[k]){
		if(i!=f){
			for(int j:cov[n+k]){
				cov[n+i].push_back(j);
			}
			if(f){
				cov[n+i].push_back(n+k);
			}
			for(int j:e[k]){
				if(j!=i && j!=f){
					for(int z:cov[j]){
						cov[n+i].push_back(z);
					}
					cov[n+i].push_back(j);
				}
			}
			dfs2(i,k);
		}
	}
}
bool cmp(int i,int j){
	return cov[i].size()<cov[j].size();
}
int id[100010],rnk[100010],ark[100010];
bool cmp2(int i,int j){
	return rnk[i]>rnk[j];
}
bool chk(int i,int j){
	for(int x=0;x<min(cov[i].size(),cov[j].size());x++){
		if(rnk[cov[i][x]]<rnk[cov[j][x]]){
			return 1;
		}
		if(rnk[cov[i][x]]>rnk[cov[j][x]]){
			return 0;
		}
	}
	return cov[i].size()<=cov[j].size();
}
bool chkeq(int i,int j){
	for(int x=0;x<min(cov[i].size(),cov[j].size());x++){
		if(rnk[cov[i][x]]==rnk[cov[j][x]]){
			continue;
		}
		return 0;
	}
	return cov[i].size()==cov[j].size();
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	read(_);
	read(n);
	if(_==1){
		int u,v;
		for(int i=1;i<n;i++){
			read(u);
			read(v);
			deg[u]++;
			deg[v]++;
		}
		for(int i=1;i<=n;i++){
			if(deg[i]==n-1){
				_pos=i;
				break;
			}
		}
		read(q);
		int s,t,opt1,opt2,r;
		while(q--){
			read(s);
			read(t);
			read(opt1);
			read(opt2);
			read(r);
			vector<int> v1,v2;
			if(opt1==0){
				v1.push_back(s);
			}else if(s==t){
				v1.push_back(s);
			}else{
				v1.push_back(s);
				v1.push_back(_pos);
				v1.push_back(t);
				sort(v1.begin(),v1.end());
				int len=unique(v1.begin(),v1.end())-v1.begin();
				while(v1.size()>len){
					v1.pop_back();
				}
			}
			if(opt2==0){
				v2.push_back(t);
			}else if(s==t){
				v2.push_back(s);
			}else{
				v2.push_back(s);
				v2.push_back(_pos);
				v2.push_back(t);
				sort(v2.begin(),v2.end());
				int len=unique(v2.begin(),v2.end())-v2.begin();
				while(v2.size()>len){
					v2.pop_back();
				}
			}
			int res=0;
			for(int x:v1){
				for(int y:v2){
					res+=_chk(x,y,r);
				}
			}
			printf("%lld\n",res);
		}
		return 0;
	}
	if(_==2){
		int u,v;
		for(int i=1;i<n;i++){
			read(u);
			read(v);
			e[u].push_back(v);
			e[v].push_back(u);
		}
		_dfs(1,0);
		read(q);
		int s,t,opt1,opt2,r;
		for(int tim=1;tim<=q;tim++){
			read(s);
			read(t);
			read(opt1);
			read(opt2);
			read(r);
			if(opt1==0){
				_vis[s]=tim;
			}else{
				u=s;
				v=t;
				while(u!=v){
					if(dpt[u]<dpt[v]){
						swap(u,v);
					}
					_vis[u]=tim;
					u=fa[u];
				}
				_vis[u]=tim;
			}
			int res=0;
			if(opt1==0){
				res+=_vis[t]==tim;
			}else{
				u=s;
				v=t;
				while(u!=v){
					if(dpt[u]<dpt[v]){
						swap(u,v);
					}
					res+=_vis[u]==tim;
					u=fa[u];
				}
				res+=_vis[u]==tim;
			}
			printf("%lld\n",res);
		}
		return 0;
	}
	int u,v;
	for(int i=1;i<n;i++){
		read(u);
		read(v);
		e[u].push_back(v);
		e[v].push_back(u);
	}
	dfs(1,0);
	dfs2(1,0);
	for(int i=1;i<=n;i++){
		id[i]=i;
	}
	for(int i=2;i<=n;i++){
		id[i+n-1]=i+n;
	}
	sort(id+1,id+2*n,cmp);
	int tot=0;
	for(int i=1;i<=2*n-1;i++){
		sort(cov[id[i]].begin(),cov[id[i]].end(),cmp2);
		int ql=0,qr=tot+1;
		while(ql<qr-1){
			int mid=(ql+qr)>>1;
			if(chk(id[i],ark[mid])){
				qr=mid;
			}else{
				ql=mid;
			}
		}
		if(qr!=tot+1){
			rnk[id[i]]=rnk[ark[qr]];
			bool flg=chkeq(id[i],ark[qr]);
			for(int j=tot;j>=qr;j--){
				ark[j+1]=ark[j];
				if(!flg){
					rnk[ark[j]]++;
				}
			}
			ark[qr]=id[i];
		}else{
			rnk[id[i]]=rnk[ark[qr-1]]+1;
			ark[qr]=id[i];
		}
		tot++;
	}
	for(int i=1;i<=n;i++){
		int u=i;
		while(fa[u]){
			corris[i][fa[u]]=u+n;
			u=fa[u];
		}
		for(int j=1;j<=n;j++){
			if(!corris[i][j]){
				corris[i][j]=j;
			}
			//printf("[%lld]",corris[i][j]);
		}
		//putchar('\n');
	}
	read(q);
	int s,t,opt1,opt2,r;
	for(int tim=1;tim<=q;tim++){
		read(s);
		read(t);
		read(opt1);
		read(opt2);
		read(r);
		if(s==t){
			printf("%d\n",(1<=r));
		}else{
			int cnt=2;
			for(int i=1;i<=n;i++){
				if(i!=s){
					cnt+=rnk[corris[s][i]]>rnk[corris[s][t]];
				}
			}
			printf("%d\n",cnt<=r);
		}
	}
	return 0;
}
