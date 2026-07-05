#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x = 0,f = 1;
	char c = getchar();
	while((c ^ 48) > 9){
		if(c == '-')	f = -1;
		c = getchar();
	}
	while((c ^ 48) <= 9)	x = (x<<3) + (x<<1) + (c ^ 48),c = getchar();
	return x * f;
}
const int N = 20;
int tid,T;
string a,s;
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	tid = read(),T = read();
	while(T--){
		int n,m;
		n = read(),m = read();
		cin >> s;
		int fl = 0;
		for(int k = n;k <= 15;k++){
			if(fl)	break;
			int u = (1<<k)-1;
			for(int S = 0;S <= u;S++){
				int cnt = 0,F = 0;
				a.clear();
				for(int i = 0;i < k;i++)	a += (char)((S>>i&1) ^ 48);
				for(int i = 0;i < k;i++){
					string b;
					for(int j = i;j < k;j++){
						b += a[j];
						if(b < s)	cnt++;
						if(b == s)	F = 1;
					}
				}
				if(cnt == m && F){
					cout<<a<<'\n';
					fl = 1;
					break;
				}
			}
		}
		if(!fl)	printf("Impossible\n");
	}
	fclose(stdin);
	fclose(stdout);
	return 0;
}