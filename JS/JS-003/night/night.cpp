#include<bits/stdc++.h>
using namespace std;
int cid,t;
int n,m;
int a[255],b[255];
int c[405],l,r;
//bool vis[255][255][2];
bool can[255][255][2];
int pre[255];
void brute(){
	for(int i = 0;i<(1<<n-m);i++){
		l = n,r = 2*n-1;
	//	for(int i = 0;i<=3*n;i++)s[i].reset();
		for(int i = l;i<=r;i++)c[i] = a[i-l+1];
		for(int j = 0;j<n-m;j++){
			if(!(i>>j&1)){
				c[++r] = c[l]^c[l+1];
				l+=2;
			}else{
				c[--l] = c[r]^c[r-1];
				r-=2;
			}
		//	cout <<" >> " << l << " " << r << endl;
		}
		bool ok = 1;
		for(int i = l;i<=r;i++)if(c[i]!=b[i-l+1])ok = 0;
		//cout
	//		assert(r-l+1==m);
	//	for(int i = l;i<=r;i++)cout << c[i] << " ";cout << endl;
	//	for(int i = l;i<=r;i++)cout << b[i-l+1] << " ";cout << endl;
	//	cout << ok << endl;
		if(ok){
			cout << "Yes " << '\n';
			for(int j = 0;j<n-m;j++){
				cout << ((i>>j&1)+1);
				if(j!=n-m-1)cout << " ";
			}
			cout << '\n';
			return;
		}
		
	}
	/*
	queue<pair<pair<int,int>,int> >q;
	q.push({{1,0},0});can[1][0][0] = 1;
	q.push({{0,1},1});can[0][1][1] = 1;
	while(!q.empty()){
		auto e = q.front();q.pop();
		int x = e.first.first,y = e.first.second,tp = e.second;
		if(tp == 0){
			if(x+y+1<=n and !can[x+1][y][1]){
				q.push({{x+1,y},1});
				can[x+1][y][1] = 1;
			}
			if(x+y+2<=n and !can[x][y+2][1]){
				q.push({{x,y+2},1});
				can[x][y+2][1] = 1;
			}
		}else{
			if(x+y+1<=n and !can[x][y+1][0]){
				q.push({{x,y+1},0});
				can[x][y+1][0] = 1;
			}
			if(x+y+2<=n and !can[x+2][y][0]){
				q.push({{x+2,y},0});
				can[x+2][y][0] = 1;
			}
		}
	}
	*/
	/*
	if(n%3 == 0){

	}
	for(int i = 0;i<=n;i++)for(int j= 0;j<i;j++)vis[i][j][0] = vis[j][i][0];
	for(int i = 0;i<=n;i++){
		for(int j = i;j<=n;j++){
			cout << vis[i][j][0] << " "; 
		}
		cout << endl;
	}
	cout << endl;
		for(int i = 0;i<=n;i++){
		for(int j = i;j<=n;j++){
			cout << can[i][j][0] << " "; 
		}
		cout << endl;
	}
	for(int i = 0;i<=n;i++)for(int j = i;j<=n;j++){
		cout <<" >> " << i << " " << j << " " << can[i][j][0] << " " << vis[i][j][0] << endl;
		assert(can[i][j][0]==vis[i][j][0]);
		//assert(can[i][j][1]==vis[i][j][1]);
	}
	*/
	cout << "No" << '\n';
	return;
}
void solve(int id){
	cin >> n >> m;
	for(int i = 1;i<=n;i++)cin >> a[i];
	for(int i = 1;i<=m;i++)cin >> b[i];
	if(n<=16 and m<=16){
		brute();
		return;
	}
	if(m==1){
		int sum = 0;for(int i = 1;i<=n;i++)sum^=a[i];
		if(sum!=b[1]){
			cout << "No" << '\n';
			return;
		}else{
			cout << "Yes" << '\n';
			for(int i = 1;i<=n-m;i++){
				cout << 1;
				if(i!=n-m)cout << " ";
			}
			cout << '\n';
		}
		return;
	}
	if(m == 2){
		int sum1 = 0,sum2 =0 ;
		for(int i = 1;i<=n;i++)sum1^=a[i];
		for(int i = 1;i<=m;i++)sum2^=b[i];
		if(sum1!=sum2){cout << "No" << '\n';return;}
		//cout << 111 << endl;
		can[2][3][0] = can[3][3][0] = 1;
		for(int i = 2;i<=n;i++){
			for(int j = 2;j<=n;j++){
				if(i>=3 and can[i-3][j][0])can[i][j][0] = 1;
				if(j>=3 and can[i][j-3][0])can[i][j][0] = 1;
			}
		}
		for(int i = 1;i<=n;i++)pre[i] = pre[i-1]^a[i];
		for(int l = 1;l<=n;l++){
			for(int r = l;r<=n;r++){
				if(can[l][r][0] and (pre[r]^pre[l-1])==b[1]){
					cout << "Yes" << '\n';
					for(int j = 0;j<n-m;j++){
						cout << 1;
						if(j!=n-m-1)cout << ' ';
					}
					cout << endl;
					return;
				}
			}
		}
		reverse(a+1,a+1+n),reverse(b+1,b+1+m);
		for(int i = 1;i<=n;i++)pre[i] = pre[i-1]^a[i];
		for(int l = 1;l<=n;l++){
			for(int r = l;r<=n;r++){
				if(can[l][r][0] and (pre[r]^pre[l-1])==b[1]){
					cout << "Yes" << '\n';
					for(int j = 0;j<n-m;j++){
						cout << 1;
						if(j!=n-m-1)cout << ' ';
					}
					cout << endl;
					return;
				}
			}
		}
		cout << "No" << '\n';
		return;
	}
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin >> cid >> t;
	//cid = 0,t = 1;
	for(int i = 1;i<=t;i++)solve(i);
	return 0;
}/*
g++ night.cpp -std=gnuc++14 -fsanitize=address,undefined
*/