#include <iostream>
#include <vector>
#include <queue>
using namespace std;
const int N=250+5;
int id;
int a[N],b[N];vector<int> v,v2,v3;
int op[N],pop;bool flg=0;
int l[N],r[N];
void dfs(vector<int> w){
//	cout<<w.size()<<"\n";
//	for (int &v:w) cout<<v<<" ";cout<<"\n";
	if (w.size()==v.size()){
		if (v==w){
			flg=1;
		}
		return;
	}
	op[++pop]=1;
	v2=w;
	v2.erase(v2.begin(),v2.begin()+2);
	v2.emplace_back(w[0]^w[1]);
	dfs(v2);
	if (flg) return;
	v2=w;
	v2.pop_back(),v2.pop_back();
	v2.emplace(v2.begin(),w[w.size()-1]^w[w.size()-2]);
	op[pop]=2;
	dfs(v2);
	if (flg) return;
	--pop;
}
void solve(){
	v.clear();v3.clear();pop=flg=0;
	int n,m;
	cin >> n >> m;//n>=m;
	int xr1=0,xr2=0;
	for (int i=1;i<=n;++i) cin >> a[i],v3.emplace_back(a[i]),xr1^=a[i];
	for (int i=1;i<=m;++i) cin >> b[i],v.emplace_back(b[i]),xr2^=b[i];
//	if (xr1!=xr2) return;
	dfs(v3);
	if (flg==0){
		cout<<"No"<<'\n';
//		cout<<n<<" "<<m<<"\n";
//		for (int i=1;i<=n;++i) cout<<a[i]<<" ";cout<<"\n";
//		for (int i=1;i<=m;++i) cout<<b[i]<<" ";cout<<"\n";
		return;
	}
	cout<<"Yes\n";
	for (int i=1;i<=pop;++i) cout<<op[i]<<" ";cout<<"\n";
}
void solve2(){
	int n,m;
	cin >> n >> m;//n>=m;
	int xr1=0,xr2=0;
	for (int i=1;i<=n;++i) cin >> a[i],xr1^=a[i];
	for (int i=1;i<=m;++i) cin >> b[i],xr2^=b[i];
	if (xr1!=xr2){
		cout<<"No\n";
		return;
	}
	cout<<"Yes\n";
	for (int i=1;i<=n-m;++i){
		cout<<2<<" ";
	}
	cout<<"\n";
}
//vector<int> op[N];
void solve3(){
	int n,m;
	cin >> n >> m;//n>=m;
	int xr1=0,xr2=0;
	for (int i=1;i<=n;++i) cin >> a[i],xr1^=a[i];
	for (int i=1;i<=m;++i) cin >> b[i],xr2^=b[i];
	if (xr1!=xr2){
		cout<<"No\n";
		return;
	}
	if ((n-m)%3!=0){
		cout<<"No\n";
		return;
	}
	//三个1绝对不能动，所以只能先将右边四个合并成两个丢到左边
	//再把这两个合并丢过去
	//这个就有很好的性质 ，顺序总是不变的
	//最终的每个数他总会对应一个区间 
	r[3]=3;
	bool flg=0;
	for (int i=4,xr=0;i<=m;++i){
		r[i]=l[i]=r[i-1]+1;
		if (i==m){
			r[i]=n;
			if ((r[i]-l[i]+1)%3!=1){
				cout<<"No\n";
				return;
			}
			xr=0;
			for (int j=l[i];j<=r[i];++j){
				xr^=a[j];
			}
//			cout<<b[i]<<" "<<xr<<"\n";
			if (xr!=b[i]){
				cout<<"No\n";
				return;
			}
		}else{
			xr=0;
			for (;r[i]<=n;++r[i]){
				xr^=a[r[i]];
				if (flg && r[i]==l[i]) continue;//先不急着判定 
				if (xr==b[i] && (r[i]-l[i]+1)%3==1) break;//对的 
//				cout<<r[i]<<" "<<l[i]<<"\n";
			}
//			cout<<xr<<"\n";
		}
//		cout<<i<<" : "<<r[i]<<" ";
		xr=0;
		for (int j=l[i];j<=r[i];++j){
			xr^=a[j];
		}
//		cout<<xr<<" "<<b[i]<<" "<<l[i]<<" "<<r[i]<<"\n";
		if (r[i]-l[i]+1!=1) flg=1;
		if (r[i]==n+1){
			cout<<"No\n";
			return;
		}
	}
	cout<<"Yes\n";
	int cnt=0;
	for (int i=m;i>=4;--i){
//		cout<<r[i]-l[i]<<" ";
		for (int j=0;j<(r[i]-l[i]+1)/3-1;++j){
			cout<<"2 2 1 ";
		}
		if (r[i]!=l[i]) cout<<"2 2 ";
		cnt+=(r[i]!=l[i]); 
	}
	for (int j=0;j<cnt;++j) cout<<1<<" ";
	cout<<"\n";
}
void solve4(){
	int n,m;
	cin >> n >> m;//n>=m;
	int xr1=0,xr2=0;
	for (int i=1;i<=n;++i) cin >> a[i],xr1^=a[i];
	for (int i=1;i<=m;++i) cin >> b[i],xr2^=b[i];
	if (xr1!=xr2){
		cout<<"No\n";
		return;
	}
	if ((n-m)%3!=0){
		cout<<"No\n";
		return;
	}
	cout<<"Yes\n";
	for (int i=1;i<=n-m;++i) cout<<1<<" ";cout<<"\n";
	return;
}
void solve5(){
	int n,m;
	cin >> n >> m;//n>=m;
	int xr1=0,xr2=0;
	for (int i=1;i<=n;++i) cin >> a[i],xr1^=a[i];
	for (int i=1;i<=m;++i) cin >> b[i],xr2^=b[i];
	if (xr1!=xr2){
		cout<<"No\n";
		return;
	}
	if ((n-m)%3!=0){
		cout<<"No\n";
		return;
	}
	cout<<"Yes\n";
	for (int i=1;i<=n-m;++i) cout<<1<<" ";cout<<"\n";
	return;
}
void solve6(){
	int n,m;
	cin >> n >> m;//n>=m;
	int xr1=0,xr2=0;
	for (int i=1;i<=n;++i) cin >> a[i],xr1^=a[i];
	for (int i=1;i<=m;++i) cin >> b[i],xr2^=b[i];
	if (xr1!=xr2){
		cout<<"No\n";
		return;
	}
	if ((n-m)%3!=0){
		cout<<"No\n";
		return;
	}
	if ((a[1]==1 && a[n]==1) || (b[1]==1 && b[m]==1)){
		cout<<"No\n";
		return;
	}
	cout<<"Yes\n";
	for (int i=1;i<=n-m;++i) cout<<1<<" ";cout<<"\n";
	return;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	int T;cin >> id >> T;
	if (id>=1 && id<=2){
		for (int _=0;_<T;++_) solve();
	}else if (id==3){
		for (int _=0;_<T;++_) solve2();
	}else if (id>=7 && id<=11){
		for (int _=0;_<T;++_) solve3();
	}else if (id>=4 && id<=6){
		for (int _=0;_<T;++_) solve5();
	}else if (id>=12 && id<=16){
		for (int _=0;_<T;++_) solve6();
	}else{
		for (int _=0;_<T;++_) solve4();
	}
	cout.flush();
	return 0;
}
/*
8 1
50 5
1 1 1 153679050 389491256 614762126 330646372 1069961504 145615012 284563638 537707342 38514896 107974554 934701792 450187312 188086376 299817464 1068186386 566779234 1026026190 480258186 802551444 937773636 213834788 449377204 330834010 27558012 614488584 996557804 870689654 234553156 363551418 591437136 401676814 461486792 889464658 399797568 726015708 358002328 1061981638 433799254 379250486 959962772 712979366 112572864 422918006 660589512 728724470 372607314 205507758
1 1 1 55589662 278959470

8 1
13 4
1 1 1 2 4 6 8 10 12 14 16 18 20
1 1 1 22

*/