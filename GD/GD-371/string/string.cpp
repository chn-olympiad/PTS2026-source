#include<bits/stdc++.h>
using namespace std;
const int N = 605;
int c,T,p[N],k,a[N],n,flag = 0;
bool comp(int l,int r){
	for (int i = l,j = 1;i <= r && j <= n;i++,j++){
		if (p[i] < a[j]) return 1;
		if (p[i] > a[j]) return 0;
	}
	if (r-l+1 < n) return 1;
	return 0;
}
bool chk(int m){
//	if (m != 4 || p[1] != 0 || p[2] != 1 || p[3] != 0 || p[4] != 1) return 0;
	int f = 0;
	for (int i = 1;i <= m;i++){
		int j = i + n - 1;
		if (j > m) break;
		int ff = 1;
		for (int k = i,l = 1;k <= j;k++,l++){
			if (p[k] != a[l]){
				ff = 0;
				break;
			}
		}
		f |= ff;
	}
//	cout << f << endl;
	if (f == 0) return 0;
	int cnt = 0;
	for (int i = 1;i <= m;i++){
		for (int j = i;j <= m;j++){
			cnt += comp(i,j);
		}
	}
//	cout << cnt << endl;
	return cnt == k;
}
void dfs(int x,int lim){
	if (flag) return ;
	if (x > lim){
//		for (int i = 1;i <= lim;i++){
//			cout<<p[i];
//		}cout<<endl;
//		cout << chk(lim) << endl;
		flag |= chk(lim);
		return ;
	}
	if (flag) return ;
	p[x] = 0;
	dfs(x + 1,lim);
	if (flag) return ;
	p[x] = 1;
	dfs(x + 1,lim);
}
string s;
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&c,&T);
	while (T--){
		scanf("%d%d",&n,&k);
		for (int i = 1;i <= n;i++){
			scanf("%1d",&a[i]);
		}
		flag = 0;
		for (int i = n;i <= 15;i++){
			dfs(1,i);
			if (flag){
				for (int j = 1;j <= i;j++){
					cout << p[j];
				}cout<<'\n';
				break;
			}
		}
		if (!flag) cout << "Impossible\n";
	}
	return 0;
}



