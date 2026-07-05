#include<bits/stdc++.h>
#define FILE "night"
using namespace std;
int n,m;
vector<int> a,b;
vector<int> path;
bool dfs(vector<int> &x){
	if(x.size()==b.size()){
		return x==b;
	}
	{
		path.push_back(2);
		auto tmp=x;
		int tval=tmp.back()^tmp[tmp.size()-2];
		tmp.pop_back();
		tmp.pop_back();
		tmp.insert(tmp.begin(),tval);
		if(dfs(tmp))	return true;
		path.pop_back();
	}
	path.push_back(1);
	{
		int tval=x[0]^x[1];
		x.erase(x.begin(),x.begin()+2);
		x.push_back(tval);
	}
	if(dfs(x))	return true;
	path.pop_back();
	return false;
}
int main(){
	freopen(FILE".in","r",stdin);
	freopen(FILE".out","w",stdout);
	int c,T;
	cin >> c >> T;
	while(T--){
		a.clear();
		b.clear();
		cin >> n >> m;
		int xorr=0;
		for(int i=1,p;i<=n;i++){
			cin >> p;
			a.push_back(p);
			xorr^=p;
		}
		for(int i=1,p;i<=m;i++){
			cin >> p;
			b.push_back(p);
			xorr^=p;
		}
		if(xorr){
			cout << "No\n";
			continue;
		}
		if(m==1){
			cout << "Yes\n";
			continue;
		}
		path.clear();
		if(dfs(a)){
			cout << "Yes\n";
			for(auto &sth:path){
				cout << sth << ' ';
			}
			cout << '\n';
		} else{
			cout << "No\n";
		}
	}
	return 0;
}

