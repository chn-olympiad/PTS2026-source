#include<bits/stdc++.h>
using namespace std;
char s[205];
int calc1(int len,int S){
	if(S == 1)return 0;
	if(len < S)return len * (len - 1) / 2 + len;
	else return (len - S + 1) * (S - 1) + (S - 1) * (S - 2) / 2 + S - 1;
}
int f[3005][2],tr[3005][2],trc[3005][2],trj[3005][2];
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,t;cin >> c >> t;
	while(t--){
		int n,k;cin >> n >> k;
		for(int i = 0;i < n;i++)cin >> s[i];
		for(int i = 0;i < n;i++)s[i] -= '0';
		if(c <= 3){
			int ans = -1,alen = -1;
			for(int len = n;len <= 15;len++){
				for(int S = 0;S < 1 << len;S++){
					bool have = false;
					int num = 0;
					for(int l = 0;l < len;l++){
						for(int r = l;r < len;r++){
							if(s[r - l] == ((S >> r) & 1)){
								if(r - l + 1 == n){have = true;break;}
								num++;
							}
							else if(s[r - l] < ((S >> r) & 1))break;
							else{
								num += len - r;break;
							}
						}
					}
					if(have && num == k){
						ans = S;alen = len;break;
					}
				}
				if(ans != -1)break;
			}
			if(ans == -1)cout << "Impossible\n";
			else{
				for(int i = 0;i < alen;i++)cout << ((ans >> i) & 1);
				cout << '\n';
			}
		}
		else if(c == 4 || c == 5 || c == 6){
			for(int i = 0;i <= 2000;i++)f[i][0] = f[i][1] = 1e9 + 7;
			f[0][0] = 0;
			for(int i = 0;i <= 2000;i++){
				for(int c = 0;c <= 1;c++){
					for(int j = 1;j <= 2000;j++){
						int to = i + calc1(j,n);
						if(to <= 2000){
							int cnt = j + 1,nc = c;if(i == 0)cnt--;
							if(j >= n)nc = 1;
							if(f[to][nc] > f[i][c] + cnt){
								f[to][nc] = f[i][c] + cnt;
								tr[to][nc] = i;trj[to][nc] = j;trc[to][nc] = c;
							}
						}
					}
				}
			}
			if(f[k][1] >= 1000000)cout << "Impossible\n";
			else{
				int px = k,py = 1;
				while(px != 0){
					int tx = tr[px][py],tj = trj[px][py],ty = trc[px][py];
					for(int i = 1;i <= tj;i++)cout << 0;
					if(tx != 0)cout << 1;
					px = tx;py = ty;
				}
				cout << '\n';
			}
		}
		else cout << "Impossible\n";
	}
}