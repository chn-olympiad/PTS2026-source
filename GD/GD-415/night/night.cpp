#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef long double ld;
#define freop(s) freopen(s".in","r",stdin);freopen(s".out","w",stdout);
#define re register
#define endl '\n'
#define inf 0x7f7f7f7f
#define lb(x) ((x)&-(x))
#define pii pair<int,int>
#define fir first
#define sec second
#define mkp make_pair
const int N=300;
int C,T,n,m,k,a[N],b[N];
deque<int> q;

int main(){
	cin.tie(0)->ios::sync_with_stdio(0);
	cout.tie(0);
	freop("night");
//↑以上为初始化↑
//--------------------------------------
	cin >> C >> T;
	if(C<=2){
		while(T--){
			cin >> n >> m,k=(1<<(n-m));bool flag=0;
			for(int i = 1;i<=n;++i) cin >> a[i];
			for(int j = 1;j<=m;++j) cin >> b[j];
			for(int i = 0;i<k;++i){
				q.clear();
				for(int j = 1;j<=n;++j) q.push_back(a[j]);
//				for(int x:q) cerr << x << ' ';
//				cerr << endl;
				for(int j = 0;j<n-m;++j){
//					cerr << ((i>>j)&1) << ":\n";
					if((i>>j)&1){
						int t=q.back();q.pop_back();
						t^=q.back(),q.pop_back();
						q.push_front(t);
					}else{
						int t=q.front();q.pop_front();
						t^=q.front(),q.pop_front();
						q.push_back(t);
					}
//					for(int x:q) cerr << x << ' ';
//					cerr << endl;
				}
				bool fl=1;
				for(int i = 0;i<m;++i){
//					cerr << b[i+1] << ' ' << q[i] << endl;
					if(b[i+1]!=q[i]){fl=0;break;}
				}
//				cerr << endl;
				if(fl){
					flag=1,cout << "Yes\n";
					for(int j = 0;j<n-m;++j)
						cout << ((i>>j)&1)+1 << ' ';
					cout << endl;break;
				}
			}
			if(!flag){cout << "No\n";}
		}
	}else if(C==3) while(T--){
		cin >> n >> m;int t1=0,t2=0;
		for(int i = 1;i<=n;++i) cin >> a[i],t1^=a[i];
		for(int j = 1;j<=m;++j) cin >> b[j],t2^=b[j];
		if(t1==t2){
			cout << "Yes\n";
			for(int i = 0;i<n-1;++i) cout << "1 ";
			cout << endl;
		}else cout << "No\n";
	}else while(T--){
		cin >> n >> m;int t1=0,t2=0;
		for(int i = 1;i<=n;++i) cin >> a[i],t1^=a[i];
		for(int i = 1;i<=m;++i) cin >> b[i],t2^=b[i];
		if(t1!=t2) cout << "No\n";
		else{
			cout << "Yes\n";
			for(int i = 1;i<=n-m;++i) cout << "1 ";
			cout << endl;
		}
	}
	return 0;
}

