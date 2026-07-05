#include<bits/stdc++.h>
using namespace std;
vector<int>a[(int)1e5];
struct pr{
	vector<pr>a;
	bool operator< (const pr b)const{
		for(int i=0;i<min(a.size(),b.a.size());i++){
			if(a[i]<b.a[i])return 1;
			if(b.a[i]<a[i])return 0;
		}
		return a.size()<b.a.size();
	}
	bool operator> (const pr b)const{
		for(int i=0;i<min(a.size(),b.a.size());i++){
			if(a[i]>b.a[i])return 1;
			if(b.a[i]>a[i])return 0;
		}
		return a.size()>b.a.size();
	}
	bool operator== (const pr b)const{
		for(int i=0;i<min(a.size(),b.a.size());i++){
			if(!(a[i]==b.a[i]))return 0;
		}
		return a.size()==b.a.size();
	}
}tree[(int)1e5],subt[(int)1e5];
void dfs(int x,int f=0){
	pr null;
	tree[x]=null;
	subt[x]=null;
	for(auto i:a[x]){
		if(i!=f){
			dfs(i,x);
			for(auto j:subt[i].a)subt[x].a.push_back(j);
		}
	}sort(subt[x].a.begin(),subt[x].a.end());reverse(subt[x].a.begin(),subt[x].a.end());
	for(auto i:subt[x].a)tree[x].a.push_back(i);
	subt[x].a.push_back(tree[x]);
	sort(subt[x].a.begin(),subt[x].a.end());reverse(subt[x].a.begin(),subt[x].a.end());
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c,n;
	cin>>c>>n;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		a[u].push_back(v);
		a[v].push_back(u);
	}
	int m;
	cin>>m;
	while(m--){
		int s,t,o1,o2,r;
		cin>>s>>t>>o1>>o2>>r;
		if(o1){
			while(1)cout<<"我不会！";
			return 114514+1919810+998244353+1e9+7;
		}
		dfs(s);
		if(o2){
			while(1)cout<<"我不会！";
			return 114514+1919810+998244353+1e9+7;
		}
		else{
			pr a=tree[t];
			sort(tree+1,tree+n+1);
			reverse(tree+1,tree+n+1);
			int l=1,rr=n;
			while(l<rr){
				int mid=l+rr+1>>1;
				if(tree[mid]>a)l=mid;
				else rr=mid-1;
			} 
			l++;
			cout<<(l<=r)<<'\n';
		}
	}
	return 0;
}
