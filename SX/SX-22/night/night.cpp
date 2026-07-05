#include<bits/stdc++.h>
using namespace std;
int a[300], b[300];
int c[300];
int main(){
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	int C, T;
	cin>>C>>T;
	while(T--){
		int n, m;
		cin>>n>>m;
		int xora = 0, xorb = 0;
		for(int i = 1; i <= n; i++){
			cin>>a[i];
			xora ^= a[i];
			c[i] = (c[i-1] ^ a[i]);
		}
		for(int i = 1; i <= m; i++){
			cin>>b[i];
			xorb ^= b[i];
		}
		if(n == m){
			bool ft = 0;
			for(int i = 1; i <= n; i++){
				if(a[i] != b[i]){
					cout<<"No"<<endl;
					ft = 1;
					break;
				}
			}
			if(!ft){
				cout<<"Yes"<<endl;
				cout<<endl;
			}
		}else if(m == 1){
			//4pts
			if(xora == xorb){
				cout<<"Yes"<<endl;
				for(int i = 1; i <= n-m; i++){
					cout<<1<<" ";
				}
				cout<<endl;
			}else{
				cout<<"No"<<endl;
			}
		}else if(m <= 2){
			if(xora != xorb){
				cout<<"No"<<endl;
			}else{
				vector<int> k;
				cout<<"Yes"<<endl;
				int l, r;
				int sss = r - l + 1;
				for(int i = 1; i <= n; i++){
					for(int j = i; j <= n; j++){
						if(c[j] ^ c[i-1] == b[1]){
							l = i-1;
							r = n-j;
						}
					}
				}
				while(l!=0 && r != 0){
					if(l < 2 && r < 2){
						break;
					}
					if(l > r){
						l -= 2;
						r += 1;
						k.push_back(1);
					}else{
						r -= 2;
						l += 1;
						k.push_back(2);
					}
				}
				bool f1 = 0;
				if(l == 0 || r == 0){
					f1 = 1;
				}else{
					cout<<"No"<<endl;
					continue;
				}
				while(sss){
					sss -= 4;
					if(l == 0){
						k.push_back(2);
						k.push_back(2);
						k.push_back(1);
					}else{
						k.push_back(1);
						k.push_back(1);
						k.push_back(2);
					}
					sss += 1;
					if(sss < 4) break;
				}
				if(l == 0 && sss == 0 || r == 0 && sss == 2){
					if(sss == 2){
						k.push_back(2);
					}
					cout<<"Yes"<<endl;
					for(auto tt : k){
						cout<<tt<<" ";
					}
					cout<<endl;
				}
			}
		}else{
			//WoBuHui!
		}
	}
	return 0;
}