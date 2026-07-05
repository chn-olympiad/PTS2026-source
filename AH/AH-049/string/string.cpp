#include<iostream>
#include<cstdio>
using namespace std;
int n,k,ans;
char C[300];
bool re;
string s,anst;
void dfs(int cur,int en){
	if(re) return;
	if(cur == en+1){
		string t = s;
		for(int l = 0;l<=en;l++){
			string tt = t;
			for(int r = l+1;r<=en;r++){
				tt = tt+C[r];
			} 
			int sum = 0,m = n+en;
			for(int l=0;l<m;l++){
				for(int r=l;r<m;r++){
					int ok = 0,ss = 0;
					for(int i=l;i<=min(r,l+n-1);i++){
						if(tt[i] > s[i-l]){
							ok = 1;
							break;
						}else if(tt[i] == s[i-l]){
							ss++;
						}
					}
					if(ok == 0&&ss<n) sum++;
				}
			}
			if(sum == k){
				anst = tt;
				re = true;
				return;
			}
			t = C[l+1] + t;
		}
		return;
	}
	C[cur] = '0';
	dfs(cur+1,en);
	C[cur] = '1';
	dfs(cur+1,en);
}
int main(){
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	int c,T;
	cin >> c >> T;
	while(T--){
		ans = 0;
		cin >> n >> k >> s;
		for(int l=0;l<n;l++){
			for(int r=l;r<n;r++){
				int ok = 0,ss = 0;
				for(int i=l;i<=r;i++){
					if(s[i] > s[i-l]){
						ok = 1;
						break;
					}else if(s[i] == s[i-l]){
						ss++;
					}
				}
				if(!ok&&ss<n) ans++;
			}
		}
		if(ans > k) {printf("Impossible\n");continue;}
		if(ans == k) {cout << s << "\n";continue;}
		re = false;
		int res = 15-n;
		for(int i=1;i<=res;i++){
			dfs(1,i);
		}
		if(re) cout<<anst<<"\n";
		else printf("Impossible\n");
	}
	return 0;
}
