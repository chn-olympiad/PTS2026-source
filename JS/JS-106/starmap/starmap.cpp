#include <vector>
#include <bitset>
#include "starmap.h"
using namespace std;
const int N=501,
void report(int c);
void invert(vector<int>s);
void init(int c,int t){return;}

bitset<N>vis[N];
void Myinvert(vector<int>s){
	invert(s);
	for(int i:s)for(int j:s)if(i!=j)vis[i].flip(j);
}
inline void lined(const int u,const int v){vis[u].set(v),vis[v].set(u);}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
	vector<int>s;int ans=0;
	for(int i=1;i<=n;++i)vis[i].reset();
	for(int i=0;i<m;++i)lined(u[i],v[i]);
	for(int i=1;i<=n-k;++i){
		s.clear();
		for(int j=i+1;j<=n;++j)
			if(!vis[i].test(j)){
				s.push_back(j);
				if((int)s.size()==k)Myinvert(s);
			}
		if((int)s.size()*2>k)for(int j=i+1;j<=n;++j)if(vis[i].test(j)){
			s.push_back(j);
			if((int)s.size()==k){Myinvert(s);break;}
		}
	}
	for(int i=0;i<=n;++i)ans+=vis[i].count();
	report(ans>>1);
}
