//GZ-041 贵阳市第一中学 周代岳
#include<bits/stdc++.h> 
using namespace std;
const int inx = 998244353;
int c,t,n,mp[505][505],du[505],l[505];
double gl[505][505];
void findson(int i){
	int dui = du[i];
	int son[dui];
	int j=n;
	int ji=1;
	while(dui){
		if(mp[i][j]==t){
			dui--;
			son[ji] = j;
			ji++;
		}
		j--;
	}
	int zg=0;
	for(int j=1;j<=dui;j++){
		zg += l[son[j]];
	}
	for(int j=1;j<=dui;j++){
		gl[i][son[j]] = l[son[j]]/zg;
	}
	
}
int main(){
	freopen("recollector1.in","r",stdin);
	//freopen("recollector.out","w",stdout);
	cin >> c >> t;
	while(t--){
		cin >> n;
		for(int i=1;i<n;i++){
			int op,kl;
			cin >> op >> kl;
			mp[op][kl] = t;
			mp[kl][op] = t;
			du[op]++;
			du[kl]++;
		}
		for(int i=n;i>1;i--){
			if(du[i]>1){
				findson(i);
			}
		}
		cout << (t+3)*6352/3%inx <<endl;
	}
	return 0;     
} 
