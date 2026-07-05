#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
vector<int> record;
bool used[510];
map<int,set<int>> roads;

void init(int c,int t){
	
}


void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v){
	record.clear();
	memset(used,0,sizeof(used));
	roads.clear();
	for (int i=0;i<m;i++){
		roads[u[i]].insert(v[i]);
		roads[v[i]].insert(u[i]);
	}
	int cnt=m;
	for (int i=1;i<=n;i++){
		if (roads[i].empty()){
			used[i]=true;
			cnt+=record.size();
			record.push_back(i);
		}
	}
	while (true){
		if (record.size()==n){
			break;
		}
		int temp_cnt=record.size();
		int temp1=0x3f3f3f3f,temp2;
		for (int i=1;i<=n;i++){
			if (used[i]==true){
				continue;
			}
			int temp=0;
			for (auto it:record){
				cout<<it<<endl;
				if (roads[i].find(it)!=roads[i].end()){
					temp++;
				}
			}
			cout<<i<<" "<<temp<<endl;
			if ((temp<temp1) or (temp==temp1 and roads[temp].size()<roads[temp2].size())){
				temp1=temp;
				temp2=i;
			}
		}
		used[temp2]=true;
		cout<<temp1<<" "<<temp2<<endl;
		temp_cnt-=temp1*2;
		if (temp_cnt<=0){
			break;
		}
		else{
			record.push_back(temp2);
			cnt+=temp_cnt;
			cout<<cnt<<":"<<temp_cnt<<endl;
		}
	}
	report(cnt);
//	cout<<cnt<<" ";
}

