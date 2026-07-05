#include<bits/stdc++.h>
#define N 1000010
#define ll long long
#define ull unsigned long long
#define pii pair<int,int>
#define INF 0x3f3f3f3f
#define lowbit(x) (x&-x)
#define ls(x) (x<<1)
#define rs(x) (x<<1|1)
using namespace std;
int _,T,n,k;
char ch[N];

int main(){
	freopen("string.in","r",stdin),freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0),cout.tie(0);
	cin >> _ >> T;
	while(T--){cin >> n >> k;cin >> ch;
		cout << ch << '\n';
	}
	
	return 0;
}
