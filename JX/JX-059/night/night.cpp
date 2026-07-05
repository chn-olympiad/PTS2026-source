#include<bits/stdc++.h>
using namespace std;
typedef vector<int> vi;
namespace BF{
	int n,m,flg;
	vi a,b;
	map<vi,pair<vi,int> > mp;
	void dfs(vi now,vi fa,int fd){
		if(mp.find(now)!=mp.end()) return ;
		mp[now]={fa,fd};
		if(now==b) return void(flg=1);
		if((int)now.size()<2) return ;
		
		vi nxt=now;int val=now[0]^now[1];
		nxt.erase(nxt.begin());nxt.erase(nxt.begin());
		nxt.push_back(val);
		dfs(nxt,now,1);
		
		if(flg) return ;
		
		nxt=now;val=now[now.size()-2]^now.back();
		nxt.pop_back();nxt.pop_back();
		nxt.insert(nxt.begin(),val);
		dfs(nxt,now,2);
	}
	vi ans;
	void get_ans(vi now){
		auto tmp=mp[now];
		vi pre=tmp.first;int dir=tmp.second;
		if(dir==0) return ;
		get_ans(pre);ans.push_back(dir);
	}
	void solve(){
		scanf("%d%d",&n,&m);
		a.clear();b.clear();mp.clear();flg=0;
		for(int i=1,v;i<=n;i++) scanf("%d",&v),a.push_back(v);
		for(int i=1,v;i<=m;i++) scanf("%d",&v),b.push_back(v);
		
		vi emp;dfs(a,emp,0);
		
		if(flg==0){printf("No\n");return ;}
		ans.clear();get_ans(b);
		printf("Yes\n");
		for(int x:ans) printf("%d ",x);
		printf("\n");
	}
}
namespace M1{
	int n,m;
	void solve(){
		scanf("%d%d",&n,&m);
		int sum=0,bv=0;
		for(int i=1,v;i<=n;i++) scanf("%d",&v),sum^=v;
		for(int i=1;i<=m;i++) scanf("%d",&bv);
		
		if(sum!=bv){printf("No\n");return ;}
		
		printf("Yes\n");
		for(int i=1;i<=n-m;i++) printf("1 ");
		printf("\n");
	}
}

int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int C,T;scanf("%d%d",&C,&T);
	while(T--){
		if(C==3) M1::solve();
		else BF::solve();
	}
	return 0;
}
