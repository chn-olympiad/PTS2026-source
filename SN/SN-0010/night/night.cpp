// SN-0010 夏菁阳 西安高新第一中学 
#include<bits/stdc++.h>
#define il inline
using namespace std;

constexpr int MAXN=255;
int c,T,n,m,a[MAXN],b[MAXN];
map<deque<int>,vector<int>>mp;
deque<int>dq;
il bool chk(){
	for(int i=0;i<m;i++)
		if(dq[i]!=b[i+1])
			return 0;
	return 1;
}
il vector<int> dfs(){
	if(clock()>.6*CLOCKS_PER_SEC) return {-1};
	if((int)dq.size()==m) return chk()?vector<int>():vector<int>{-1};
	if(mp.count(dq)) return mp[dq];
	int a=dq[0],b=dq[1];
	dq.pop_front();
	dq.pop_front();
	dq.push_back(a^b);
	auto res=dfs();
	dq.pop_back();
	dq.push_front(b);
	dq.push_front(a);
	if(res.size()!=1||~res[0]){
		res.push_back(1);
		return mp[dq]=move(res);
	}
	if(dq.size()==2) return mp[dq]={-1};
	int sz=dq.size();
	a=dq[sz-2],b=dq[sz-1];
	dq.pop_back();
	dq.pop_back();
	dq.push_front(a^b);
	res=dfs();
	dq.pop_front();
	dq.push_back(a);
	dq.push_back(b);
	if(res.size()!=1||~res[0]){
		res.push_back(2);
		return mp[dq]=move(res);
	}
	return mp[dq]={-1};
}

il void sve(){
	cin>>n>>m;
	for(int i=1;i<=n;i++) cin>>a[i];
	for(int i=1;i<=m;i++) cin>>b[i];
	if(c==3){
		int ans=accumulate(a+1,a+n+1,0,bit_xor<int>());
		if(ans==b[1]){
			cout<<"Yes\n";
			for(int i=1;i<n;i++) cout<<"1 ";
			cout<<'\n';
		}else cout<<"No\n";
		return;
	}
	mp.clear();
	dq.resize(n);
	for(int i=1;i<=n;i++) dq[i-1]=a[i];
	auto res=dfs();
	if(res.size()==1&&res[0]==-1) cout<<"No\n";
	else{
		cout<<"Yes\n";
		for(auto it=res.rbegin();it!=res.rend();++it) cout<<*it<<' ';
		cout<<'\n';
	}
}

int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin.tie(nullptr)->sync_with_stdio(0);
	cin>>c>>T;
	while(T--) sve();
	return 0;
}

