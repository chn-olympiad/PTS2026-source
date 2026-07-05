#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;

void init(int c, int t) {
    return;
}
bool fl[505][505];
bool fl2[505][505];
vector<vector<int> >res;
void flip(std::vector<int>tmp){
//	sort(tmp.begin(),tmp.end());
//	for(int i=0;i+1<(int)tmp.size();++i){
//		if(tmp[i]==tmp[i+1]){
//			cerr<<"???\n";
//			for(auto it:tmp)cerr<<it<<' ';
//			cerr<<'\n';
//			exit(1);
//			break;
//		}
//	}
	res.emplace_back(tmp);
	for(auto v:tmp){
		for(auto v2:tmp){
			if(v!=v2){
				fl[v][v2]^=1;
			} 
		}
	}
}
int n,k;
int g[505];
pair<int,int>pre[505];
vector<pair<int,int> >pres[505];
bool work(int u1,int u2,std::vector<int>v){
	if(g[v.size()]>n){
		return false;
	}
	if(v.size()==k-1){
		v.emplace_back(u1);
		flip(v);
		v.pop_back();
		v.emplace_back(u2);
		flip(v);
	}
	else{
		int c1=pre[v.size()].first;
		int c2=pre[v.size()].second;
		vector<int>v1,v2;
		if(c1+c2==(int)v.size()){
			v1.reserve(c1);
			v2.reserve(c2);
			for(int i=0;i<c1+c2;++i){
				(i<c1?v1:v2).emplace_back(v[i]);
			}
		}
		else{
			int t=(c1+c2-v.size())/2;
			v1.reserve(c1);
			v2.reserve(c2);
			bool vis[505];
			memset(vis,0,sizeof(bool)*(n+1));
			for(int i=0;i<(int)v.size();++i){
				(i<c1-t?v1:v2).emplace_back(v[i]);
				vis[v[i]]=true;
			}
			vis[u1]=vis[u2]=true;
			for(int i=1;t&&i<=n;++i)if(!vis[i]){
				v1.emplace_back(i);
				v2.emplace_back(i);
				--t;
			}
		}
		work(u1,u2,v1);
		work(u1,u2,v2);
	}
	return true;
}
pair<int,vector<vector<int> > >solve(){
//	res.clear();
	for(int i=1;i<n;++i){
		vector<int>tmp;
		for(int j=1;j<n;++j)if(j!=i&&!fl[i][j]){
			tmp.emplace_back(j);
		}
		int t=tmp.size();
		if(!tmp.empty()){
			while(t>=0&&g[t]>n)--t;
			if(t==-1){
				t=tmp.size();
				while(t<=n&&g[t]>n)++t;
				for(int j=n-1;j>=1&&(int)tmp.size()<t;--j)if(j!=i&&fl[i][j]){
					tmp.emplace_back(j);
				}
				work(i,n,tmp);
			}
			else{
				while((int)tmp.size()>t)tmp.pop_back();
				work(i,n,tmp);
			}
		}
	}
	if(g[1]<=n){
		vector<int>tmp;
		for(int i=1;i<n;++i)if(!fl[n][i]){
			tmp.emplace_back(i);
		}
		tmp.clear();
		for(int i=1;i<n;++i)if(!fl[n][i]){
			tmp.emplace_back(i);
		}
		for(int i=0;i+1<(int)tmp.size();i+=2){
			work(tmp[i],tmp[i+1],std::vector<int>{n});
		}
	}
	else{
		vector<int>tmp,tmp2;
		for(int i=1;i<n;++i)if(!fl[n][i]){
			tmp.emplace_back(i);
		}
		for(int i=0;i+3<(int)tmp.size();i+=4){
			work(n,tmp[i+1],std::vector<int>{tmp[i],tmp[i+2]});
			work(n,tmp[i+2],std::vector<int>{tmp[i+1],tmp[i+3]});
		}
	}
	int cnt=0;
	for(int i=1;i<=n;++i){
		for(int j=i+1;j<=n;++j)cnt+=fl[i][j];
	}
	return make_pair(cnt,res);
}
mt19937 rnd(time(0));
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
	::n=n;
	::k=k;
    memset(fl,0,sizeof(fl));
    for(int i=0;i<m;++i){
    	fl[u[i]][v[i]]=fl[v[i]][u[i]]=true;
	}
    memcpy(fl2,fl,sizeof(fl2));
    if(k==2){
    	report(n*(n-1)/2);
		for(int i=1;i<=n;++i)for(int j=i+1;j<=n;++j)if(!fl[i][j]){
			invert(std::vector<int>{i,j});
		}
    	return;
	}
	if(k==3){
		for(int i=1;i<n;++i){
			int lst=-1;
			for(int j=i+1;j<=n;++j)if(!fl[i][j]){
				if(lst!=-1){
					flip(std::vector<int>{i,lst,j});
					lst=-1;
				}
				else lst=j;
			}
			if(lst!=-1&&lst<n){
				flip(std::vector<int>{i,lst,n});
			}
		}
		{
			int i=n;
			int lst=-1;
			for(int j=1;j<n;++j)if(!fl[i][j]){
				if(lst!=-1){
					flip(std::vector<int>{i,lst,j});
					lst=-1;
				}
				else lst=j;
			}
		}
		int cnt=0;
		for(int i=1;i<=n;++i){
			for(int j=i+1;j<=n;++j)cnt+=fl[i][j];
		}
		report(cnt);
		for(auto it:res)invert(it);
		return;
	}
	for(int i=0;i<=n;++i){
		g[i]=0x3fffffff;
		pre[i]=make_pair(-1,-1);
		pres[i].clear();
	}
	g[k-1]=1;
	for(int i=1;i<=n;++i)if(i!=k-1){
		for(int j=1;j<i;++j){
			pres[i].emplace_back(j,i-j);
		}
		for(int j=0;j<=k-1;++j){
			//t-j+(k-1)-j=i
			//t=i+2j-(k-1)
			//t+(k-1)-j<=n-2
			int t=i+j+j-(k-1);
			if(t>0&&t<=n&&t!=i&&k-1!=i&&t>=j&&t+(k-1)-j<=n-2){
				pres[i].emplace_back(t,k-1);
			}
		}
	}
	for(int d=1;d<=n;++d){
		for(int i=1;i<=n;++i)if(g[i]>d){
			for(auto it:pres[i]){
				int w=g[it.first]+g[it.second];
				if(w<g[i]){
					g[i]=w;
					pre[i]=it;
				}
			}
		}
	}
//	cerr<<"! n="<<n<<" k="<<k<<" fl="<<((k-1)*k/2%2)<<'\n';
	res.clear();
	int cnt=0;
	auto ans=res;
	for(int i=0;i<4;++i){
		auto a=solve();
		if(a.first>cnt){
			cnt=a.first;
			ans=a.second;
		}
		res.clear();
		memcpy(fl,fl2,sizeof(fl));
		vector<int>tmp;
		tmp.reserve(n);
		int t=i;
		while(t--){
			tmp.clear();
			for(int i=1;i<=n;++i)tmp.emplace_back(i);
			shuffle(tmp.begin(),tmp.end(),rnd);
			tmp.resize(k);
			flip(tmp);
		}
	}
	report(cnt);
	if((int)ans.size()<=p)for(auto it:ans)invert(it);
}
