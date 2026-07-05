#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=1e5+6;
inline int read(){
	int x=0,f=1;
	char c=getchar();
	while(c<'0' || c>'9'){
		if(c=='-')
			f=-1;
		c=getchar();
	}
	while(c>='0' && c<='9'){
		x=x*10+c-'0';
		c=getchar();
	}
	return x*f;
}
struct Node{
	int id,x;
	bool operator < (const Node &A){
		return x>A.x;
	}
}num[N];
int c,n,siz[N],f[N];
vector<int> edge[N],ans;
inline void dfs(int x,int father){
	siz[x]=1; 
	for(auto y:edge[x]){
		if(y==father) continue;
		dfs(y,x);
		siz[x]+=siz[y];
	}
}
inline bool get(int x,int father,int t){
	if(x==t) return true;
	for(auto y:edge[x]){
		if(y==father) continue;
		ans.push_back(y);
		if(get(y,x,t)) return true;
		ans.pop_back();
	}
	return false;
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	c=read(),n=read();
	for(int i=1;i<n;i++){
		int x=read(),y=read();
		edge[x].push_back(y);
		edge[y].push_back(x);
	}
	int q=read();
	while(q--){
		memset(siz,0,sizeof(siz));
		memset(f,0,sizeof(f));
		ans.clear();
		int s=read(),t=read(),ox=read(),oy=read(),r=read();
		if(!ox){
			dfs(s,0);
			for(int i=1;i<=n;i++){
				num[i].x=siz[i];
				num[i].id=i;
			}
			sort(num+1,num+n+1);
			int idx=0,last=0;
			for(int i=1;i<=n;i++){
				if(num[i].x!=last){
					last=num[i].x;
					f[num[i].id]=++idx;
				}
				else f[num[i].id]=idx;
			}
			if(!oy){
				if(f[t]<=r) puts("1");
				else puts("0");
			}
			else{
				if(!get(s,0,t)) puts("0");
				else{
					int sum=0;
					ans.push_back(s);
					for(int i=0;i<ans.size();i++)
						if(f[ans[i]]<=r) sum++;
					printf("%lld\n",sum);	
				}
			}
		}
		else{
			if(!get(s,0,t)) puts("0");
			else{
				ans.push_back(s);
				int sum=0;
				if(!oy){
					for(int k=0;k<ans.size();k++){
						memset(siz,0,sizeof(siz));
						memset(f,0,sizeof(f));
						dfs(ans[k],0);
						for(int i=1;i<=n;i++){
							num[i].x=siz[i];
							num[i].id=i;
						}
						sort(num+1,num+n+1);
						int idx=0,last=0;
						for(int i=1;i<=n;i++){
							if(num[i].x!=last){
								last=num[i].x;
								f[num[i].id]=++idx;
							}
							else f[num[i].id]=idx;
						}	
						if(f[t]<=r) sum++;		
					}	
					printf("%lld\n",sum);
				}
				else{
					for(int k=0;k<ans.size();k++){
						memset(siz,0,sizeof(siz));
						memset(f,0,sizeof(f));
						dfs(ans[k],0);
						for(int i=1;i<=n;i++){
							num[i].x=siz[i];
							num[i].id=i;
						}
						sort(num+1,num+n+1);
						int idx=0,last=0;
						for(int i=1;i<=n;i++){
							if(num[i].x!=last){
								last=num[i].x;
								f[num[i].id]=++idx;
							}
							else f[num[i].id]=idx;
						}	
						for(int j=0;j<ans.size();j++)
							if(f[ans[j]]<=r) sum++;	
					}	
					printf("%lld\n",sum);
				}
			}
		}
	}
	return 0;
}
