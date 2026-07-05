#include<iostream>
#include<cstdio>
#include<cstring>
#define MOD 998244353
#define N 100010
using namespace std;
long long head[N],ver[N],Next[N],tot=-1;
void add(long long x,long long y){
	ver[++tot]=y;
	Next[tot]=head[x];
	head[x]=tot;
}
long long inv[N],n,dep[N],ans[N],total;
void init(long long k,long long fa){
	dep[k]=1;
	for(int i=head[k];i!=-1;i=Next[i]){
		if(ver[i]!=fa){
			init(ver[i],k);		
		}
	}
	for(int i=head[k];i!=-1;i=Next[i]){
		if(ver[i]!=fa){
			dep[k]=dep[ver[i]]+1;
			break;
		}
	}
}
void dfs(long long k,long long fa){
	long long sum=0;
	for(int i=head[k];i!=-1;i=Next[i]){
		if(ver[i]!=fa){
			sum=(sum+dep[ver[i]])%MOD;
		}
	}
	for(int i=head[k];i!=-1;i=Next[i]){
		if(ver[i]!=fa){
			ans[ver[i]]=dep[ver[i]]*inv[sum]%MOD*ans[k]%MOD;
			ans[ver[i]]=(ans[ver[i]]+(sum-dep[ver[i]]+MOD)%MOD*inv[sum]%MOD*(ans[k]+1)%MOD)%MOD;
			total=(total+ans[ver[i]])%MOD;
			dfs(ver[i],k);
		}
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	inv[1]=1;
	for(int i=2;i<=100000;++i){
		inv[i]=(MOD/i)*inv[MOD%i]%MOD;
	}
	for(int i=2;i<=100000;++i){
		if(inv[i]*i%MOD==MOD-1){
			++inv[i];
		}
	}
	long long t;
	cin>>t>>t;
	while(t--){
		memset(head,-1,sizeof(head));
		total=0;
		cin>>n;
		for(int i=1;i<n;++i){
			long long x,y;
			cin>>x>>y;
			add(x,y);
			add(y,x);
		}
		ans[1]=0;
		init(1,0);
		dfs(1,0);
		cout<<total<<endl;
	}
	fclose(stdin);
	fclose(stdout);
	return 0;
}
