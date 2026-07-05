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
const int N=201;
int C,T,n,k,flag;
string s,t1,t2;

int main(){
	cin.tie(0)->ios::sync_with_stdio(0);
	cout.tie(0);
//	freopen("string2.in","r",stdin);
	freop("string");
//↑以上为初始化↑
//--------------------------------------
	cin >> C >> T;
	if(C>=4&&C<=6){
		while(T--){
			cin >> n >> k >> s;
			int i=n-1,t=0;
			do{++i,t=(i-n+2)*(n-1)+(n-2)*(n-1)/2;
			}while(t<k);
			if(t==k) for(int j = 1;j<=i;++j) cout << 0;
			else cout << "Impossible";
			cout << endl;
		}
	}else if(C<=3) while(T--){
		cin >> n >> k >> s,flag=0;
		for(int i = n,nw=(1<<i);i<=15&&!flag;++i,nw<<=1){
			t1="               ";
			for(int j = 0;j<nw;++j){
				for(int l = 0;l<i;++l) t1[l]=((j>>l)&1)+'0';
				bool fl=0;int cnt=0;
				for(int l = 0;l<i;++l)
					for(int r = l;r<i;++r)
						t2=t1.substr(l,(r-l+1)),
						fl|=(t2==s),cnt+=(t2<s);
				if(fl&&cnt==k){
					cout << t1 << endl;
					flag=1;break;
				}
			}
		}
		if(!flag) cout << "Impossible\n";
	}
	return 0;
}

