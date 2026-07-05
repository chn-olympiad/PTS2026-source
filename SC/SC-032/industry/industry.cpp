#include<bits/stdc++.h>
using namespace std;

#define ll long long
#define db double
#define i128 __int128
#define ui unsigned int 
#define ull unsigned long long
#define ui128 unsigned __int128

mt19937 rng_32(time(0));
mt19937_64 rng_64(time(0));
ull X=rng_64();
ull rng(ull x){
	x^=X;
	x^=x<<13;
	x^=x>>7;
	x^=x<<17;
	x^=X;
	return x;
}

const int N=1e5;
int n,q;
vector<int> G[N+10];
int rt;
vector<int> calc(int x,int y,int op){
	vector<int> now;
	if(op==0){
		now.push_back(x);
	}
	else{
		now.push_back(x);
		if(y!=x) now.push_back(y);
		if(x!=rt&&y!=rt&&y!=x) now.push_back(rt);
	}
	return now;
}
int sol(int x,int y){//x=root
	if(x==rt) return (y!=rt)+1;
	else if(y==x) return 1;
	else if(y==rt) return 2;
	else return 3;
}

int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0);
	int subtask;
	cin>>subtask>>n;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		G[u].push_back(v),G[v].push_back(u);
	}
	rt=0;
	for(int i=1;i<=n;i++)
		if((int)G[i].size()==n-1)
			rt=i;
	cin>>q;
	for(int i=1;i<=q;i++){
		int u,v,o_x,o_y,r;
		cin>>u>>v>>o_x>>o_y>>r;
		vector<int> now_1=calc(u,v,o_x);
		vector<int> now_2=calc(v,u,o_y);
		int ans=0;
		for(int x:now_1)
			for(int y:now_2)
				ans+=(sol(x,y)<=r);
		cout<<ans<<'\n';
	}
	return 0;
}
/*
W_init [8:36,8:40]
omg finally not 9s->0.1s.

T_C [13:10,]
emmm..
W_waht?
W_Apart [13:20,13:25]
fc industry.out industry8.ans
well 5min......
*/