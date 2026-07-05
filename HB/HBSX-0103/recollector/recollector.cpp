#include<bits/stdc++.h>
using namespace std;
int book[5005][5005];
pair<long long,long long> las[5005];
long long all[5005];
int vis[5005];
int deep[5005];
long long anfm,anfz;
int t;
int n;
const int N=998244353;
long long gcd(long long x,long long y){
	if(x==0)
	return y;
	if(y==0)
	return x;
	return gcd(y,x%y);
}
void dfs(int now){
	int mx=0;
	for(int i=1;i<=book[now][0];i++){
		if(vis[book[now][i]])
		continue;
		vis[book[now][i]]=true;
		dfs(book[now][i]);
		all[now]+=deep[book[now][i]];
		if(deep[book[now][i]]>deep[book[now][mx]]||mx==0)
		mx=i;
		vis[book[now][i]]=false;
	}
	deep[now]=deep[book[now][mx]]+1;
}
void out(int now,int cnt,long long fm,long long fz,long long lc){
	fm%=N;
	fz%=N;
	las[now].first=fm;
	las[now].second=fz;
	for(int i=1;i<=book[now][0];i++){
		long long ufm=lc;
		long long ufz=deep[book[now][i]];
		long long l=fm*ufm;
		l%=N;
		long long r=fz*ufm+fm*ufz;
		r%=N;
		long long cost=gcd(l,r);
		l/=cost;
		r/=cost;
		for(int j=1;j<=book[now][0];j++){
			if(vis[book[now][j]])
			continue;
			vis[book[now][j]]=true;
			out(book[now][j],cnt+bool(j!=i),l,r,all[book[now][j]]);
			vis[book[now][j]]=false;
		}
	}
}
int main(){
freopen("recollector.in","r",stdin);
freopen("recollector.out","w",stdout);
	cin>>t;
	cin>>t;
	while(t--){
		anfz=0;
		anfm=1;
		memset(book,0,sizeof(book));
		memset(deep,0,sizeof(deep));
		cin>>n;
		for(int i=1;i<n;i++){
			int a,b;
			cin>>a>>b;
			book[a][++book[a][0]]=b;
			book[b][++book[b][0]]=a;
		}
		memset(vis,false,sizeof(vis));
		vis[1]=true;
		dfs(1);
		memset(vis,false,sizeof(vis));
		vis[1]=true;
		out(1,0,1,0,all[1]);
		for(int i=1;i<=n;i++){
			anfz=anfz*las[i].first+las[i].second*anfm;
			anfz%=N;
			anfm*=las[i].first;
			anfm%=N;
			long long p=gcd(anfz,anfm);
			anfm/=p;
			anfz/=p;
		}
		long long ans=anfz/anfm;
		ans*=N;
		ans-=anfz;
		ans/=anfm;
		ans%=N;
		cout<<ans<<endl;
	}
	return 0;
}
