#include<bits/stdc++.h>
using namespace std;
int c;
int n,m;
int du[100005];
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin >> c;
	cin >> n;
	for(int i = 1,u,v;i < n;i ++){
		cin >> u >> v;
		du[u] ++;
		du[v] ++;
	}
	cin >> m;
	for(int i = 1,s,t,ox,oy,r;i <= m;i ++){
		cin >> s >> t >> ox >> oy >> r;
		int pm,ans = 0;
		if(du[s] != 1){
			if(ox == 0 && oy == 0){
				if(r > 1)ans ++;
			}
			if(ox == 1 && oy == 0){
				if(r > 1)ans ++;
				ans ++;
			}
			if(ox == 0 && oy == 1){
				if(r > 1)ans ++;
				ans ++;
			}
			if(ox == 1 && oy == 1){
				if(r > 1)ans += 2;
				ans += 2;
			}
		}
		else{
			if(du[t] != 1){
				if(ox == 0 && oy == 0){
					if(r > 1)ans ++;
				}
				if(ox == 1 && oy == 0){
					if(r > 1)ans ++;
					ans ++;
				}
				if(ox == 0 && oy == 1){
					if(r > 1)ans ++;
					ans ++;
				}
				if(ox == 1 && oy == 1){
					if(r > 1)ans += 2;
					ans += 2;
				}
			}
			else{
				if(ox == 0 && oy == 0){
					if(r > 2)ans ++;
				}
				if(ox == 1 && oy == 0){
					if(r > 2)ans ++;
					if(r > 1)ans ++;
					ans ++;
				}
				if(ox == 0 && oy == 1){
					if(r > 2)ans ++;
					if(r > 1)ans ++;
					ans ++;
				}
				if(ox == 1 && oy == 1){
					if(r > 2)ans += 2;
					if(r > 1)ans += 4;
					ans += 3;
				}
			}
		}
		cout << ans << endl;
	}
}
