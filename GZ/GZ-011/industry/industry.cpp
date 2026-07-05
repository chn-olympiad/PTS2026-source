//GZ-011 毕节七星关东辰实验学校 洪崇昊 
#include<bits/stdc++.h>
#include<iostream>
#include<vector>
using namespace std;
const int N=1e5+10;
struct Node{
	int num,sum;
};
Node node[N];
bool cmp(Node a,Node b){
	return a.sum<b.sum;
}
vector<int>tree[N];
int c,n,m,son[N],w[N];
int f(int now,int fa){
	for(int i=0;i<son[now];i++){
		if(tree[now][i]!=fa) node[now].sum+=f(tree[now][i],now);
	}
	node[now].sum++;
	return node[now].sum;
}
int during(int now,int fa,int to){
	if(now==to) return to;
	for(int i=0;i<son[now];i++){
		if(tree[now][i]!=fa) if(during(tree[now][i],now,to)) return now;
	}
	return 0;
}
int query(int s,int t,int ox,int oy,int r){
	long long ans=0;
	for(int i=1;i<=n;i++) node[i].sum=0;
	memset(w,n,0);
	if(ox){
		f(s,s);
		for(int i=1;i<=n;i++) node[i].num=i;
		sort(node+1,node+n+1,cmp);
		int level=1;
		for(int i=n;i>=1;i--){
			w[node[i].num]=level;
			if(node[i].sum>node[i-1].sum) level++;
		}
		if(oy){
			
		}
		else{
			if(w[t]<=r)
				return 1;
			else
				return 0;
		}
	}
	else{
		if(oy){
			
		}
		else{
			
		}
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c>>n;
	for(int i=1;i<n;i++){
		int u,v;
		scanf("%d%d",&u,&v);
		tree[u].push_back(v);
		son[u]++;
		tree[v].push_back(u);
		son[v]++;
	}
	cin>>m;
	while(m--){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		cout<<query(s,t,ox,oy,r)<<endl;
	}
	return 0;
}
