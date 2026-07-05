#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,f=1;
	char ch=getchar();
	while(ch<'0'||ch>'9'){if(ch=='-') f=-1;ch=getchar();}
	while(ch>='0'&&ch<='9') x=(x<<3)+(x<<1)+(ch^48),ch=getchar();
	return x*f;
}
bool mbs;
const int maxn=270;
int fw,T,n,m,a[maxn],b[maxn],ans,rec[maxn],t[maxn];
deque<int> q;
namespace subtask1{
	inline void clear(){while(!q.empty()) q.pop_front();}
	void dfs(int len){
		vector<int> s;
		while(!q.empty()) s.push_back(q.front()),q.pop_front();
		if(len==m){
			for(int i=1;i<=m;i++) if(s[i-1]!=b[i]) return;
			ans=1;for(int i=1;i<=n-m;i++) rec[i]=t[i];return;
		}
		clear();
		t[n-len+1]=1;
		for(int i=2;i<s.size();i++) q.push_back(s[i]);
		q.push_back(s[0]^s[1]);
		dfs(len-1);
		clear(),t[n-len+1]=2;
		for(int i=0;i<s.size()-2;i++) q.push_back(s[i]);
		q.push_front(s[s.size()-2]^s[s.size()-1]);
		dfs(len-1);
	}
	inline void run(){
		clear(),ans=0;
		for(int i=1;i<=n;i++) q.push_back(a[i]);
		dfs(n);
		if(!ans) printf("No\n");
		else{
			printf("Yes\n");
			for(int i=1;i<=n-m;i++) printf("%d ",rec[i]);
			printf("\n");
		}
	}
}
inline void solve(){
	n=read(),m=read();
	for(int i=1;i<=n;i++) a[i]=read();
	for(int i=1;i<=m;i++) b[i]=read();
	if(n<=16&&m<=16) subtask1::run();
	else if(m==1){
		int val=0;
		for(int i=1;i<=n;i++) val=(val^a[i]);
		if(val!=b[1]) printf("No\n");
		else{
			printf("Yes\n");
			for(int i=1;i<=n-m;i++) cout<<1<<' ';
			cout<<'\n';
		}
	}
}
bool mbt;
int main(){
//	cerr<<(&mbs-&mbt)/1024.0/1024.0<<endl;
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	fw=read(),T=read();
	while(T--) solve();
	return 0;
}
