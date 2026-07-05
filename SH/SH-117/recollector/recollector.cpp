#include<fstream>
#include<cstring>
#include<vector>
std::ifstream fin("recollector1.in");
std::ofstream fout("recollector.out");
using ll=long long;
using vi=std::vector<int>;
constexpr int maxn=2.5e7;
constexpr ll mod=998244353;
int c,T,n,hd[5001],to[10002],v[10002],fa[5001],sz[5001],d[5001],inv[5001],ans;
void add_edge(int i);
vi dfs2(int i);
ll fpow(int x,int a);
struct node{
	int st,ed,eds;
};
int main(){
	fin>>c>>T;
	if(c==6||c==7){
		while(T--) fout<<"0\n";
		return 0;
	}
	inv[1]=1;
	for(int i=2;i<=5000;++i){
		inv[i]=mod-(mod/i)*inv[mod%i]%mod;
		//fout<<i<<' '<<inv[i]<<'\n';
	}
	while(T--){
		fin>>n;
		memset(hd,0,sizeof(hd));
		for(int i=1;i<n;++i){
			fin>>v[i*2]>>v[i*2+1];
			add_edge(i*2),add_edge(i*2+1);
		}
		dfs2(1);
		fout<<ans<<'\n';
		ans=0;
	}
	return 0;
}
void add_edge(int i){
	to[i]=hd[v[i^1]];
	hd[v[i^1]]=i;
}
vi dfs2(int i){
	if(hd[i]==fa[i]&&!to[hd[i]]){
		sz[i]=d[i]=1;
		return {1};
	}
	int sumd=0;
	std::vector<vi> ress,ressl;
	for(int j=hd[i];j;j=to[j]){
		if(j==fa[i]) continue;
		fa[v[j]]=j^1;
		ress.push_back(dfs2(v[j]));
		sumd+=d[v[j]];
		d[i]=std::max(d[i],d[v[j]]+1);
		sz[i]+=sz[v[j]];
		if(ressl.empty()){
			ressl.push_back({1});
			continue;
		}
		int idx=0;
		vi nwress(sumd-d[v[j]]+1);
		for(int k:ressl[ressl.size()-1]){
			//fout<<i<<' '<<j<<' '<<v[j]<<' '<<k<<'\n';
			if(k){
				int idx2=0;
				for(int k2:ress[ressl.size()-1]){
                    //fout<<i<<' '<<j<<' '<<v[j]<<' '<<k<<' '<<k2<<'\n';
					if(k2) nwress[idx+idx2+1]=(nwress[idx+idx2+1]+ll(k2)*k)%mod;
					++idx2;
				}
			}
			++idx;
		}
		ressl.push_back(nwress);
	}
	for(int i=0;i<ress.size();++i){
		for(int j:ressl[i]) fout<<j<<' ';
		fout<<"is"<<i<<'\n';
	}
	vi anss(d[i]);
	std::vector<vi> ressr(ress.size());
	ressr[ress.size()-1]={1};
	for(int j=ress.size()-2;j>=0;--j){
		ressr[j].resize(ressr[j+1].size()+ress[j+1].size());
		int idx=0;
		for(int k:ressr[j+1]){
			if(k){
				int idx2=0;
				for(int k2:ress[j+1]){
					if(k2) ressr[j][idx+idx2+1]=(ressr[j][idx+idx2+1]+ll(k2)*k)%mod;
					++idx2;
				}
			}
			++idx;
		}
	}
	/*
	FFT
	*/
	for(int j=0,jj=hd[i];j<ress.size();++j,jj=to[jj]){
		if(jj==fa[i]) jj=to[jj];
		vi realress(ressl[j].size()+ressr[j].size()-1);
		int idx=0;
		for(int k:ressl[j]){
			if(k){
				int idx2=0;
				for(int k2:ressr[j]){
					if(k2) realress[idx+idx2]=(realress[idx+idx2]+ll(k2)*k)%mod;
					++idx2;
				}
			}
			++idx;
		}
		idx=0;
		for(int k:ress[j]){
            if(k){
                int idx2=0;
                for(int k2:realress){
                	if(k2){
                    	int pp=(idx2+1ll)*k%mod*k2%mod*inv[idx+idx2+1]%mod;
                    	ans=(ans+ll(sz[i]-sz[v[jj]])*pp)%mod;
                    	anss[idx2+1]+=pp;
                    	//fout<<pp<<' '<<ans<<' '<<anss[idx2+1]<<'\n';
                    	if(anss[idx2+1]>=mod) anss[idx2+1]-=mod;
                    }
                    ++idx2;
                }
            }
			++idx;
		}
	}
	//fout<<i<<' '<<ans<<'\n';
	return anss;
}
ll fpow(ll x,int a){
	ll res=1;
	for(;a;a>>=1){
		if(a&1) res=res*x%mod;
		x=x*x%mod;
	}
	return res;
}
