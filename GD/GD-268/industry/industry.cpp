#include<bits/stdc++.h>
using namespace std;
#define FILE "industry"
int n,m,c,x;
int u[100001],v[100001];
int f(int i,int j){
	if(i==x){
		if(j==x)	return 1;
		else	return 2;
	} else{
		if(i==j)	return 1;
		else if(j==x)	return 2;
		else	return 3;
	}
}
int main(){
	freopen(FILE".in","r",stdin);
	freopen(FILE".out","w",stdout);
	int c;
	cin >> c >> n;
	for(int i=1;i<n;i++){
		cin >> u[i] >> v[i];
	}
	if(u[1]==u[2] || u[1]==v[2]){
		x=u[1];
	} else{
		x=v[1];
	}
	cin >> m;
	while(m--){
		int s,t,ox,oy,r;
		cin >> s >> t >> ox >> oy >> r;
		vector<int> t1,t2;
		if(ox){
			t1.push_back(s);
			if(s!=t){
				t1.push_back(t);
			}
			if(s!=x && t!=x){
				t1.push_back(x);
			}
//			cout << "t1 siz=" << t1.size() << ".\n";
		} else{
			t1={s};
		}
		if(oy){
			t2.push_back(s);
			if(s!=t){
				t2.push_back(t);
			}
			if(s!=x && t!=x){
				t2.push_back(x);
			}
		} else{
			t2={t};
		}
		int ans=0;
		for(auto &i:t1){
			for(auto &j:t2){
//				cout << "get f(i=" << i << ", j=" << j << ")=" << f(i,j) << ".\n";
				ans+=f(i,j)<=r;
			}
		}
		cout << ans << '\n';
	}
	return 0;
}
/*
0
8
1 2
2 3
2 4
2 5
2 6
2 7
2 8
5
1 2 0 0 1
1 2 0 0 2
2 1 0 0 1
7 8 1 1 2
7 8 1 1 1
*/
