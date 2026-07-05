#include<bits/stdc++.h>
#include<iostream>
using namespace std;
const int N = 5052;
struct trees{
	vector<int> s_id;
	int s_num,f_id,deep,all_s;
}tree[N];
struct roads{
	int u, v;
	bool use;
}road[N];
int z(int aaa,int bbb){
	if(aaa % bbb != 0){
		return z(bbb,aaa%bbb);
	}
	return bbb;
}
trees trees_empty_clear;
roads roads_empty_clear;
bool vis[N];//yi3 jin1 cheng2 wei2 zi3 jie2 dian4
void add(int u, int v){
	tree[u].s_id.push_back(v);
	tree[u].s_num++;
	tree[v].f_id = u;
	tree[v].deep = tree[u].deep + 1;
	vis[v] = true;
}
long long ans1,ans2;
int q(int r){
	vector<int> sss;
	int all = 0;
	for(int i = 0; i < tree[r].s_num; i ++){
		sss.push_back
	}
	
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--){
		int n;
		cin>>n;
		for(int i = 0; i <= N-26; i++){
			tree[i] = trees_empty_clear;
			vis[i] = false;
			road[i] = roads_empty_clear;
			
		}//chu1 shi3 hua4
		vis[1] = true;
		tree[1].f_id = 0;
		tree[1].deep = 1;
		for(int i = 1; i <= n-1; i++){
			cin>>road[i].u>>road[i].v;
			road[i].use = false;
		}
		int make_num = 0;//use to make the tree
		while(make_num < n-1){
			for(int i = 1; i <= n-1; i++){
				if(road[i].use){
					continue;
				}
				int u = road[i].u,v = road[i].v;
				if(vis[u]){
					add(u,v);
					road[i].use = true;
					make_num++;
				}else if (vis[v]){
					add(v,u);
					road[i].use = true;
					make_num++;
				}
			} 
		}//O(n^2),n<=5000,OK
		//had been maken
		//for(int i = 1; i <= n; i++){
		//	cout<<i<<':'<<endl;
		//	for(int i = 0;i < tree[i].s_id.size(); i++){
		//		cout<<tree[i].s_id[i]<<" ";
		//	}
		//	cout<<endl<<s_num<<" "<<f_id<<" "<<deep<<" "<<endl;
		//}
		
	}
	return 0;
}
